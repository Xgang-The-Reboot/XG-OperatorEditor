#include "xg-operatoreditor.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    XG_OperatorEditor w;
    w.show();

    return app.exec();
}

