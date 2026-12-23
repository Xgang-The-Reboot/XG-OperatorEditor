#ifndef XG_OPERATOREDITOR_H
#define XG_OPERATOREDITOR_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <QString>
#include <QModelIndex>
#include <QHash>
#include <memory>
#include <QIcon>

# include "LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp"
# include "LogicParts/jsonUtils/jsonio.hpp"
# include "LogicParts/jsonUtils/jsontree_UI.hpp"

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
	void reset_Model();
	void init_Model();
	void init_EditorProperty();
	void rederProxy(const QModelIndex& item);
	void checkDocLoad(const JsonIO::Docs& doc) const;
	
	// 目前先用方舟模板测试
    // 先加载源文件，再加载配置
    JsonIO::Docs testDoc = JsonIO::Docs(templates_AK::path::EXAMPLE_FILE);
	JsonIO::Docs configDoc = JsonIO::findConfig(testDoc);
	
	QStandardItemModel* editor_Model = new QStandardItemModel(this);
    const std::unique_ptr<Ui::XG_OperatorEditor> editor_UI;
    const QString appName = "XG 干员档案编辑器";
};

#endif // XG_OPERATOREDITOR_H
