#pragma once

#include <QDialog>

#include <memory>

/*
 * 文档声明：
 * 本头文件是主类的简单附属文件，用于显示关于页面
 * 
 */


namespace Ui {
class aboutMe_ui;
}

class AboutMe : public QDialog{
	
	Q_OBJECT
	
public:
	explicit AboutMe(QWidget* parent = nullptr);
	~AboutMe() override;
	
	void injectText(const QString& text);
	
private:
	const std::unique_ptr<Ui::aboutMe_ui> aboutMe_UI;
};
