#include "xg-operatoreditor.hpp"
#include <QApplication>

#include "LogicParts/jsonUtils/jsonio.hpp"
#include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"
//调试期间用模板文件

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    XG_OperatorEditor MainEditorWindow;
    
    JsonIO::GetErrs errHandler;
    QJsonObject rootObj;
    JsonIO::loadJson(path_AK::ExampleFilePath, rootObj);
    JsonIO::refreshFileStruct(rootObj);
    
    QJsonValue operatorBasicInfo;
    if (!JsonIO::getAt(
		rootObj
	  , path_AK::archiveBasic
	  , operatorBasicInfo
	  , path_AK::archiveBasic.size()
	  , &errHandler)
	  ){
		qDebug() << "出错了！错误码是" <<  int(errHandler);
	}else{
		qDebug() << "成功访问！作为测试，获取到的干员名称是" <<  operatorBasicInfo.toObject()
												.value("name").toObject()
												.value("cn").toString() ; 
	}
	// 把前置的活都干完之后再显示界面
    MainEditorWindow.show();
    return app.exec();
}

