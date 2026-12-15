#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"
#include "LogicParts/jsonUtils/jsontree_UI.hpp"
#include <climits>

namespace{                                                  // Anoymous BEGIN
QHash<QString, templateSchema::itemProperty> get_iP_Hash_For(const QList<templateSchema::itemProperty>& listOf_iP){
	QHash<QString, templateSchema::itemProperty> resultHashTable;
	for (const auto& iP : listOf_iP){
	 resultHashTable[iP.key] = iP;
	}
	return resultHashTable;
}

bool isUnder(const JsonIO::JsonPath& comparedPath, const JsonIO::JsonPath& prefixPath){
	if (comparedPath.size() < prefixPath.size()){
		return false;
	}
	if (!(comparedPath.mid(0, prefixPath.size()) == prefixPath)){
		return false;
	}
	return true;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_For_Basic(){
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_Basic);
	return result;
}
const QHash<QString, templateSchema::itemProperty>& iP_Hash_For_Health(){
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_Health);
	return result;
}
const QHash<QString, templateSchema::itemProperty>& iP_Hash_For_General(){
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_General);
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
        result = UITree::translate(lastNode.key, UITree::dictFor(path));
	}
	return result;
}
// 删除了暂时没用的函数 func0xAA
}                                                           // Anoymous END


namespace UITree{                                           // UITree BEGIN

// 大肥鱼指出排序可以内嵌在 makeModel 里，我先不看示例代码，自己试着实现一下
void makeModel(
	QStandardItem* parentItem
  , QJsonValue rootValue
  , const JsonIO::JsonPath& parentPath
  , const QHash<JsonIO::JsonPath, JsonIO::JsonPathSheet>& relativeHashTable
  )
{
	const auto& it = relativeHashTable.constFind(parentPath);  // 寻找孩子
	
	if (it != relativeHashTable.constEnd()){                   // 如果能找到就正常继续
		auto childPath_s = it.value();                     
		
		const auto& refDict = dictFor(parentPath);                // 默认回退对排序无影响
		auto orderOf = [&refDict](const JsonIO::JsonPath& path){  // 现在知道引用什么了，是 refDict 字典
			if (const auto& v = path.last();v.type != JsonIO::PathType::key){
				return v.index;                                              // 实验场中忽略了数组，这里需要加上，因为数组天然自带排序，按原先的数组的顺序就行
			}
			const auto it = refDict.constFind(path.last().key);
			return it != refDict.constEnd() ? it->order : INT_MAX;
		};
		
		std::stable_sort(childPath_s.begin(), childPath_s.end()
			, [&orderOf](const JsonIO::JsonPath& pA, const JsonIO::JsonPath pB){
				return orderOf(pA) < orderOf(pB);
			}
	);
		
		for (const auto& childPath : childPath_s){
			QString itemTitle = titleOf(rootValue, childPath);
			QStandardItem* childItem = new QStandardItem(itemTitle);
	
			childItem->setData(QVariant::fromValue(childPath), PathRole);
			parentItem->appendRow(childItem);
			// 本来想着按照 KindRole 给左侧树状视图加标记做高亮，但是显然现在的核心功能用不到这个，先占个位置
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


const QHash<QString, templateSchema::itemProperty>& dictFor(const JsonIO::JsonPath& path){
	if (isUnder(path, templates_AK::path::archiveBasic)){
	 return iP_Hash_For_Basic();
   }else
	if (isUnder(path, templates_AK::path::archiveHealth)){
	 return iP_Hash_For_Health();
   }else {                                                    // 最终回退：通用翻译字典
	   return iP_Hash_For_General();
	 }
  }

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

}                                                           // UITree END
