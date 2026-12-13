#include "xg-operatoreditor.hpp"
#include "ui_xg-operatoreditor.h"


#include <QStandardItemModel>

// 构造函数
XG_OperatorEditor::XG_OperatorEditor(QWidget *parent)
    : QMainWindow(parent)
    , editor_UI(new Ui::XG_OperatorEditor)
{
    editor_UI->setupUi(this);
    init_Model();
    init_EditorProperty();
}

XG_OperatorEditor::~XG_OperatorEditor() = default;

void XG_OperatorEditor::init_Model()
{
	UITree::makeModel(
	 editor_Model->invisibleRootItem()
   , testDoc.rootObject()
   , {}
   , UITree::makeChildPathTable(JsonIO::refreshRawData(testDoc.rootObject()), testDoc.rootObject()));
   editor_Model->setHorizontalHeaderLabels({testDoc.get(templates_AK::path::archiveBasic).value.toObject().value("name").toObject().value("cn").toString()});
   editor_UI->operatorArchiveIndex->setModel(editor_Model);
}

void XG_OperatorEditor::init_EditorProperty()
{
	editor_UI->operatorArchiveIndex->expandAll();
	editor_UI->operatorArchiveIndex->setEditTriggers(QAbstractItemView::NoEditTriggers);
}


#include "moc_xg-operatoreditor.cpp"
