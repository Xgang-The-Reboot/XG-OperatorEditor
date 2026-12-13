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
	
	const auto Hash_Of_ChildPaths = UITree::makeChildPathTable(JsonIO::refreshRawData(testDoc.rootObject()), testDoc.rootObject());
	
	UITree::makeModel(
	 editor_Model->invisibleRootItem()
   , testDoc.rootObject()
   , {}
   , Hash_Of_ChildPaths
   );

   // 找名字，如果名字是空，兜底为未命名
	const auto& operatorNameLocation = JsonIO::subPath( JsonIO::subPath(templates_AK::path::archiveBasic, QStringLiteral("name")), QStringLiteral("cn"));
	QString operatorName = testDoc.get(operatorNameLocation).value.toString();
	if (operatorName.isEmpty()){
		operatorName = QStringLiteral("佚名干员");
	}
	editor_Model->setHorizontalHeaderLabels({operatorName});
	
	editor_UI->operatorArchiveIndex->setModel(editor_Model);
}

void XG_OperatorEditor::init_EditorProperty()
{
	editor_UI->operatorArchiveIndex->expandAll();
	editor_UI->operatorArchiveIndex->setEditTriggers(QAbstractItemView::NoEditTriggers);
}


#include "moc_xg-operatoreditor.cpp"
