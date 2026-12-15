#pragma once
#include <QWidget>

#include "jsonUtils/jsontree_UI.hpp"
#include "jsonUtils/jsonio.hpp"

namespace EditAreaUI{                                       // EditAreaUI BEGIN
	void render(JsonIO::JsonPath containerPath, const JsonIO::Docs& doc, QWidget* formHost);
	
}                                                           // EditAreaUI END
