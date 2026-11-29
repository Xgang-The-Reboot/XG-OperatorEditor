#ifndef XG_OPERATOREDITOR_H
#define XG_OPERATOREDITOR_H

#include <QMainWindow>

#include <memory>

/* 文档声明：
 * 本头文件中的类是一个主类，类似于我开发游戏时的 Game.hpp/cpp
 * 所以这个类将 **可能** 会持有较多其他子类
 *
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
    void testJsonLoad();
    void testJsonSave();

private:
    const std::unique_ptr<Ui::XG_OperatorEditor> editor_UI;
    //让这个逻辑类持有一个能与UI通信的对象（指向 Ui::XG_OperatorEditor 的智能指针对象）
};

#endif // XG_OPERATOREDITOR_H
