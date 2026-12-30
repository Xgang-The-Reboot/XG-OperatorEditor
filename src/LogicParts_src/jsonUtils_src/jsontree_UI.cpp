#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/jsontree_UI.hpp"
#include <climits>

namespace{                                                  // Anoymous BEGIN

QString titleOf ( 
	const QJsonValue& rootValue,
	const JsonIO::Docs& config ,
	const JsonIO::JsonPath& path
  ){
	QString result;
	const JsonIO::PathNode& lastNode = path.last();
	
	// 是数组元素就进去拿 "title" 或 "name" ，title 优先（如果有 SuperBoy 整出来个 name/title 都含有，多少给人兜个底）
	if (lastNode.type == JsonIO::PathType::index){
		const QJsonObject& tempObj = JsonIO::valueAt(rootValue, path).toObject();
		
		if (tempObj.contains(QStringLiteral("title")))
		{
			result = tempObj.value(QStringLiteral("title")).toString();
		}else if (tempObj.contains(QStringLiteral("name")))
		{
			result = tempObj.value(QStringLiteral("name")).toString();
		}else
		{
            result = QStringLiteral("[%1]").arg(lastNode.index);
        }
	
	// 不是数组元素就进 Json 翻译体系，这里需要用到配置文件
    }else{
        result = UITree::translate(lastNode.key, UITree::dictFor(path,config));
	}
	return result;
}

const QStringList pathToStringList(const JsonIO::JsonPath& path){
	QStringList result;
	for (const auto& node : path){
		if (node.type == JsonIO::PathType::index){
			continue;
		}
		result.append(node.key);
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
	const QHash< JsonIO::JsonPath,JsonIO::JsonPathSheet >& relativeHashTable)
{
	const auto& it = relativeHashTable.constFind(parentPath);  // 寻找孩子
	
	if (it != relativeHashTable.constEnd()){                   // 如果能找到就正常继续
		auto childPath_s = it.value();
		
		const auto& refDict = dictFor(parentPath, config);
		
		auto orderOf = [&refDict](const JsonIO::JsonPath& path){
			if (const auto& v = path.last();v.type != JsonIO::PathType::key){
				return v.index;
			}
			const auto it = refDict.constFind(path.last().key);
			return it != refDict.constEnd() ? it->order : INT_MAX;
		};
		
		std::stable_sort(childPath_s.begin(), childPath_s.end()
			, [&orderOf](const JsonIO::JsonPath& pA, const JsonIO::JsonPath& pB){
				return orderOf(pA) < orderOf(pB);
			}
	);
		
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
	const JsonIO::JsonPath& pathOfDoc,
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
	if ( pathOfDoc.isEmpty() || pathOfDoc.last().type == PathType::index){
		return generalResult;
	}else{
		QStringList pathNodesOfConfig;
		for (const auto& node : pathOfDoc)
		{
			if (node.type == PathType::index){
				continue;
			}
			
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
						temp_iP.key = pathOfDoc.last().key;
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
  
  
// 大肥鱼提到“要保安全，必须要进行精确匹配，而不能使用继承模式”，这个不麻烦，
// NOTE 因为之前“偷懒”的忽略数组下标这个行为在这里帮了大忙
bool containsNewArrayItem(const JsonIO::Docs& doc, const JsonIO::Docs& config, const JsonIO::JsonPath& locationOfDoc)
{
	if (!config.statu() || locationOfDoc.isEmpty()){
		return false;
	}
	const QJsonObject& newValue_s = config.get({JsonIO::PathNode::fromKey(QStringLiteral("newValues"))}).value.toObject();
	QStringList locationStringList = pathToStringList(locationOfDoc);

	if( newValue_s.contains(locationStringList.join(QLatin1Char('/'))) ){
		return doc.get(locationOfDoc).value.isArray() || doc.get(locationOfDoc.mid(0, locationOfDoc.size()-1)).value.isArray();
	}
	
	return false;
}

QJsonValue getNewArrayValue(const JsonIO::Docs& config, const JsonIO::JsonPath& locationOfDoc)
{
	if (!config.statu()){
		return QJsonValue();                                      // 如果配置状态不正常，就返回一个默认构造，这也是 Qt 常做的
	}

	const QJsonObject& newValue_s = config.get({JsonIO::PathNode::fromKey(QStringLiteral("newValues"))}).value.toObject();
	QStringList locationStringList = pathToStringList(locationOfDoc);
	
	if (const QString l = locationStringList.join(QLatin1Char('/')); newValue_s.contains(l)){
		return newValue_s.value(l);
	}
	
	return QJsonValue();                                       // 如果找不到，照样返回默认构造

}



JsonIO::Responses addNewArrayItem(JsonIO::Docs& Doc, const JsonIO::Docs& config, const JsonIO::JsonPath& location_ToArrayOfDoc)
{
	if ((!Doc.statu()) || !(config.statu())){
		return JsonIO::Responses::NotFound;
	}
	
	// 这里敢写这么简单的判定的前提是 containsNewArrayItem 的正确执行，这就是分工明确的意义：我不需要考虑那么麻烦的事情，我只需要做好我自己的事情就行
	if (containsNewArrayItem(Doc, config, location_ToArrayOfDoc)){
		if (location_ToArrayOfDoc.last().type == JsonIO::PathType::index){
			return Doc.add("", getNewArrayValue(config, location_ToArrayOfDoc), location_ToArrayOfDoc.mid(0, location_ToArrayOfDoc.size()-1)).responseCode;
		}else{
			return Doc.add("", getNewArrayValue(config, location_ToArrayOfDoc), location_ToArrayOfDoc).responseCode;
		}
	}
	
	return JsonIO::Responses::NotFound;
}

  
}                                                           // UITree END
