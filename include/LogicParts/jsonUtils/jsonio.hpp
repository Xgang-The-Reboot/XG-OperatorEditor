#pragma once

#include "jsonStatus.hpp"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QString>
#include <QList>
#include <QJsonParseError>


// 目前这个类里的函数都不能被主类连接上，是不是要把这些函数全都包裹在一个类里？再让主类(xg_operatoreditor)持有？
namespace JsonIO {

// ------------------------------------------------------------路径节点 BEGIN
struct PathNode                                             // segment 这个单词我比较陌生，改成 Node
{
public:
    enum class PathType{
        key,                                                // 键，字符串
        index,                                              // 数组下标，数字
    };
    PathType type = PathType::key;                                       // 判断类型
    QString key; 
    int index = -1;

public:
    static PathNode fromKey(const QString setKey);
    static PathNode fromIndex(const int setIndex);
};
using JsonPath = QList<PathNode>;                            // 让 JsonPath 成为一个类型别名，
using  JsonPathSheet = QList<JsonPath>;                     // 这个是存储路径的表
// ------------------------------------------------------------路径节点 END

QJsonValue load(const QString& filePath, Responses* responseCode = nullptr);

bool saveTo ( const QString& filePath, const QJsonObject& saveRootObj, Responses* responseCode = nullptr );


// 把 goJson 函数打包成一个最少只需要一个 根对象 参数的刷新原始数据函数，
JsonPathSheet refreshRawData(
	const QJsonValue& rootV
  , Responses* err = nullptr
  );

QJsonValue valueAt(
	  const QJsonValue& srcValue
	, const JsonPath& location
	, Responses* err = nullptr
  );

// 为什么明明有引用我却还使用指针？
// 因为 nullptr 确实好用，不关心错误状态码直接送你个空指针就完事了
// 讲真的，错误码机制确实好用，灵活了好多，bool 简单但是只有真假两种可能，一旦系统复杂起来 bool 就会比较吃力，
// 错误码机制只要数字是整形支持范围里的就能直接定义
QJsonValue creatAt(const QJsonObject& rootObj, const JsonPath& path
  , const QString& newKey, const QJsonValue& newValue
  , Responses* responseCode = nullptr);
  
QJsonValue removeAt(
	const QJsonValue& srcValue
  ,const JsonPath& location
  ,Responses* responseCode=nullptr);

  
class Docs {

public:
	struct dataSet{
		QJsonValue value = QJsonValue::Undefined;
		Responses resposeCode = Responses::Undefined;
		// 两个默认值都是未定义，这样要是发现哪里出现了未定义，就知道
		// 不是状态码没传进去，就是左耳进右耳出了
	};
	
public:
	explicit Docs(const QString& filePath);
	void setRoot(const QString& filePath);                     // 这个函数的作用和构造函数一样，只不过是能随时用的
	
	dataSet get(const JsonPath& location);
	dataSet add(const QString& whatName, const QJsonValue& whatValue, const JsonPath& toWhere);
	dataSet remove ( const JsonPath& what );
	dataSet replace(const QJsonValue& whatValue, const JsonPath& toWhere);
	bool saveTo(const QString& filePath);
	
	bool isOK = true;                                          // 这个健康状态得公开
private:
	
	QJsonObject rootObj;
};
}                                                           // 命名空间结束标志

