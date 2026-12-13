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

// DeepSeek 提示这里用的是相等比较，能跑，但是无法翻译到下面的内容，也就是说目前只能翻译一个标题，不能翻译一整个容器
// 所以她提出 ~~(细节“她”)~~ 比较前缀来选择字典，这样就能实现一整个容器都能翻译了
// 至于如何防止重复计算导致的无用性能损耗：用 static 关键字，这个关键字在函数定义内部用的时候就是告诉函数这个变量仅需要初始化一次，递归调用来了也改不掉
const QHash<QString, templateSchema::itemProperty>& dictFor(const JsonIO::JsonPath& path){
	QHash<QString, templateSchema::itemProperty> result;
	if (isUnder(path, templates_AK::path::archiveBasic)){
			return iP_Hash_For_Basic();
	}else
		if (isUnder(path, templates_AK::path::archiveHealth)){
			return iP_Hash_For_Health();
	}else {                                                    // 最终回退：通用翻译字典
		return iP_Hash_For_General();
	}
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
        result = translate(lastNode.key, dictFor(path));
	}
	return result;
}

// 不像是人能写出来的代码，我在头晕的时候瞎写的，不知道什么时候有用，先留着吧。
// 可能作用让大肥鱼点出了，但是我不理解，所以这个函数对我来说暂时没意义，先用无意义名称占个位置
JsonIO::JsonPathSheet func0xAA(
	const JsonIO::JsonPath& containerLocation
  ){
	JsonIO::JsonPathSheet result;
	const auto refDict = dictFor(containerLocation);
	for (const auto& v : refDict){                             // 我知道是不定顺序的，但本来这里的数据就是没顺序的
		result.append(JsonIO::subPath(containerLocation, v.key));
	}
	
	auto orderOf = [&](const JsonIO::JsonPath& path){
		const auto it = refDict.constFind(path.last().key);
		return it != refDict.constEnd() ? it->order : INT_MAX;
	};
	
	std::stable_sort(result.begin(), result.end(), 
	[&orderOf](const JsonIO::JsonPath& pA, const JsonIO::JsonPath& pB){
		return orderOf(pA) < orderOf(pB);
		}
   );
	return result;
}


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
		auto childPath_s = it.value();                     // 大肥鱼说的应该就是这里，现在这里的 childPath_s 是常量引用，但是要想对它排序，必须要复制一份过来
		
		const auto& refDict = dictFor(parentPath);
		auto orderOf = [&](const JsonIO::JsonPath& path){             // 不知道引用什么，那我先全部引用
			if (const auto& v = path.last();v.type != JsonIO::PathType::key){
				return v.index;                                              // 实验场中忽略了数组，这里需要加上，因为数组天然自带排序，按原先的数组的顺序就行
			}
			// const auto& refDict = dictFor(parentPath); // 翻阅示例代码前的原位置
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
		// 上面必须是 .size()-1 多减了（比如 -2）就会出现整体错位，有一些被吞掉，少减了……直接整个树都没了
		resultHashTable[parentPath].append(path);                 // 自动处理分类关系，层数不对自动开新键值对
	}
	return resultHashTable;
}
}                                                           // UITree END
