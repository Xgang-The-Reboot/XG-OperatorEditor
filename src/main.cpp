#include "xg-operatoreditor.hpp"
#include <QApplication>

#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/jsonio.hpp"
#include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    XG_OperatorEditor MainEditorWindow;
	JsonIO::Docs nozmot(QStringLiteral("/home/nozmot/projects/QT-projects/XG-OperatorEditor/DesignMaterials/ExampleOperator.json"));
	
    MainEditorWindow.show();
    return app.exec();
}

