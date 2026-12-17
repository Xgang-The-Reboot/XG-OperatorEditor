#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"
#include "LogicParts/jsonUtils/jsontree_UI.hpp"
#include <climits>

namespace{                                                  // Anoymous BEGIN
QHash<QString, templateSchema::itemProperty> get_iP_Hash_For(const QList<templateSchema::itemProperty>& listOf_iP){
	QHash<QString, templateSchema::itemProperty> resultHashTable;
	resultHashTable.reserve(10);                               // 预留十个位置
	for (const auto& iP : listOf_iP){
	 resultHashTable[iP.key] = iP;
	}
	resultHashTable.squeeze();                                 // 用不完的空间再释放
	return resultHashTable;
}

bool isUnder(const JsonIO::JsonPath& comparedPath, const JsonIO::JsonPath& prefixPath){
	if (comparedPath.size() < prefixPath.size()){
		return false;
	}
	
	// 和给出的前缀比较一下，看看能不能对上，这就够了，isUnder 的语义工作已经结束了，接下来就看开发者怎么办了
	if (!(comparedPath.mid(0, prefixPath.size()) == prefixPath)){
		return false;
	}
	return true;
}

// 注意这些返回引用的函数都是返回静态变量的引用，静态变量的地址和堆栈无关
// -------------------------------------------------------------- BEGIN
const QHash<QString, templateSchema::itemProperty>& iP_Hash_GENERAL()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_General);
	return result;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_Operator()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_Operator);
	return result;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_Basic()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_Basic);
	return result;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_BasicScalars()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_BasicScalars);
	return result;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_BasicDate_of_Birth()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_BasicDate_of_Birth);
	return result;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_LINGUIST()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_Linguist);
	return result;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_Promotion()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_Promotion);
	return result;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_File()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_File);
	return result;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_Clinical()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_Clinical);
	return result;
}

const QHash<QString, templateSchema::itemProperty>& iP_Hash_Story()
{
	static const QHash<QString, templateSchema::itemProperty> result = get_iP_Hash_For(templates_AK::schema::itemProperty_Story);
	return result;
}

// ----------------------------------------------------------------- END

QString titleOf ( const QJsonValue& rootValue,const JsonIO::JsonPath& path )
{
	QString result;
	const JsonIO::PathNode& lastNode = path.last();
	
	// 是数组元素就进去拿 "title" 或 "name" ，title 优先（如果有 SuperBoy 整出来个 name/title 都含有，多少给人兜个底）
	if (lastNode.type == JsonIO::PathType::index){
		const QJsonObject& tempObj = JsonIO::valueAt(rootValue, path).toObject();
		
		if (tempObj.contains(QStringLiteral("title")))
		{
			result = tempObj.value(QStringLiteral("title")).toString();
		}
		else
			if (tempObj.contains(QStringLiteral("name")))
		{
			result = tempObj.value(QStringLiteral("name")).toString();
		}
		else
		{
            result = QStringLiteral("[%1]").arg(lastNode.index);
        }
	
	// 不是数组元素就进翻译体系
    }else{
        result = UITree::translate(lastNode.key, UITree::dictFor(path));
	}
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
	resultHashTable.reserve(40);
	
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
	// 测出来模板文件会让 QHash 有 34 个键值对，那就设置一个 40 吧
	resultHashTable.squeeze();
	return resultHashTable;
}


const QHash<QString, templateSchema::itemProperty>& dictFor(const JsonIO::JsonPath& path){
	
	// 我靠怎么标量翻译能翻译到但是排序不排了？？？
	// 推测是 render 创建控件的时候出问题了
	// 确定了，是 render 函数根本就没写排序，所以不是 bug 是 功能缺失

	// 难绷，忘了先判空了，直接对一个空路径取最后只能取到 棍木 
	if (!path.isEmpty() && path.last().type == JsonIO::PathType::index)
	{
		return iP_Hash_GENERAL();
	}
	if (
	 isUnder(path, templates_AK::path::archiveCode) || 
	 isUnder(path, templates_AK::path::archiveName)
   ){
		return iP_Hash_LINGUIST();
	}
	if (isUnder(path, templates_AK::path::archiveStory)){
		return iP_Hash_Story();
	}
	if (isUnder(path, templates_AK::path::archiveBasic_Scalars)){
		return iP_Hash_BasicScalars();
	}
	if (isUnder(path, templates_AK::path::archiveDate_Of_Birth)){
		return iP_Hash_BasicDate_of_Birth();
	}
	if (isUnder(path, templates_AK::path::archiveBasic)){
		return iP_Hash_Basic();
	}
	if (isUnder(path, templates_AK::path::archiveClinical)){
		return iP_Hash_Clinical();
	}
	if (isUnder(path, templates_AK::path::archiveFile)){
		return iP_Hash_File();
	}
	if (isUnder(path, templates_AK::path::archivePromotion)){
		return iP_Hash_Promotion();
	}
	if (isUnder(path, templates_AK::path::archiveOperator)){
		return iP_Hash_Operator();
	}
	
	// 最终回退：通用表，因为有些内容确实通用，也可以给之后留个兜底
	return iP_Hash_GENERAL();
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
