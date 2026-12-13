#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/jsontree_UI.hpp"

namespace{                                                  // Anoymous BEGIN
// 用来获取标题的，是 makeModel 的附属函数
QString titleOf ( const QJsonValue& rootValue,const JsonIO::JsonPath& path )
{
	QString result;
	const JsonIO::PathNode& lastNode = path.last();
	if (lastNode.type == JsonIO::PathType::index){
		const QJsonObject& tempObj = JsonIO::valueAt(rootValue, path).toObject();
		
		if (tempObj.contains("title")){
			result = tempObj.value("title").toString();
		}else{
            result = QStringLiteral("[%1]").arg(lastNode.index);
        }
    }else{
        result = lastNode.key;                                    // 这里以后接翻译系统
	}
	return result;
}
// 所以 ANSI 到底规定了个什么狗屎缩进？挤一块根本看不清哪是哪

}                                                           // Anoymous END


namespace UITree{                                           // UITree BEGIN

void makeModel(
	QStandardItem* parentItem
  , QJsonValue rootValue
  , const JsonIO::JsonPath& parentPath
  , const QHash<JsonIO::JsonPath, JsonIO::JsonPathSheet>& relativeHashTable
  ){
	const auto& it = relativeHashTable.constFind(parentPath);
	if (it != relativeHashTable.constEnd()){
		const auto& childPath_s = it.value();
		for (const auto& childPath : childPath_s){
			QString itemTitle = titleOf(rootValue, childPath);
			QStandardItem* childItem = new QStandardItem(itemTitle);
	
	// 宏声明只能实现注册这个类型，但是不能实现自动隐式转换，如果没有别人教我真不知道有这回事
			childItem->setData(QVariant::fromValue(childPath), PathRole);
			parentItem->appendRow(childItem);
			makeModel(childItem,rootValue, childPath, relativeHashTable);
		}
	}
}

QHash<JsonIO::JsonPath, JsonIO::JsonPathSheet> makeChildPathTable (
	const JsonIO::JsonPathSheet& pathSheet,                    // 通过 goJson 函数拿到的路径表是一个全量路径表
	const QJsonValue& rootValue
  )
{
	QHash<JsonIO::JsonPath, JsonIO::JsonPathSheet> resultHashTable;
	
	for (const auto& path : pathSheet){
		if (path.isEmpty()){
			continue;
		}
		const QJsonValue value = JsonIO::valueAt(rootValue, path);
		if (!value.isObject() && !value.isArray()){
			continue;                                                // 过滤掉非容器
		}
		const auto& parentPath = path.mid(0, path.size()-1);
		resultHashTable[parentPath].append(path);                 // 自动处理分类关系，层数不对自动开新键值对
	}
	return resultHashTable;
}


}                                                           // UITree END
