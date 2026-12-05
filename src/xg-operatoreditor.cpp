#include "xg-operatoreditor.hpp"
#include "ui_xg-operatoreditor.h"
#include "LogicParts/jsonUtils/jsonio.hpp"

#include <QStandardItemModel>
#include <QSplitter>
#include <QPushButton>


// 构造函数
XG_OperatorEditor::XG_OperatorEditor(QWidget *parent)
    : QMainWindow(parent)
    , editor_UI(new Ui::XG_OperatorEditor)
{
	// 这个函数对应的代码是根据 .ui 文件自动生成的，内置了一些 UI 控件初始化
	// 所以如果不满意可以在这一行代码之后再写代码覆盖默认初始化
    editor_UI->setupUi(this);
    
}

bool XG_OperatorEditor::setRootObject ( const QJsonObject& rootObj )
{
	this->rootObj = rootObj;
	return true;
}


XG_OperatorEditor::~XG_OperatorEditor() = default;

#include "moc_xg-operatoreditor.cpp"
