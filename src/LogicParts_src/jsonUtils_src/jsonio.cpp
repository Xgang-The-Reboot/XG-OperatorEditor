// SPDX-License-Identifier: GPL-3.0-only

#include "LogicParts/jsonUtils/jsonio.hpp"

#include <QFile>
#include <QSaveFile>
#include <QJsonParseError>
#include <QDebug>
#include <QString>

#include <QCoreApplication>

using JsonIO::JsonPathSheet;
using JsonIO::JsonPath;
using JsonIO::Responses;
using JsonIO::PathNode;

namespace{                                                  // BEGIN

// 辅助函数，打印 Json 路径
void printJsonPath(const JsonPath& path){
	QString pathMessage = QStringLiteral("/");
	for (PathNode node : path){
		if (node.type == JsonIO::PathType::key){
			pathMessage = pathMessage + node.key + '/';
		}else{
			pathMessage = pathMessage + QString::number(node.index) + '/';
			}
	}
	qDebug() << "当前Json路径是：" << pathMessage;
}


bool isXG_EditorFile(QJsonObject rootObj)
{
	if(rootObj.value(".declaration").toObject()
		.value("isFor_XG-editor").toBool()
	){
		return true;
		}else{
			return false;
		}
}

// 函数改造已完成，但是尚未采用
[[maybe_unused]] bool isLatestVersion(const QJsonObject& rootObj,const QJsonObject& configObj ){
	// Qt 官方文档中提到，QJsonValue 是有相等比较性的，所以可以直接用 == ，也允许用各种方式指定自己的版本
	return (rootObj.value(".declaration").toObject().value("Schema_Version") == configObj.value(".declaration").toObject().value("Schema_Version"));
}

// 这个函数只管能不能打开Json，但是内嵌了另一个管文件合法性的函数
bool loadJson(const QString& filePath, QJsonValue& rootValue, Responses* responseCode ){
	// 到时候这个错误信息是需要放到UI状态栏里的
	QFile file(filePath);
	if(!file.open(QIODevice::ReadOnly)){
		if( responseCode ){
			*responseCode = Responses::ExpextedError;
		}
		qDebug() << "文件 " << filePath << "打开失败，原因如下";
		qDebug() << file.errorString();
		file.close();
		return false;
	}
	const QByteArray binaryData = file.readAll();
	const QJsonDocument docJson = QJsonDocument::fromJson(binaryData);
	if(!docJson.isObject()){
		if( responseCode ){
			*responseCode = Responses::NotAnObject;
		}
		qDebug() << "文件 " << filePath << "不是 Json 或者根值为数组";
		file.close();
		return false;
	}
	if(!isXG_EditorFile(docJson.object())){
		if( responseCode ){
			*responseCode = Responses::Forbbidon;
		}
		qDebug() << "拒绝打开" << filePath << "原因如下：";
		qDebug() << "不是本编辑器文件";
		file.close();
		return false;
	}
	rootValue = docJson.object();
	file.close();                                              // 用完别忘了还回去
	qDebug() << "位于 " << filePath << " 的文件被成功打开";
	if( responseCode ){
		*responseCode = Responses::OK;
	}
	return true;
}


// 该函数用于遍历Json结构拿路径表，方便之后建树
// 需要注意这个函数建立的是除了 "_meta" "declaration" 的 全量路径表，包括容器和标量
bool goJson ( const QJsonValue& rootV,JsonPath& nowPath, JsonPathSheet& pathSheet, int depth = 0)
{
	if (depth>32){
		return false;                                             // 递归超限：false ！
	}
	pathSheet.append(nowPath);
	if(rootV.isObject()){
		// 如果是Json对象，那就应该继续向下
		const QJsonObject rootObj = rootV.toObject();
		for( auto it = rootObj.constBegin();it != rootObj.constEnd();it++ ){
			if(!JsonIO::isVisible(it.key())){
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

bool getAt(
const QJsonValue& srcValue
, const JsonPath& location
, QJsonValue& receiver                                    // 收取者必须用引用传进去，否则最后只会传回来第一层递归结果
, const int maxDepth                                      // 把最大深度当参数可以在递归体系里少算好几次，麻烦一点，性能上来了
, Responses* err
, int depth = 0)
{
	if(srcValue.isUndefined()){
		if(err){
			*err = Responses::NotFound;
		}
		return false;
	}
	
	if(depth == maxDepth){                                     // 是不是到终点了，到终点了就直接赋值，不管类型了
		receiver = srcValue;
		if(err){
			*err = Responses::OK;
		}
		return true;
	}
	
	if(srcValue.isObject()){                                // 对象分支
		if (location.at(depth).type != JsonIO::PathType::key){
			if (err){
				*err = Responses::WrongType;
			}
			return false;
		}
		auto srcObj = srcValue.toObject();
		auto recValue = srcObj.value(location.at(depth).key);
		return getAt( recValue, location, receiver, maxDepth, err, depth+1);
	}else                                                      // 数组分支
		if(srcValue.isArray()){
			
			// 错误检查 ------------------------------------BEGIN
			const PathNode& node = location.at(depth);
			if (node.type != JsonIO::PathType::index){
				if (err){
					*err = Responses::WrongType;
				}
				return false;
			}
			
			auto srcArr = srcValue.toArray();
			
			// 注意：对于 C++ 的所有迭代器（Qt 也是随 STL 的），所有的“尾巴”都是超尾，也就是最后一个元素的后一位
			// 								↓ 就是这里
			if (node.index<0 || node.index >= srcArr.size()){
				if (err){
					*err = Responses::NotFound;
				}
				return false;
			}
			// ---------------------------------------------END
			
			auto recValue = srcArr.at(node.index);
			return getAt( recValue, location, receiver, maxDepth, err, depth+1);
	}else{
		if (depth<maxDepth){
			if (err){
				*err = Responses::NotFound;
			}
			return false;
		}
		receiver = srcValue;
		if(err){
			*err = Responses::OK;
			}
		return true;
		}
}

// 好，现在能跑动了
QJsonValue replaceAt(
	const QJsonValue& srcValue                                 // 把每一站的父容器给函数，让它到时候搞返回
, const JsonPath& location                                 // 途径的所有路径
, const QJsonValue& replacement                            // 打包好的“包裹”，这个不能改，直接插进去
, int maxDepth
, Responses* responseCode = nullptr
, int depth = 0
)
{
	// 先判断有没有走完，如果走完了就说明已经到了被修改的值原来的位置，返回当前被修改的内容给父级
	if (depth == maxDepth){
		if (responseCode){
			*responseCode = Responses::OK;
		}
		return replacement;
	}
	auto nowNode = location.at(depth);

	// 下面每一步都先做检查再赋值
	if (nowNode.type == JsonIO::PathType::key){
		if (!srcValue.isObject()){
			if(responseCode){
				*responseCode = Responses::WrongType;
			}
			return srcValue;
		}
		auto nowObj = srcValue.toObject();
		if (!nowObj.contains(nowNode.key)){
			if(responseCode){
				*responseCode = Responses::NotFound;
			}
			return srcValue;
		}
		auto recValue = nowObj.value(nowNode.key);
		// qDebug() << "当前所在对象的结构是" << nowObj.keys();
		// qDebug() << "即将访问：" << nowNode.key;
		recValue = replaceAt( recValue, location, replacement, maxDepth, responseCode, depth+1);
		nowObj.insert(nowNode.key, recValue );
		return nowObj;                                            // 理论上最后一定会停在这里，因为最后会返回一个根对象
	}else{
		if(!srcValue.isArray()){
			if(responseCode){
				*responseCode = Responses::WrongType;
				}
			return srcValue;
			}
		auto nowArr = srcValue.toArray();
		//之前这里的代码没有防负索引，而且右边界防的是 > size ，但这样就会正好出现下标越界
		if ( nowNode.index < 0 || (nowNode.index >= nowArr.size()) ){
			if (responseCode){
				*responseCode = Responses::NotFound;
				}
			return nowArr;
			}
		auto recValue = nowArr.at(nowNode.index);
		// qDebug() << "当前所在数组的元素数量是：" << nowArr.size();
		// qDebug() << "当前路径节点：" << nowNode.index;
		recValue = replaceAt( recValue, location, replacement, maxDepth, responseCode, depth+1);
		nowArr.replace(nowNode.index, recValue );
		return nowArr;
		}

}


}                                                           //------------------------------------------------------------------------  AnoymousNamespace END

QJsonValue JsonIO::load ( const QString& filePath, Responses* responseCode )
{
	QJsonValue result(QJsonValue::Undefined);
	loadJson(filePath, result, responseCode);
	return result;
}



bool JsonIO::saveTo ( const QString& filePath, const QJsonObject& saveRootObj, Responses* responseCode )
{
	QSaveFile file(filePath);
	if(!file.open(QIODevice::WriteOnly)){
		if(responseCode){
			*responseCode = Responses::Forbbidon;
		}
		qDebug() << "文件 "
						<< filePath << "保存失败";
		qDebug() << "原因是：" 
						<< file.errorString();
		return false;
	}
	QJsonDocument saveDoc(saveRootObj);
	QByteArray saveBinary = saveDoc.toJson();
	file.write(saveBinary);
	if(file.commit()){
		qDebug() << "文件" 
						<< filePath << "保存成功";
		if (responseCode){
			*responseCode = Responses::OK;
		}
		return true;
	}else{
		qDebug() << "文件"
						<< filePath << "保存失败";
		qDebug() << "原因为"
						<< file.errorString();
		if (responseCode){
			*responseCode = Responses::ExpextedError;
			}
		return false;
		}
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

JsonIO::JsonPathSheet JsonIO::refreshPathSheet(const QJsonValue& rootV, Responses* err, JsonPath nowPath){
	JsonIO::JsonPathSheet pathSheet;
	if(goJson(rootV, nowPath, pathSheet)){
		if(err){
			*err = Responses::OK;
		}
		return pathSheet;
	}else{
		if(err){
			*err = Responses::OverRecursed;
			}
		return pathSheet;
		}
}

QJsonValue JsonIO::valueAt ( const QJsonValue& srcValue, const JsonPath& location, Responses* responseCode )
{
	int maxDepth = location.size();
	QJsonValue result(QJsonValue::Undefined);
	getAt(srcValue, location, result, maxDepth, responseCode );
	return result;                                             // 如果出问题就会返回一个未定义的值，未定义自身就是问题
}


// 这个函数只能增添东西
QJsonValue JsonIO::creatAt(
	const QJsonObject& rootObj, const JsonPath& path
, const QString& newKey, const QJsonValue& newValue
, Responses* responseCode)
{
	QJsonValue valueBottom = valueAt(rootObj, path, responseCode);
	switch ( valueBottom.type()){
		case (QJsonValue::Object):{
			auto objEnd = valueBottom.toObject();
			if(objEnd.contains(newKey)){
				if(responseCode){
					*responseCode = Responses::KeyIsAlreadyExist;
				}
				qDebug() << "无法插入" << newKey << "该键已经存在，出于保护，不进行插入操作";
				return rootObj;                                           // 出现问题，把原来的根还给调用者
			}
			objEnd.insert(newKey, newValue);
			valueBottom = objEnd;                                  // 最后把临时变量再放回去
			break;
		}
		case (QJsonValue::Array):{
			auto arrEnd = valueBottom.toArray();
			arrEnd.append(newValue);
			valueBottom = arrEnd;
			qDebug() << "修改后的数组大小" << arrEnd.size();
			break;
		}
		case (QJsonValue::Undefined) :{
			if (responseCode){
				*responseCode = Responses::NotFound;                    // 未定义就是不存在，直接挡住
			}
			return rootObj;
		}
		default:
		if(responseCode){
			*responseCode = Responses::Forbbidon;
			qDebug() << "无法在指定的位置创建新的值，因为你指出的路径不可扩展：";
			qDebug() << "可以扩展的值种类应为 对象 或 数组";
		}
		return rootObj;
	}

	printJsonPath(path);
	return replaceAt(rootObj, path, valueBottom, path.size());
}

QJsonValue JsonIO::removeAt (
	  const QJsonValue& srcValue
	, const JsonPath& location
	, Responses* responseCode )
{
	if (location.isEmpty()){
		if (responseCode){
			*responseCode = Responses::EmptyLocation;
		}
		qDebug() << "空的Json路径";
		return srcValue;
	}
	if (responseCode){
		*responseCode = Responses::OK;
	}
	
	const JsonPath locationP = location.mid(0, location.size()-1);
	//拿取父节点的值
	
	auto valueBottomP = valueAt( srcValue, locationP, responseCode);
	switch (valueBottomP.type()){
		case (QJsonValue::Object) :{
			if (location.last().type != PathType::key){
				if (responseCode){
					*responseCode = Responses::WrongType;
				}
				qDebug() << "错误的路径，当前节点不是 key";
				return srcValue;
			}
			
			auto recObj = valueBottomP.toObject();
			
			if (recObj.contains(location.last().key)){
				recObj.remove(location.last().key);
				return replaceAt( srcValue, locationP, recObj, locationP.size());
			}else{
				if (responseCode){
					*responseCode = Responses::NotFound;
					}
					qDebug() << "路径不存在";
					return srcValue;
				}
		}
		case (QJsonValue::Array) :{
			auto recArr = valueBottomP.toArray();
			
			if (location.last().type != PathType::index){
				if (responseCode){
					*responseCode = Responses::WrongType;
				}
				qDebug() << "错误的路径，当前节点不是 index";
				return srcValue;
			}
			
			if (int idx =location.last().index; (idx <= recArr.size()-1) && idx >= 0){
				recArr.removeAt(idx);
				return replaceAt( srcValue, locationP, recArr, locationP.size());
			}else{
				if (responseCode){
					*responseCode = Responses::NotFound;
				}
				qDebug() << "路径不存在";
				
				return srcValue;
			}
		}
		default :{
	  
	  // NOTE 解释一下：目前都是按照父节点的值来判定的 case ，如果父节点是一个标量的话……
	  // 那么必定不可能有子值，所以就是没有这个路径
	  // 显然：我的编辑器能删除标量，一直都可以，但是在给出的提示上不精准
	  
			if (responseCode){
				*responseCode = Responses::NotFound;
			}
			qDebug() << "路径不存在";
			return srcValue;
		}
	}
}

JsonPath JsonIO::subPath ( const JsonPath& parentPath, KeyOrIndex subNode )
{
	auto tempParentPath = parentPath;
	switch (subNode.type){
		case JsonIO::PathType::key:{
			tempParentPath.append(PathNode::fromKey(subNode.key));
			return tempParentPath;
		}
		case JsonIO::PathType::index:{
			tempParentPath.append(PathNode::fromIndex(subNode.index));
			return tempParentPath;
		}
	}
	return parentPath;                                         // 兜底，如果出现错误就返回原来的路径
}

bool JsonIO::isVisible(const QString& key)
{
	return !key.startsWith(QLatin1Char('.'));
}

const QString JsonIO::response_cast(const Responses& responseCode)
{
	switch (responseCode){
		case Responses::Undefined :{
			return QCoreApplication::translate("JsonIO","未定义/未知错误");
		}
		case Responses::OK :{
			return QCoreApplication::translate("JsonIO", "一切正常");
		}
		case Responses::OutOfDate :{
			return QCoreApplication::translate("JsonIO", "配置或文档文件版本不对应，请检查文件中的 \".declaration\" 区域来确认");
		}
		case Responses::BadRequest : {
			return QCoreApplication::translate("JsonIO", "不符合规范的请求");
		}
		case Responses::Forbbidon :{
			return QCoreApplication::translate("JsonIO", "对该路径的访问被拒绝");
		}
		case Responses::NotFound :{
			return QCoreApplication::translate("JsonIO", "路径所对应的值不存在");
		}
		case Responses::NotAnObject :{
			return QCoreApplication::translate("JsonIO", "文件根不是一个 Json 对象，您是不是打开了一个 Cookies 文件？");
		}
		case Responses::KeyIsAlreadyExist :{
			return QCoreApplication::translate("JsonIO", "对应的键已经存在, 拒绝创建，您可以试试重命名");
		}
		case Responses::WrongType :{
			return QCoreApplication::translate("JsonIO", "在解析的时候遇到了错误的路径节点类型");
		} 
		case Responses::EmptyLocation :{
			return QCoreApplication::translate("JsonIO", "空的 Json 路径");
		}
		case Responses::OverRecursed :{
			return QCoreApplication::translate("JsonIO", "递归超限，最大允许 32 层");
		}
		case Responses::ExpextedError :{
			return QCoreApplication::translate("JsonIO", "遇到其他错误，请查看给出的原因");
		}
		case Responses::GoldenGlow :{
			return QCoreApplication::translate("JsonIO", "今天也要开开心心的哦");
		}
	}
	return QCoreApplication::translate("JsonIO", "未定义/未知错误");
}

const JsonPath JsonIO::arrayToPath(const QJsonArray& anchor, JsonIO::Responses* responseCode)
{
	JsonIO::JsonPath result;

		if (!anchor.isEmpty()){
			for (const auto& node : anchor){
				if (node.isString()){
					result.append(JsonIO::PathNode::fromKey(node.toString()));
				}else if (node.isDouble()){
					int idx = node.toInt();
					if (idx < 0){
						if (responseCode){
							*responseCode = JsonIO::Responses::BadRequest;
					}
					result.clear();
					return result;
					}
					result.append(JsonIO::PathNode::fromIndex(node.toInt()));
				}else{
		// 出现其他内容可以断定是锚点写错了，报错并清空已搭建的路径
					if (responseCode){
						*responseCode = JsonIO::Responses::BadRequest;
					}
					result.clear();
					return result;
				}
			}
		}else{
			if (responseCode){
				*responseCode = JsonIO::Responses::BadRequest;
			}
				return result;
		}
		if (responseCode){
			*responseCode = JsonIO::Responses::OK;
		}
		return result;
}




// -------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------Docs-------------------------------------------------BEGIN
// -------------------------------------------------------------------------------------------------------------

JsonIO::Docs::Docs(const QString& filePath){
	Responses responseCode;
	rootObj = load(filePath, &responseCode).toObject();        // 如果出现问题就会返回一个空对象
	isOK = true;
	if (responseCode != Responses::OK){
		isOK = false;
	}
}

JsonIO::Responses JsonIO::Docs::refresh()
{
	 JsonIO::Responses responseCode;
	 pathSheet = refreshPathSheet(rootObj, &responseCode);
	 return responseCode;
}


JsonIO::Docs::dataSet JsonIO::Docs::add (const QString& whatName, const QJsonValue& whatValue, const JsonPath& toWhere )
{
	dataSet result;
	result.value = creatAt(rootObj, toWhere, whatName, whatValue, &result.responseCode );
	rootObj = result.value.toObject();
	
	if (result.responseCode == Responses::OK){
	 isModified = true;
   }
	
	return result;
}

JsonIO::Docs::dataSet JsonIO::Docs::get ( const JsonPath& location ) const
{
	dataSet result;
	result.value = valueAt(rootObj, location, &result.responseCode );

	
	return result;
}

JsonIO::Docs::dataSet JsonIO::Docs::remove ( const JsonPath& what )
{
	dataSet result;
	result.value = removeAt(rootObj, what, &result.responseCode );
	rootObj = result.value.toObject();
	
	if (result.responseCode == Responses::OK){
	 isModified = true;
   }
	
	return result;
}

JsonIO::Docs::dataSet JsonIO::Docs::replace ( const QJsonValue& whatValue, const JsonPath& toWhere )
{
	dataSet result;
	result.value = replaceAt(rootObj, toWhere, whatValue,toWhere.size(), &result.responseCode );
	rootObj = result.value.toObject();
	
	if (result.responseCode == Responses::OK){
		isModified = true;
	}
	
	return result;
}

JsonIO::Responses JsonIO::Docs::setRoot(const QString& filePath)
{
	Responses responseCode = Responses::Undefined;
	auto bufferObj = load(filePath, &responseCode).toObject();
	
	if (responseCode != Responses::OK){
		isOK = false;
	}else{
		isOK = true;
		rootObj = bufferObj;
	}
	return responseCode;
}

JsonIO::Responses JsonIO::Docs::saveTo ( const QString& filePath )
{
	Responses responseCode;
	JsonIO::saveTo(filePath, rootObj, &responseCode);
	if (responseCode != Responses::OK){
		return responseCode;
	}
	isModified = false;
	return responseCode;
}

// 行为和 saveTo 一样，区别仅仅在于不会修改标记
JsonIO::Responses JsonIO::Docs::exportTo(const QString& filePath)
{
	Responses responseCode;
	JsonIO::saveTo(filePath, rootObj, &responseCode);
	if (responseCode != Responses::OK){
		return responseCode;
	}
	return responseCode;
}



// NOTICE 该函数目前是实验性的，目前已经完成了理论验证
JsonIO::Docs JsonIO::findConfig(Docs src_Document, Responses* responseCode)
{
	Docs result;
	const QString configPrefix = "config_";
	const QString configSuffix = ".json";
	QString type;
	QString configFilePath;
	
	Docs::dataSet requestResult = src_Document.get({PathNode::fromKey(".declaration"), PathNode::fromKey("Template_Type")});
	
	if (requestResult.responseCode == Responses::OK){
		type = requestResult.value.toString();
		 configFilePath = configPrefix % type % configSuffix;
		 if (responseCode){
			*responseCode = Responses::OK;
		}
	}else{
		if (responseCode){
			*responseCode = requestResult.responseCode;
		}
		qDebug() << "在给定的文档中找不到可识别的模板类型，无法寻找到对应的模板配置";
		return result;
	}
	
	result.setRoot(QStringLiteral(":template_AK/Resources/config/") % configFilePath);
	requestResult = result.get( {PathNode::fromKey(".declaration"), PathNode::fromKey("Type_Match")} );
	
	// 现在已经打开配置文档了，接下来检查元数据是否匹配
	if (requestResult.responseCode == Responses::OK){
		if (requestResult.value.toString() == type){
			if (responseCode){
				*responseCode = Responses::OK;
			}
		}else{
			if (responseCode){
				*responseCode = Responses::BadRequest;                  // 原来这里会返回文档打开的错误码，但是文档已经成功打开了，使用文档的状态码只会导致出错却返回正常
			}
			return Docs();                                           // 否则返回默认构造
		}
	}else{
		if (responseCode){
			*responseCode = requestResult.responseCode;
		}
		return Docs();
	}
	
	return result;
}






