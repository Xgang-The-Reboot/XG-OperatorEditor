#include "xg-operatoreditor.hpp"
#include <QApplication>

#include "LogicParts/jsonio.hpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    XG_OperatorEditor MainEditorWindow;
    MainEditorWindow.show();
    MainEditorWindow.testJsonLoad();
    return app.exec();
}

