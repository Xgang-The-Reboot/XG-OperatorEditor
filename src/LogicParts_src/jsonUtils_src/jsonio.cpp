#include "LogicParts/jsonUtils/jsonio.hpp"

#include <QFile>
#include <QJsonParseError>
#include <QDebug>

// 这个函数只管能不能打开Json，但是内嵌了另一个管文件合法性的函数
bool JsonIO::loadJson(const QString& filePath, QJsonObject& rootObj, QString* error){
	// 到时候这个错误信息是需要放到UI状态栏里的
	QFile file(filePath);
	if(!file.open(QIODevice::ReadOnly)){
		if(error){
			*error = "文件打开失败，这很可能是权限不足导致的";
		}
		qDebug() << "文件 " << filePath << "打开失败";
		return false;
	}
	const QByteArray binaryData = file.readAll();
	const QJsonDocument docJson = QJsonDocument::fromJson(binaryData);
	if(!docJson.isObject()){
		if(error){
			*error = "打开的不是JSON对象，可能是文件损坏或不完整";
		}
		qDebug() << "文件 " << filePath << "因不是Json而打开失败";
		return false;
	}
	rootObj = docJson.object();
	if(!isXG_EditorFile(rootObj)){
	// 这里需要询问用户是否无视错误，先占个位置
		if(error){
			*error = "不是本编辑器的文件，打开失败";
		}
		qDebug() << "文件 " << filePath << "因不是本编辑器文件而打开失败";
		return false;
	}
	file.close();                                              // 用完别忘了还回去
	qDebug() << "位于 " << filePath << " 的文件被成功打开";
	return true;
}

// 这个拿来查是不是合法文件
bool JsonIO::isXG_EditorFile(QJsonObject rootObj)
{
	if(rootObj.value("declaration").toObject()
			.value("isFor_XG-editor").toBool()
){
		return true;
	}else{
		return false;
	}
}

// 需要提供 目标路径 根对象 (可选)您要存放错误信息的QString地址
bool JsonIO::saveJson ( const QString& filePath, const QJsonObject& saveRootObj, QString* error )
{
	QFile file(filePath);
	if(!file.open(QIODevice::WriteOnly)){
		if(error){
			*error = "保存失败，极有可能是程序权限不足";
		}
		qDebug() << "文件 " << filePath << "保存失败";
		return false;
	}
	QJsonDocument saveDoc(saveRootObj);
	QByteArray saveBinary = saveDoc.toJson();
	file.write(saveBinary);
	file.close();
	qDebug() << "文件" << filePath << "保存成功";
	return true;
}

JsonIO::PathNode JsonIO::PathNode::fromKey ( const QString setKey )
{
	PathNode node;
	node.type = PathType::key;
	node.key = setKey;
	node.index = -1;
	return node;
}


JsonIO::PathNode JsonIO::PathNode::fromIndex (const int setIndex )
{
	PathNode node;
	node.type = PathType::index;
	node.key.clear();
	node.index = setIndex;
	return node;
}


// 遍历可以正常运行，所有的Json内容能被正确访问到，应该记笔记
// 遍历的前提是文件是正常的，这个靠打开文件的函数检查
// 先简单写一个遍历
bool JsonIO::goJson ( const QJsonValue& rootV,JsonPath& nowPath, JsonPathSheet& pathSheet, int depth)
{
	if (depth>32){
		return false;                                             // 递归超限：false ！
	}
	pathSheet.append(nowPath);
	if(rootV.isObject()){
		// 如果是Json对象，那就应该继续向下
		const QJsonObject rootObj = rootV.toObject();
		for( auto it = rootObj.constBegin();it != rootObj.constEnd();it++ ){
			if(it.key() == "_meta"){
		continue;
			}
			nowPath.append(PathNode::fromKey(it.key()));
			if(!goJson(it.value(),nowPath, pathSheet, depth+1)){
				return false;
				// 别忘记，只要有一个地方递归不成功，整个递归出事，目前只有递归超限才会出现false
			}
			nowPath.removeLast();
		}
	}else if(rootV.isArray()){
		// 如果是Json数组，那也继续向下
		const QJsonArray arr = rootV.toArray();
		for( int i = 0;i<arr.size();i++ ){
			nowPath.append(PathNode::fromIndex(i));
			if(!goJson(arr.at(i),nowPath, pathSheet, depth+1)){
				return false;
			}
			nowPath.removeLast();
		}
	}
	return true;
}

bool JsonIO::getAt(
	const QJsonValue& srcValue
  , const JsonPath& location
  , QJsonValue& receiver                                    // 收取者必须用引用传进去，否则最后只会传回来第一层递归结果
  , const int maxDepth                                      // 把最大深度当参数可以在递归体系里少算好几次，麻烦一点，性能上来了
  , GetErrs* err
  , int depth)
{
	if(srcValue == QJsonValue::Undefined){
		if(err){
			*err = GetErrs::NotFound;
		}
		return false;
	}
	if(depth == maxDepth){                                     // 是不是到终点了，到终点了就直接赋值，不管类型了
		receiver = srcValue;
		if(err){
			*err = GetErrs::OK;
		}
		return true;
	}
	if(srcValue.isObject()){
		auto srcObj = srcValue.toObject();
		auto recValue = srcObj.value(location.at(depth).key);
		return getAt( recValue, location, receiver, maxDepth, err, depth+1);
	}else if(srcValue.isArray()){
		auto srcArr = srcValue.toArray();
		auto recValue = srcArr.at(location.at(depth).index);
		return getAt( recValue, location, receiver, maxDepth, err, depth+1);
	}else{
		receiver = srcValue;
		if(err){
			*err = GetErrs::OK;
		}
		return true;
	}
}

JsonIO::JsonPathSheet JsonIO::refreshFileStruct(const QJsonValue& rootV, GetErrs* err){
	JsonIO::JsonPathSheet pathSheet;
	JsonIO::JsonPath nowPath;
	if(goJson(rootV, nowPath, pathSheet)){
		if(err){
			*err = GetErrs::OK;
		}
		return pathSheet;
	}else{
		if(err){
			*err = GetErrs::OverRecursed;
		}
		return pathSheet;                                         // 如果出问题就会返回一个空表，而空表自身就代表着问题
	}
}
