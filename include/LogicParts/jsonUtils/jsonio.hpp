#pragma once

#include "jsonStatus.hpp"
#include "LogicParts/sheets.hpp"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QString>
#include <QList>
#include <QJsonParseError>


// 目前这个类里的函数都不能被主类连接上，是不是要把这些函数全都包裹在一个类里？再让主类(xg_operatoreditor)持有？
namespace JsonIO {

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


// 这个函数只管加载文件，最后会吐出来一个 QJsonObject，也就是 ↓ 这个
bool loadJson(const QString& filePath, QJsonObject& rootObj, QString* error = nullptr);
// 				一个只读的路径 ^^^^^^^^^	要拿出来一个根对象		如果报错就传报错信息  ^^^^^^

// 发现了 QSaveFile 类，考虑到安全性，我觉得可以试试用 QSaveFile 来重写这个函数
// 这个函数只管保存文件，所以传进去的根对象只读
bool saveJson(const QString& filePath, const QJsonObject& saveRootObj, QString* error = nullptr);
bool isXG_EditorFile(QJsonObject rootObj);

// 这个函数是 MVC 系统中从源文件拿取索引的，
// 根据 MVC 系统的结构设计，UI **不能** 直接从 Json 文档中拿数据，
// 得建立一个 Model 从这个模型里拿数据。
// 而 goJson 函数就是访问原始文档拿数据
bool goJson(const QJsonValue& rootV,JsonPath& nowPath, JsonPathSheet& pathSheet, int depth = 0);
// 把上面的 goJson 函数打包成一个最少只需要一个 根对象 参数的刷新文件结构函数，
// 该函数的主要作用是把创建空路径和路径表的工作放到里面了。既能避免 goJson 函数中不必要的每次创建，
// 也能尽量保证语义简洁和明确
JsonPathSheet refreshFileStruct(const QJsonValue& rootV, GetErrs* err = nullptr);

// 这个目前太高级，先显式传参看看实现，同时 bool 上下限比较广泛，简单实现先用 bool
bool getAt(const QJsonValue& srcValue
  , const JsonPath& location
  , QJsonValue& receiver
  , const int maxDepth	                  // 任意给定原则：路径深度在没确定前是任意的，但是一旦给了，在一定条件下就不能再变
  , GetErrs* err = nullptr
  , int depth=0);


}                                                           // 命名空间结束标志
