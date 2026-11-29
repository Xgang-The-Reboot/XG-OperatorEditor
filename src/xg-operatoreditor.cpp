#include "xg-operatoreditor.hpp"
#include "ui_xg-operatoreditor.h"
#include "LogicParts/jsonio.hpp"

#include <QSplitter>
#include <QPushButton>

XG_OperatorEditor::XG_OperatorEditor(QWidget *parent)
    : QMainWindow(parent)
    , editor_UI(new Ui::XG_OperatorEditor)
{
    editor_UI->setupUi(this);

    // QSplitter 默认按子控件的 sizeHint 分配初始宽度。
    // 右侧 QScrollArea 的 sizeHint 很小，所以初始时左侧 QTreeView 会占满。
    // 这里显式指定初始宽度：左侧导航 240px，剩余空间全部给右侧编辑区。
    editor_UI->splittedView->setStretchFactor(0, 1);
    editor_UI->splittedView->setStretchFactor(1, 2);
    editor_UI->splittedView->setSizes({240, 520});
    connect(editor_UI->saveButton_test, &QPushButton::clicked, this, &XG_OperatorEditor::testJsonSave);

}

XG_OperatorEditor::~XG_OperatorEditor() = default;

// 测试代码，实际中肯定不会让这种变量存在于整个程序生命周期的---BEGIN
QJsonObject testRootJsonObj;
// --------------------------------------------------- END

void XG_OperatorEditor::testJsonLoad()
{
    const QString path = "/home/nozmot/projects/QT-projects/XG-OperatorEditor/DesignMaterials/ExampleOperator.json";
    QString errReason;
    if (!JsonIO::loadJson(path
                        , testRootJsonObj
                        , &errReason)){
        editor_UI->statusBar->showMessage(errReason);
    }else{
        editor_UI->statusBar->showMessage("文件打开成功", 3000);
        QJsonObject operatorObj = testRootJsonObj.value("operator").toObject();
        QString archive_25Text = operatorObj.value("archive").toObject()
                                                .value("materials").toObject()
                                                .value("main").toObject()
                                                .value("25").toObject()
                                                .value("text").toString();
        editor_UI->textEdit_test->append(archive_25Text);
    }
}



// 先硬编码包装一个Json对象，测试一下保存能不能正常进行，我知道代码很烂
// 先这么试一试
void XG_OperatorEditor::testJsonSave()
{
    // 测试变量起点--------------------- BEGIN
    // 加缩进是为了更清楚一点
    QJsonObject declarationObj = testRootJsonObj.value("declaration").toObject();
    QJsonObject operatorObj = testRootJsonObj.value("operator").toObject();
        QJsonObject archiveObj = operatorObj.value("archive").toObject();
            QJsonObject healthArchiveObj = archiveObj.value("health").toObject();
            QJsonObject materialArchiveObj = archiveObj.value("materials").toObject();
                QJsonObject mainMaterialObj = materialArchiveObj.value("main").toObject();
    // ------------------------------- END

    // NMM = NewMainMaterial
    QJsonObject NMM_data;
    NMM_data.insert("title", "信赖 50");
    NMM_data.insert("text", "这是一个新增的Json文本");
    NMM_data.insert("isEnable", true);
    mainMaterialObj.insert("50", NMM_data);
    materialArchiveObj.insert("main", mainMaterialObj);
    archiveObj.insert("materials", materialArchiveObj);
    operatorObj.insert("archive", archiveObj);
    testRootJsonObj.insert("operator", operatorObj);

    if(QString errReason ; !JsonIO::saveJson("/home/nozmot/projects/QT-projects/XG-OperatorEditor/ExampleSave.json", testRootJsonObj, &errReason)){
        editor_UI->statusBar->showMessage(errReason, 3000);
        return;
    }else{
        editor_UI->statusBar->showMessage("保存成功", 3000);
        return;
    }
}



#include "moc_xg-operatoreditor.cpp"
