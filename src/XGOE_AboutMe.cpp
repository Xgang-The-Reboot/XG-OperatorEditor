#include "XGOE_AboutMe.hpp"
#include "ui_XGOE_AboutMe.h"


AboutMe::AboutMe(QWidget* parent)
  : QDialog(parent)
  , aboutMe_UI(new Ui::aboutMe_ui)
{
	aboutMe_UI->setupUi(this);
}

AboutMe::~AboutMe() = default;

void AboutMe::injectText(const QString& text)
{
  aboutMe_UI->diaplayer->append(text);
}


#include "moc_XGOE_AboutMe.cpp"
