#include "xg-operatoreditor.hpp"

#include "ui_xg-operatoreditor.h"
#include "ui_XGOE_AboutMe.h"

#include "LogicParts/editArea_UI.hpp"

#include <QStandardItemModel>
#include <QMessageBox>

// 构造函数
XG_OperatorEditor::XG_OperatorEditor(QWidget *parent)
    : QMainWindow(parent)
    , editor_UI(new Ui::XG_OperatorEditor)
{
    editor_UI->setupUi(this);
    this->setWindowTitle(appName);
    init_Model();
    
	connect(
	 editor_UI->operatorArchiveIndex->selectionModel()
   , &QItemSelectionModel::currentChanged
   , this
   , &XG_OperatorEditor::renderProxy
  );

// 目前的测试用函数还没有很好的利用状态码机制，一是我自己太草率，把 responseCode 作为可选项，
// 二也是我还没做好状态码展示机制，准备写一个 responseCode_cast() 函数
	connect(
		editor_UI->act_saveFile, &QAction::triggered, 
		this, [this](){
			if(const auto& responseCode = Doc.saveTo(currentPath); responseCode != JsonIO::Responses::OK){
				this->editor_UI->statusBar->showMessage(tr("文件保存失败，状态码 %1 : %2")
															.arg(int(responseCode)).arg(JsonIO::response_cast(responseCode))
															,5000);
			}else{
				this->editor_UI->statusBar->showMessage(tr("文档保存成功"), 5000);
			}
		}
	  );

	connect(
		editor_UI->act_openFile, &QAction::triggered, 
		this, &XG_OperatorEditor::loadProxy);
	
	// 不中嘞，导出的逻辑还是和保存不太一样的，导出要先确定现在已经打开了文件、构造新类、进行工厂转换、最后保存，
	// 如果只是“另存到”，那就和保存逻辑一样
	// QFileDialog 中有很多可选参数，值得学习一番
	connect(
		editor_UI->act_export, &QAction::triggered, 
		this, [this](){
			
			if (!Doc.statu()){
				this->editor_UI->statusBar->showMessage( tr("当前文件状态异常，不进行导出，您是不是还没有打开文件？"), 3000);
				return ;
			}
			
			if (const auto responseCode = Doc.saveTo(
				QFileDialog::getSaveFileName(
				this,
				tr("导出文件"),
				QString(),
				tr("XG 编辑器 Json (*.json);;SillyTavern 角色卡(ComingS∞n) (*.json)")));
				
				responseCode != JsonIO::Responses::OK)
			{
				this->editor_UI->statusBar->showMessage(tr("文件导出失败, 状态码 %1 : %2")
															.arg(int(responseCode)).arg(JsonIO::response_cast(responseCode))
															, 5000);
			}else{
				this->editor_UI->statusBar->showMessage(tr("导出成功"), 3000);
			}
		}
	  );

	  connect(editor_UI->act_aboutMe, &QAction::triggered, 
				this, [this](){
					auto* aboutMe_UI = new AboutMe(this);
					aboutMe_UI->setAttribute(Qt::WA_DeleteOnClose);
					return aboutMe_UI->exec();
				}
			);
}

XG_OperatorEditor::~XG_OperatorEditor(){
	delete char_sd_0000;
	delete char_kt_0000;
	// 彩蛋归彩蛋，内存安全还是要保护一下的
};


