// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "jsonStatus.hpp"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QString>
#include <QList>
#include <QJsonParseError>
#include <QHash>

/**
* @brief 
* 本文件和 jsonio.cpp 是处理编辑器中 json 存档文件的后端代码，保有如下内容
* PathNode 结构 - 路径节点
* JsonPath == QList\<PathNode\> - 存储一条路径
* JsonPathSheet == QList\<JsonPath\> - 存储一张路径表
* 
* KeyOrIndex 结构 - 和 PathNode 一样，只是允许隐式转换，正常情况应优先使用 PathNode
* 
* 封装了一个 Doc 类，用于管理多个 Json 文档，更多内容请看 “Doc 类使用说明”
* 
*/


namespace JsonIO {

// ------------------------------------------------------------路径节点 BEGIN
enum class PathType{
	key = 0,                                                // 键，字符串
	index = 1,                                              // 数组下标，数字
};

struct PathNode
{
public:
    PathType type = PathType::key;                                       // 判断类型
    QString key; 
    int index = -1;

public:
    static PathNode fromKey(const QString setKey);
    static PathNode fromIndex(const int setIndex);
    
    inline bool operator == (const PathNode& another_PathNode) const
    {
		return 
			type == another_PathNode.type &&
			key == another_PathNode.key && 
			index == another_PathNode.index ;
	}
	inline bool operator != (const PathNode& another_PathNode) const
	{
		return !(*this == another_PathNode);
	}
	
	
// ------------------------------------------------------------路径节点 END
};
using JsonPath = QList<PathNode>;                            // 让 JsonPath 成为一个类型别名，
using  JsonPathSheet = QList<JsonPath>;                     // 这个是存储路径的表

// 这个函数只实现了节点的哈希, 路径的哈希已经有实现
inline size_t qHash(const PathNode& node, size_t seed = 0) noexcept
{
	seed = ::qHash(static_cast<int>(node.type), seed);
	return node.type == PathType::key ? 
			::qHash(node.key, seed)
			:  ::qHash(node.index, seed);
}


QJsonValue load(
	const QString& filePath
  , Responses* responseCode = nullptr
  );

bool saveTo (
	const QString& filePath
  , const QJsonObject& saveRootObj
  , Responses* responseCode = nullptr
  );

// 把 goJson 函数打包成一个最少只需要一个 根对象 参数的刷新原始表函数
JsonPathSheet refreshPathSheet(
	const QJsonValue& rootV
  , Responses* err = nullptr
  , JsonPath nowPath = {}
  );

QJsonValue valueAt ( const QJsonValue& srcValue, const JsonPath& location, Responses* responseCode = nullptr );

QJsonValue creatAt(const QJsonObject& rootObj, const JsonPath& path
  , const QString& newKey, const QJsonValue& newValue
  , Responses* responseCode = nullptr
  );

QJsonValue removeAt(
	const QJsonValue& srcValue
  ,const JsonPath& location
  ,Responses* responseCode=nullptr
  );


struct KeyOrIndex{
	PathType type = PathType::key;
	QString key = ""; 
	int index = -1;
	
