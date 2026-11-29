#include "LogicParts/jsonio.hpp"

#include <QFile>
#include <QJsonParseError>

// 这个函数只管能不能打开Json，但是内嵌了另一个管文件合法性的函数
bool JsonIO::loadJson(const QString& filePath, QJsonObject& rootObj, QString *error){
	QFile file(filePath);
	if(!file.open(QIODevice::ReadOnly)){
		if(error){
			*error = "打开文件失败";
		}
		return false;
	}
	const QByteArray binaryData = file.readAll();
	const QJsonDocument docJson = QJsonDocument::fromJson(binaryData);
	if(!docJson.isObject()){
		if(error){
			*error = "打开的不是JSON对象，可能是文件损坏或不完整";
		}
		return false;
	}
	rootObj = docJson.object();
	if(!isXG_EditorFile(rootObj)){
		if(error){
			*error = "不是本编辑器的文件，打开失败";
		}
		return false;
	}
	file.close();                                              // 用完别忘了还回去
	return true;
}

// 这个拿来查是不是合法文件
bool JsonIO::isXG_EditorFile(QJsonObject rootObj)
{
	if(rootObj.value("declaration").toObject()
			  .value("isFor_XG-editor").toBool()
   ){
		return true;
	}else{
		return false;
	}
}

// 需要提供 目标路径 根对象 (可选)您要存放错误信息的QString地址
bool JsonIO::saveJson ( const QString& filePath, QJsonObject& saveRootObj, QString* error )
{
    QFile file(filePath);
    if(!file.open(QIODevice::WriteOnly)){
        if(error){
            *error = "保存失败\n极有可能是程序权限不足\n若您有未保存的文档，则不建议您强行关闭程序";
        }
        return false;
    }
    QJsonDocument saveDoc(saveRootObj);
    QByteArray saveBinary = saveDoc.toJson();
    file.write(saveBinary);
    file.close();
    return true;
}
