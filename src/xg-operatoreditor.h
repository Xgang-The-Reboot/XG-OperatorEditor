#ifndef XG_OPERATOREDITOR_H
#define XG_OPERATOREDITOR_H

#include <QMainWindow>

#include <memory>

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
    const std::unique_ptr<Ui::XG_OperatorEditor> m_ui;
};

#endif // XG_OPERATOREDITOR_H