	// 这里就不适用 explicit 了，因为我需要用隐式转换来方便使用
	KeyOrIndex(const QString& setKey) : key(setKey){type = PathType::key;};
	KeyOrIndex(int setIndex) : index(setIndex){type = PathType::index;};
};
JsonPath subPath(const JsonPath& parentPath, KeyOrIndex subNode);

bool isVisible(const QString& key) ;

const QString response_cast(const Responses& responseCode);

// 要求参数就必须是数组，从源头杜绝传错参数问题（依赖编译器检查）
const JsonPath arrayToPath(const QJsonArray& anchor, JsonIO::Responses* responseCode = nullptr);

  
/* NOTE Docs 类使用说明：
 * （风格仿照 Qt 文档）
 * 
 * 摘要：
 * 本类封装了一个 XG 编辑器可解析的 Json 对象，通过加载本编辑器可解析的文件来创建。 更多内容见下
 * 
 * 另请参阅： PathNode 结构
 * 			JsonPath 类型别名
 * 
 * dataSet -------------------------------
 * enum class Responses responseCode 
 * 状态码，判断状态用的，默认为 Undefined ，执行完函数并一切正常后应转为 OK
 * 
 * QJsonValue value 
 * 最终的值，应该在一切正常之后再取这个值
 * 
 * 使用建议：
 * auto someValue = 返回 dataset 的函数
 * if (someValue.responseCode != Responses::OK ){
 * 		执行错误处理
 * }
 * 使用 someValue.value 
 * ================================================ END
 * 
 * 公共函数成员: ==================================== BEGIN
 * 
 * Docs 构造函数 -------------------
 * 重载 (const QString& filePath)
 * 从给定的文件路径中进行解析并创建以该文件为模板的对象
 * 
 * 重载 ()
 * 进行默认构造；
 * 
 * 另请参见： setRoot()
 * 
 * void setRoot -------------------
 * 按照给出的路径重新加载 Json 文件
 * 
 * 另请参见： 构造函数
 * 
 * get ----------------------------
 * 获取指定 Json 路径的 dataset
 * 
 * add ----------------------------
 * 给定 键 要加入的值 一个容器路径 ，对 rootObj 插入你要加入的值
 * 给定的键在目标容器为数组时会被忽略
 * 
 * NOTICE 注意：该函数 直接操作根对象并返回一个存有状态码和最终结果的 dataset
 * NOTICE 对于本函数，你应该主要检查 dataSet 中的 responseCode
 * 如果失败，不会对根对象进行修改
 * 
 * remove -------------------------
 * 给定 一个值的具体路径，对 rootObj 删除对应的键值对
 * 
 * CAUTION 注意：本编辑器设计不允许删除标量键值对（我在想要不要把这个设计解除掉，因为增删属性是一件很正常的事情）
 * NOTICE 注意：该函数 直接操作根对象并返回一个存有状态码和最终结果的 dataset
 * NOTICE 对于本函数，你应该主要检查 dataSet 中的 responseCode
 * 如果失败，不会对根对象进行修改
 * 
 * replace -------------------------
 * 给定 一个新的值 要替换的值的具体路径，对 rootObj 对应的键替换值
 * 
 * NOTICE 注意：该函数 直接操作根对象并返回一个存有状态码和最终结果的 dataset
 * NOTICE 对于本函数，你应该主要检查 dataSet 中的 responseCode
 * 如果失败，不会对根对象进行修改
 * 
 * saveTo --------------------------
 * 给定 一个文件路径 将对象序列化成文件存入对应路径。
 * 成功返回 true
 * 失败返回 false
 * 
 * =================================================== END
 */
class Docs{
	
private:

	bool isOK = false;                                         // 默认不应该是 OK 的，因为刚把对象创建出来的时候还没加载文件
	bool isModified = false;
	JsonPathSheet pathSheet;
	QJsonObject rootObj;
	
public:
	struct dataSet{
	 QJsonValue value = QJsonValue::Undefined;
	 Responses responseCode = Responses::Undefined;
   // 两个默认值都是未定义，这样要是发现哪里出现了未定义，就知道
   // 不是状态码没传进去，就是左耳进右耳出了
   };
	
	inline Docs() = default;                                   // 你要是想做一个默认构造的，也中，允许。记得配合 setRoot 函数
	explicit Docs(const QString& filePath);
 // 这个函数的作用和构造函数一样，只不过是能随时用的
	Responses setRoot(const QString& filePath);
	
	inline bool statu() const
	{
		return isOK;
	}
	
	inline bool modificationState() const
	{
		return isModified;
	}
	
	inline JsonPathSheet fullPathSheet() const
	{
		return pathSheet;
	}
	
	inline QJsonObject rootObject() const
	{
		return rootObj;
	}
	
	JsonIO::Responses refresh();
	
	dataSet get(const JsonPath& location) const;
	
	dataSet add(const QString& whatName, const QJsonValue& whatValue, const JsonPath& toWhere);
	dataSet remove ( const JsonPath& what );
	dataSet replace(const QJsonValue& whatValue, const JsonPath& toWhere);
	
	JsonIO::Responses saveTo(const QString& filePath) ;
	JsonIO::Responses exportTo(const QString& filePath);
	
};

Docs findConfig(Docs src_Document, Responses* responseCode = nullptr);

}                                                           // 命名空间结束标志


// 元信息必须是全局声明，所以把它搬到最底下来了
Q_DECLARE_METATYPE(JsonIO::JsonPath);
