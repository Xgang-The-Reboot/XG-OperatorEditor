#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"
#include "LogicParts/jsonUtils/jsontree_UI.hpp"

namespace{                                                  // Anoymous BEGIN
// 用来获取标题的，是 makeModel 的附属函数
QString translate(
	const QString& src_text
	, const QHash<QString, templateSchema::itemProperty>& dictionary 
){
	QString translation;
	if (dictionary.contains(src_text)){
		translation = dictionary.constFind(src_text).value().title;
	}else{
		translation = src_text;
	}
	return translation;
}

// 现在这一块最大的问题是翻译系统，目前极度依赖硬编码，导致一不灵活二工作麻烦，如果能从外部加载字典就好了，对于纯翻译应该用不到各种条目属性，
// 参考 crowdin ，人家的做法是根据不同的界面拆分出不同的 .po 翻译文件，逻辑上应该和我这个差不多，人家的字典是外部文件，我的是硬编码在源代码里
// 至于硬编码问题，字典就是硬编码的，这个没的说，只是加载方式不一样，文件加载的方法是把业务源码和显示译文给解耦掉，字典放在程序资源中。
// 同时不必担心一词多义的事情，因为 i18n 工作中说的字典键值对必须是一一对应的，从最开始的规定就要求必须出一个确定的译文给界面显示
QHash<QString, templateSchema::itemProperty> dictFor(JsonIO::JsonPath path){
	QHash<QString, templateSchema::itemProperty> result;
	if (path == templates_AK::path::archiveBasic){
		result = UITree::get_iP_Hash_For(templates_AK::schema::itemProperty_Basic);
	}
	if (path == templates_AK::path::archiveHealth){
		result = UITree::get_iP_Hash_For(templates_AK::schema::itemProperty_Health);
	}
	return result;
}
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
        result = translate(lastNode.key, dictFor(path));                      // 这里以后接翻译系统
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

QHash<QString, templateSchema::itemProperty> get_iP_Hash_For(QList<templateSchema::itemProperty> listOf_iP){
	QHash<QString, templateSchema::itemProperty> resultHashTable;
	for (const auto& iP : listOf_iP){
		resultHashTable[iP.key] = iP;
	}
	return resultHashTable;
}
}                                                           // UITree END
