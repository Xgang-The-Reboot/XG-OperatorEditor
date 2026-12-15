#pragma once
#include <QWidget>

#include "jsonUtils/jsontree_UI.hpp"
#include "jsonUtils/jsonio.hpp"

namespace EditAreaUI{                                       // EditAreaUI BEGIN

// 该函数用于渲染右侧面板，所以是本文件中的核心函数
	void render(JsonIO::JsonPath containerPath, const JsonIO::Docs& doc, QWidget* formHost);
	
}                                                           // EditAreaUI END
