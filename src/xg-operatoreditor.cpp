#include "xg-operatoreditor.h"
#include "ui_xg-operatoreditor.h"

XG_OperatorEditor::XG_OperatorEditor(QWidget *parent)
    : QMainWindow(parent)
    , m_ui(new Ui::XG_OperatorEditor)
{
    m_ui->setupUi(this);
}

XG_OperatorEditor::~XG_OperatorEditor() = default;

#include "moc_xg-operatoreditor.cpp"
