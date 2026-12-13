#include "xg-operatoreditor.hpp"
#include <QApplication>

#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/jsonio.hpp"
#include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    XG_OperatorEditor MainEditorWindow;
	
    MainEditorWindow.show();
    return app.exec();
}

