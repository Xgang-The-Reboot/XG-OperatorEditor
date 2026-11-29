#pragma once

#include <QJsonDocument>
#include <QJsonObject>
#include <QString>

namespace JsonIO {
bool loadJson(const QString& filePath, QJsonObject& rootObj, QString *error = nullptr);
// 				一个只读的路径 ^^^^^^^^^	要拿出来一个根对象		如果报错就传报错信息  ^^^^^^
bool saveJson(const QString& filePath, QJsonObject& saveRootObj, QString *error = nullptr);
bool isXG_EditorFile(QJsonObject rootObj);

}                                                           // 命名空间结束标志
