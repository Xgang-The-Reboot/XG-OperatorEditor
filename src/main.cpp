#include "xg-operatoreditor.hpp"
#include <QApplication>

#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/jsonio.hpp"
#include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    XG_OperatorEditor MainEditorWindow;
    
	auto testingDelete = templates_AK::path::archiveVoice;     // 删除的话麻烦在需要手动添一个节点，不过不是什么麻烦事，接下来就是进行类包装，这一部分自动进行
	testingDelete.append(JsonIO::PathNode::fromIndex(0));
	
	JsonIO::Docs nozmot(templates_AK::path::EXAMPLE_FILE);
	if(nozmot.isOK){
		qDebug() << "文件是正常的";
	}
	auto nozmotBasicInfo = nozmot.get(templates_AK::path::archiveBasic).value.toObject();
	qDebug() << nozmotBasicInfo.value("name").toObject()
   .value("cn").toString();
	nozmot.remove(testingDelete);
	nozmot.saveTo("/home/nozmot/projects/QT-projects/XG-OperatorEditor/ExampleSave.json");
    MainEditorWindow.show();
    return app.exec();
}

