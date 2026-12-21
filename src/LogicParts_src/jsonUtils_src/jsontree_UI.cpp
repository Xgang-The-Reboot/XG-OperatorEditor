#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"
#include "LogicParts/jsonUtils/jsontree_UI.hpp"
#include <climits>

namespace{                                                  // Anoymous BEGIN
// QHash<QString, generalSchema::itemProperty> get_iP_Hash_For(const QList<generalSchema::itemProperty>& listOf_iP){
// 	QHash<QString, generalSchema::itemProperty> resultHashTable;
// 	resultHashTable.reserve(listOf_iP.size());                 // 预留十个位置
// 	for (const auto& iP : listOf_iP){
// 	 resultHashTable[iP.key] = iP;
// 	}
// 	return resultHashTable;
// }
// 
// bool isUnder(const JsonIO::JsonPath& comparedPath, const JsonIO::JsonPath& prefixPath){
// 	if (comparedPath.size() < prefixPath.size()){
// 		return false;
// 	}
// 	
// 	// 和给出的前缀比较一下，看看能不能对上，这就够了，isUnder 的语义工作已经结束了，接下来就看开发者怎么办了
// 	if (!(comparedPath.mid(0, prefixPath.size()) == prefixPath)){
// 		return false;
// 	}
// 	return true;
// }

QString titleOf ( const QJsonValue& rootValue,const JsonIO::Docs& config , const JsonIO::JsonPath& path )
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
	
	// 不是数组元素就进翻译体系，这里需要用到配置文件
    }else{
        result = UITree::translate(lastNode.key, UITree::dictFor(path,config));
	}
	return result;
}

}                                                           // Anoymous END


namespace UITree{                                           // UITree BEGIN

void makeModel(
	QStandardItem* parentItem,
	QJsonValue rootValue,
	const JsonIO::Docs& config,
	const JsonIO::JsonPath& parentPath,
	const QHash< JsonIO::JsonPath,
	JsonIO::JsonPathSheet >& relativeHashTable)
{
	const auto& it = relativeHashTable.constFind(parentPath);  // 寻找孩子
	
	if (it != relativeHashTable.constEnd()){                   // 如果能找到就正常继续
		auto childPath_s = it.value();                     
		
		// 扁平化更新 Pt.2 NOTICE 更新标记 ----------------------------------------------------- BEGIN
		const auto& refDict = dictFor(parentPath, config);
		auto orderOf = [&refDict](const JsonIO::JsonPath& path){
			if (const auto& v = path.last();v.type != JsonIO::PathType::key){
				return v.index;
			}
			const auto it = refDict.constFind(path.last().key);
			return it != refDict.constEnd() ? it->order : INT_MAX;
		};
		
		std::stable_sort(childPath_s.begin(), childPath_s.end()
			, [&orderOf](const JsonIO::JsonPath& pA, const JsonIO::JsonPath pB){
				return orderOf(pA) < orderOf(pB);
			}
	);
		// 更新标记 ---------------------------------------------------------------------------- END
		
		for (const auto& childPath : childPath_s){
			QString itemTitle = titleOf(rootValue,config, childPath);
			QStandardItem* childItem = new QStandardItem(itemTitle);
	
			childItem->setData(QVariant::fromValue(childPath), PathRole);
			parentItem->appendRow(childItem);
			// 本来想着按照 KindRole 给左侧树状视图加标记做高亮，但是显然现在的核心功能用不到这个，先占个位置
			makeModel(childItem,rootValue,config, childPath, relativeHashTable);
		}
	}
}

// 扁平化更新 Pt.2 NOTICE >> 不动 << 此函数
QHash<JsonIO::JsonPath, JsonIO::JsonPathSheet> makeChildPathTable (
	const JsonIO::JsonPathSheet& pathSheet,                    // 通过 goJson 函数拿到的路径表是一个全量路径表
	const QJsonValue& rootValue
  )
{
	QHash<JsonIO::JsonPath, JsonIO::JsonPathSheet> resultHashTable;
	resultHashTable.reserve(pathSheet.size());
	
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

const QHash<QString, generalSchema::itemProperty> dictFor(
	const JsonIO::JsonPath& pathOfFile,
	const JsonIO::Docs& usingConfig,
	JsonIO::Responses* responseCode
  ){
	using namespace JsonIO;
	QHash<QString, generalSchema::itemProperty> result;
	
	// 兜底的通用表，声明并直接生成
	QHash<QString, generalSchema::itemProperty> generalResult;
	const auto iP_Obj_GENERAL = usingConfig.get(
		{PathNode::fromKey("itemProperty"), PathNode::fromKey("GENERAL")}
		).value.toObject();
	for (auto it = iP_Obj_GENERAL.constBegin();it != iP_Obj_GENERAL.constEnd();it++){
		generalResult[it.key()] = (generalSchema::iP_cast(it));
	}
	
	// 数组元素分支和空路径，使用默认通用表
	if ( pathOfFile.isEmpty() || pathOfFile.last().type == PathType::index){
		return generalResult;
	}

	// 对象分支就麻烦了，但是大肥鱼察觉到目前所有的数组节点都是尾巴，
	// ~~也就是说所有的需要用到特定 iP 的路径都是纯对象路径~~ 不是，有一个反例，就是精英化材料，对象里套数组里套对象
	// 在这个前提下，就可以规定一个特殊间隔符用于路径拼接
	// 并且这个访问是单向的，档案文件需要访问配置文件，但是没有必要从配置文件反推档案文件，即使从技术上可以实现
	// 特殊问题特殊解决，就这么办
	else{
		QStringList pathNodesOfConfig;
		for (const auto& node : pathOfFile){
			
			// 这里原先有一个遇到身体为数组下标的就直接断言的代码，然后成功坑了自己，精英化材料编辑区中就是有身子为数组下标的节段
			
			pathNodesOfConfig.append(node.key);
		}
		
		// 进行 iP 表的选取，规则是：能匹配到就使用对应的表，否则回退到上一级再继续查询
		while(!pathNodesOfConfig.isEmpty())
		{
			if (const auto ds = usingConfig.get(
				{PathNode::fromKey("itemProperty"), PathNode::fromKey(pathNodesOfConfig.join(QLatin1Char('/')))}
			); ds.responseCode == Responses::OK)
			{
				const auto& iP_Obj = ds.value.toObject();
				for (auto it = iP_Obj.constBegin();it != iP_Obj.constEnd();it++)
				{
					auto temp_iP = generalSchema::iP_cast(it);
					
					if (it.key() == QStringLiteral(".self")){               // 进行 .self 占位替换以兼容 titleOf
						temp_iP.key = pathOfFile.last().key;
					}
					
					result[temp_iP.key] = temp_iP;
				}
				break;
			}
			pathNodesOfConfig.removeLast();
		}
		
		// 最后看一眼是不是空了，如果路径空了就一定有问题，说明查完了都没有可用的配置，赶紧退回一个普通表
		if (pathNodesOfConfig.isEmpty()){
			result = generalResult;
		}
	}
	if (responseCode){
		*responseCode = Responses::OK;
	}
	return result;
};

// 用来获取标题的，是 makeModel 的附属函数
QString translate(
const QString& src_text
, const QHash<QString, generalSchema::itemProperty>& dictionary 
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
