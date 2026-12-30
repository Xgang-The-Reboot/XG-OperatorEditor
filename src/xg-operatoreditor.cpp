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

// 目前的测试用函数还没有很好的利用状态码机制，一是我自己太草率，把 responseCode 作为可选项
	connect(
		editor_UI->act_saveFile, &QAction::triggered, 
		this, [this](){
	  
	  // 文档不正常就禁止保存，通常情况下，这只有可能是因为……你还没打开文件
			if (!Doc.statu()){
				return ;
			}
			if (const auto& responseCode = Doc.saveTo(currentPath); responseCode != JsonIO::Responses::OK){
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
		this, &XG_OperatorEditor::exportProxy );

	  // 启动关于我 对话框
	connect(editor_UI->act_aboutMe, &QAction::triggered, 
				this, [this](){
					auto* aboutMe_UI = new AboutMe(this);
					aboutMe_UI->setAttribute(Qt::WA_DeleteOnClose);
					return aboutMe_UI->exec();
				}
			);

			// 进行是否应该启用增删按钮
	connect(editor_UI->operatorArchiveIndex->selectionModel(), &QItemSelectionModel::currentChanged, 
				this, &XG_OperatorEditor::setButtonPropertyProxy);
	
	// 新增并增量更新树状视图
	connect(editor_UI->createNewButton, &QPushButton::clicked, 
			editor_UI->dock_TreeView, [this](){
					const auto path = editor_UI->operatorArchiveIndex->currentIndex().data(UITree::PathRole).value<JsonIO::JsonPath>();
					UITree::addNewArrayItem(Doc, configDoc, path);
					// 这里是增量更新函数，但是目前还没写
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
	
	// const auto idx = QPersistentModelIndex(editor_UI->operatorArchiveIndex->currentIndex());
	// 不行，下面的批量删除代码就已经明确了其工作是重
	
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

	init_TreeViewProperty();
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
	editor_UI->operatorArchiveIndex->setContextMenuPolicy(Qt::ContextMenuPolicy::NoContextMenu);		//暂时关闭右键菜单，因为我不清楚有什么进阶作用
	editor_UI->operatorArchiveIndex->setAlternatingRowColors(false);		// 交叉颜色看着晃眼睛，还是关掉吧
	editor_UI->operatorArchiveIndex->setDragEnabled(true);
	editor_UI->operatorArchiveIndex->setAutoScroll(true);
	editor_UI->operatorArchiveIndex->setAutoExpandDelay(1000);
	editor_UI->operatorArchiveIndex->setHeaderHidden(true);
}


void XG_OperatorEditor::exportProxy()
{
	 if (!Doc.statu()){
	  return ;
	}

	 if (const auto responseCode = Doc.exportTo(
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
	
	// 之后不做检查是因为 Qt 已经在门口就帮忙做好检查了，各种常见原因不必操心
	// 把 checkDocLoad 的函数删掉并再次输出进行了简单增强
	if(const auto responseCode = Doc.setRoot(currentPath);responseCode == JsonIO::Responses::OK){
		 editor_UI->statusBar->showMessage(tr("文档加载成功"), 3000);
	}else{
		editor_UI->statusBar->showMessage(tr("文档加载失败，状态码 %1 : %2")
											.arg(int(responseCode)).arg(JsonIO::response_cast(responseCode)), 3000);
	}
	 
	configDoc = JsonIO::findConfig(Doc);
	Doc.refresh();
	EditAreaUI::clear(editor_UI->mainEditorView->widget());
	
	editor_UI->createNewButton->setDisabled(true);
	editor_UI->deleteButton->setDisabled(true);
	editor_UI->act_saveFile->setDisabled(false);
	editor_UI->act_export->setDisabled(false);
	
	this->init_Model();
	this->setWindowTitle(QStringLiteral("%1 :: %2").arg(appName).arg(currentPath));
}

void XG_OperatorEditor::setButtonPropertyProxy(const QModelIndex& index)
{
	 if (!index.isValid()){
	  return ;
	}
	 if (!configDoc.statu()){
	  this->editor_UI->createNewButton->setToolTip(tr("当前尚未打开配置文件"));
	  this->editor_UI->deleteButton->setToolTip(tr("当前尚未打开配置文件"));
	  this->editor_UI->createNewButton->setDisabled(true);
	  this->editor_UI->deleteButton->setDisabled(true);
	  return ;
	}
	 const JsonIO::JsonPath& path = index.data(UITree::PathRole).value<JsonIO::JsonPath>();

	 if (!UITree::containsNewArrayItem(Doc, configDoc, path)){
	  this->editor_UI->createNewButton->setDisabled(true);
	  this->editor_UI->deleteButton->setDisabled(true);
	  this->editor_UI->createNewButton->setToolTip(tr("当前未从配置文件中找到到对应的 newValue "));
	  this->editor_UI->deleteButton->setToolTip(tr("当前未从配置文件中找到到对应的 newValue"));
	  this->editor_UI->deleteButton->setWhatsThis(tr("当前未从配置文件中找到到对应的 newValue，\n为保护文档安全，禁用了删除，\n您可以在配置中的\"newValues\" 进行增删模板新条目"));
	}else{
	 this->editor_UI->createNewButton->setDisabled(false);
	 this->editor_UI->deleteButton->setDisabled(false);
	 this->editor_UI->createNewButton->setToolTip(tr("创建一个新的条目"));
	 this->editor_UI->deleteButton->setToolTip(tr("删除该条目"));
   }

   // 删除要单独判断，只有数组元素才能进删除，不管是否有模板新量？
   // 我认为大肥鱼的这个选择不正确，既然没有模板新量，那么最好一块把删除禁止。
   // 啊你说不是有撤销吗？去你妈的！鬼知道会出什么意外
   // 保护文档安全，所以设计只有有模板新建才能允许删除
}


#include "moc_xg-operatoreditor.cpp"
