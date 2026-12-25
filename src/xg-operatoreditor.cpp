#include "xg-operatoreditor.hpp"
#include "ui_xg-operatoreditor.h"
#include "LogicParts/editArea_UI.hpp"

#include <QStandardItemModel>

// 构造函数
XG_OperatorEditor::XG_OperatorEditor(QWidget *parent)
    : QMainWindow(parent)
    , editor_UI(new Ui::XG_OperatorEditor)
{
    editor_UI->setupUi(this);
    this->setWindowTitle(appName);
    checkDocLoad(testDoc);
    init_Model();
    init_EditorProperty();
    
    connect(
	 editor_UI->operatorArchiveIndex->selectionModel()
   , &QItemSelectionModel::currentChanged
   , this
   , &XG_OperatorEditor::renderProxy
  );

  // 再简单测试一下保存能不能成，先用绝对路径。
	connect(
		editor_UI->act_saveFile, &QAction::triggered, 
		this, [this](){
			testDoc.saveTo("PATH_YOU_LIKE");
		}
	  );
}

XG_OperatorEditor::~XG_OperatorEditor(){
	delete char_sd_0000;
	delete char_kt_0000;
	// 彩蛋归彩蛋，内存安全还是要保护一下的
};

	


void XG_OperatorEditor::reset_Model()
{
	if(editor_Model->rowCount() > 0){
		editor_Model->removeRows(0, editor_Model->rowCount());    // 怪哦，模型倒是提供了批量删除
	}
	
	testDoc.refresh();
	const auto Hash_Of_ChildPaths = UITree::makeChildPathTable(testDoc.fullPathSheet(), testDoc.rootObject());

	UITree::makeModel(
	 editor_Model->invisibleRootItem()
   , testDoc.rootObject()
   , configDoc
   , {}
   , Hash_Of_ChildPaths
   );
}

void XG_OperatorEditor::init_Model()
{
	testDoc.refresh();
	const auto Hash_Of_ChildPaths = UITree::makeChildPathTable(testDoc.fullPathSheet(), testDoc.rootObject());
	
	UITree::makeModel(
	 editor_Model->invisibleRootItem()
   , testDoc.rootObject()
   , configDoc
   , {}
   , Hash_Of_ChildPaths
   );

	editor_UI->operatorArchiveIndex->setModel(editor_Model);
}



// 显式地设置一下视图属性，注意：并不需要在意顺序
void XG_OperatorEditor::init_EditorProperty()
{
	editor_UI->operatorArchiveIndex->expandAll();
	editor_UI->operatorArchiveIndex->setEditTriggers(QAbstractItemView::NoEditTriggers);
	editor_UI->operatorArchiveIndex->setAnimated(true);
	editor_UI->operatorArchiveIndex->setExpandsOnDoubleClick(true);
	editor_UI->operatorArchiveIndex->setSelectionMode(QAbstractItemView::ExtendedSelection);
 
 // 看着晃眼睛，还是关掉吧
	editor_UI->operatorArchiveIndex->setAlternatingRowColors(false);
	editor_UI->operatorArchiveIndex->setDragEnabled(true);     // 注意：该属性只能启用条目拖动，具体行为应该编程实现，Qt 也是这么要求的，需要自己重写事件
	// editor_UI->operatorArchiveIndex->setDragDropMode(QAbstractItemView::InternalMove); // 设置后会出现严重的行为错误
	editor_UI->operatorArchiveIndex->setAutoScroll(true);
	editor_UI->operatorArchiveIndex->setAutoExpandDelay(1000);
	editor_UI->operatorArchiveIndex->setHeaderHidden(true);
}

// 开一个代理函数，因为直接把 EditAreaUI 的 render 函数带过来根本没法用，这个代理函数用于适配 connect
void XG_OperatorEditor::renderProxy(const QModelIndex& item)
{
	// 大肥鱼指出在重建模型的时候会发出一个非法的条目，用这个来接受暗号防止把程序弄崩溃
	if (!item.isValid()){
		return ;
	}
	EditAreaUI::render(
	 item.data(UITree::PathRole).value<JsonIO::JsonPath>()
	, testDoc
	, configDoc
	, editor_UI->mainEditorView->widget()                      // scroolArea 本身不是控件，里面有一个控件结构
	, editorProxy
   );
}

void XG_OperatorEditor::checkDocLoad(const JsonIO::Docs& doc) const
	{
	 if (doc.statu()){
		 editor_UI->statusBar->showMessage("文档打开成功", 3000);
	}else{
		editor_UI->statusBar->showMessage("文档打开失败", 3000);        // 目前只能看有没有错，但是判断不了为什么错，因为路径不存在而打开失败其实是很常见的事情
	}
	}


#include "moc_xg-operatoreditor.cpp"