void XG_OperatorEditor::closeEvent(QCloseEvent* event)
{
	if (!Doc.modificationState()){
		event->accept();
		return ;
	}
	
	QMessageBox* questionBox = new QMessageBox(this);
	questionBox->setText(tr("文件 %1 已经被修改")
							.arg(currentPath.split(QLatin1Char('/')).last())
   );
	questionBox->setInformativeText(tr("是否在退出前进行保存"));
	questionBox->setStandardButtons(QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
	questionBox->setDefaultButton(QMessageBox::Save);
	int result = questionBox->exec();
	
	switch (result){
		case QMessageBox::Save :{
			if(const auto responseCode = Doc.saveTo(currentPath);!(responseCode == JsonIO::Responses::OK))
			{
				auto waringBox = QMessageBox::warning(this, 
						tr("保存失败"), 
						tr("状态码 %1 : %2 ")
							.arg(int(responseCode)).arg(JsonIO::response_cast(responseCode)), 
						QMessageBox::Ok | QMessageBox::Discard, 
						QMessageBox::Ok
						);
				if (waringBox == QMessageBox::Ok){
					event->ignore();
				}
				if (waringBox == QMessageBox::Discard){
					event->accept();
				}
				break;
			}
			event->accept();
			break;
		}
		case QMessageBox::Discard :{
			event->accept();
			break;
		}
		case QMessageBox::Cancel :{
			event->ignore();
			break;
		}
	}
	
}


void XG_OperatorEditor::reset_Model()
{
	if(editor_Model->rowCount() > 0){
		editor_Model->removeRows(0, editor_Model->rowCount());    // 怪哦，模型倒是提供了批量删除
	}
	
	Doc.refresh();
	const auto Hash_Of_ChildPaths = UITree::makeChildPathTable(Doc.fullPathSheet(), Doc.rootObject());

	UITree::makeModel(
	 editor_Model->invisibleRootItem()
   , Doc.rootObject()
   , configDoc
   , {}
   , Hash_Of_ChildPaths
   );
}

void XG_OperatorEditor::init_Model()
{
	Doc.refresh();
	const auto Hash_Of_ChildPaths = UITree::makeChildPathTable(Doc.fullPathSheet(), Doc.rootObject());
	
	UITree::makeModel(
	 editor_Model->invisibleRootItem()
   , Doc.rootObject()
   , configDoc
   , {}
   , Hash_Of_ChildPaths
   );

	editor_UI->operatorArchiveIndex->setModel(editor_Model);
	init_TreeViewProperty();
}



// 显式地设置一下视图属性，注意：并不需要在意顺序
void XG_OperatorEditor::init_TreeViewProperty()
{
	editor_UI->operatorArchiveIndex->expandAll();
	editor_UI->operatorArchiveIndex->setEditTriggers(QAbstractItemView::NoEditTriggers);
	editor_UI->operatorArchiveIndex->setAnimated(true);
	editor_UI->operatorArchiveIndex->setExpandsOnDoubleClick(true);
	editor_UI->operatorArchiveIndex->setSelectionMode(QAbstractItemView::ExtendedSelection);
 
 // 看着晃眼睛，还是关掉吧
	editor_UI->operatorArchiveIndex->setAlternatingRowColors(false);
	editor_UI->operatorArchiveIndex->setDragEnabled(true);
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
	, Doc
	, configDoc
	, editor_UI->mainEditorView->widget()                      // scroolArea 本身不是控件，里面有一个控件结构
	, editorProxy
   );
}

void XG_OperatorEditor::loadProxy()
{
	currentPath = QFileDialog::getOpenFileName(this, tr("打开一个 Json 文档或配置"),
												QString(), tr("Json 格式的文档或配置文件 (*.json)"));
	 
	 // 大肥鱼提醒如果用户取消 QFileDialog 窗口，会返回一个空路径给我们做检查的，刚才没出错是因为不合法的路径会被我的 Json 库挡住不修改原来的对象。
	if (currentPath.isEmpty()){
		return ;
	}
	 Doc.setRoot(currentPath);
	 checkDocLoad(Doc);
	 configDoc = JsonIO::findConfig(Doc);
	 Doc.refresh();
	 EditAreaUI::clear(editor_UI->mainEditorView->widget());
	 this->init_Model();
	 this->setWindowTitle(QStringLiteral("%1 :: %2").arg(appName).arg(currentPath));
}

// 我怀疑这玩意的意义在哪，因为文档在加载的过程本身就已经完成自检
void XG_OperatorEditor::checkDocLoad(const JsonIO::Docs& doc) const
	{
	 if (doc.statu()){
		 editor_UI->statusBar->showMessage(tr("文档打开成功"), 3000);
	}else{
		editor_UI->statusBar->showMessage(tr("文档打开失败"), 3000);        // 目前只能看有没有错，但是判断不了为什么错，因为路径不存在而打开失败其实是很常见的事情
	}
	}


#include "moc_xg-operatoreditor.cpp"
