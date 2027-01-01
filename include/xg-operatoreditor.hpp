// SPDX-License-Identifier: GPL-3.0-only

#ifndef XG_OPERATOREDITOR_H
#define XG_OPERATOREDITOR_H


#include <functional>

#include <QMainWindow>
#include <QStandardItemModel>
#include <QString>
#include <QModelIndex>
#include <QHash>
#include <QIcon>
#include <QFileDialog>
#include <QCloseEvent>

# include <memory>

# include "XGOE_AboutMe.hpp"

# include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"
# include "LogicParts/jsonUtils/jsonio.hpp"
# include "LogicParts/jsonUtils/jsontree_UI.hpp"
# include "Eggs.hpp"

/* 
 * 文档声明：
 * 本头文件中的类是一个主类，类似于我开发游戏时的 Game.hpp/cpp
 * 所以这个类将 **可能** 会持有较多其他子类
 * 并且根据其继承的类信息，这个类更是一个UI类，用于招待用户，给后端发信号的
 */

// 这个是管理UI的，并且是由QtUI生成器自动管理的
namespace Ui {
class XG_OperatorEditor;
}

class XG_OperatorEditor : public QMainWindow
{
    Q_OBJECT
public:
    explicit XG_OperatorEditor(QWidget *parent = nullptr);
    ~XG_OperatorEditor() override;
    
private:
	
	std::function<JsonIO::Responses(const QJsonValue&, const JsonIO::JsonPath&)> editorProxy
	  = [this](const QJsonValue& what, const JsonIO::JsonPath& toWhere){
		  const JsonIO::Docs::dataSet requestResults = Doc.replace(what, toWhere);
		  return requestResults.responseCode;
	};
	// 重写的函数
	void closeEvent(QCloseEvent * event) override;
	
	// 初始化函数
	void reset_Model();
	void init_Model();
	void init_TreeViewProperty();
	void init_UIProperty();
	
	// 槽代理函数
	void exportProxy();
	void renderProxy(const QModelIndex& item);
	void loadProxy();
	void setButtonPropertyProxy(const QModelIndex& index);
	
	QString currentPath;
    JsonIO::Docs Doc;
	JsonIO::Docs configDoc;
	
	QStandardItemModel* editor_Model = new QStandardItemModel(this);
	
    const std::unique_ptr<Ui::XG_OperatorEditor> editor_UI;
    
	QString appLanguage;                                       // 应用程序语言
    const QString appName = tr("XG 干员档案编辑器");               // 应用程序名称
    
// 程序发布代号（不怕被人笑话说是）：基本上是我开发阶段的生活写照，极度抽象化
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>//
    const QString ReleaseCode = tr("Kasane Teto Vayaging in Star Dust\nVersion 0.1.0");  //
//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<//
    // NOTICE 彩蛋，不参与任何业务逻辑，相关类和业务无关
    // 新干员追加！
    // 已经在析构函数中添加好删除了
    const OPERATOR * char_sd_0000 = new OPERATOR("StarDust", 6);
    //                                            ^^^^^^^^ 非官方个人翻译，？？？？根本没给官方译名
    const OPERATOR * char_kt_0000 = new OPERATOR("Kasane Teto", 6);
    //                                            ~~~~~~~^^^^ 看这个总知道了吧
};

#endif // XG_OPERATOREDITOR_H
