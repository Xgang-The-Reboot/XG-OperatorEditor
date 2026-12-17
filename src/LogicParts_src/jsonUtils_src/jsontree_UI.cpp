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
	
	// BUG:
	//  目前出现了翻译不全的情况，调试初步发现是获取 iP 表的顺序有问题导致在翻译某些路径的时候用了错误的表导致翻译没获取到
	// 找到原因了，之前大肥鱼提醒过本次更新会导致无法通过本层表得到父节点译文
	// SOLUTION:
	// 有多种解决方案，
		// 翻译的时候多抬高一层找父节点表
		// 给子节点也放上父容器的名称 (已采用，逻辑可以说通)
	// 这两个解决方案都是可行且在理的
	// NOTICE 修复完毕，注释暂时留着提交时做存档

	// BUG:
	// 通用表根本没法使用，原因：会被上层给抢占掉，因为判定逻辑是 isUnder
	// SOLUTION:
	// 对这些路径进行特别判断，能命中就返回通用字典，但是那样维护起来太麻烦
	
	// BUG:
	// 我靠怎么标量翻译能翻译到但是排序不排了？？？
	// 推测是 render 创建控件的时候出问题了
	
	// NOTICE:
	// 这两个 bug 不影响所有数组标题获取，因为数组元素不走翻译系统，但也仅仅是标题的获取
	// 也不影响标量元素，因为标量的翻译依靠的是选择容器
	// 问题出在 对象 ，只要是对象都会出现翻译不全的问题
	//*另外一说，我喜欢用这些大写英文单词当标题的一大重要原因是：Kate 对一些特殊标记有高亮，真的很好用*
	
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
	
	// 最终回退：通用表，因为有些内容确实通用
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
