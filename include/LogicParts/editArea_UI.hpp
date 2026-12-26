#pragma once
#include <QWidget>
#include <functional>

#include "jsonUtils/jsontree_UI.hpp"
#include "jsonUtils/jsonio.hpp"


/* --------------------------------------------------------- *\
|* 文档声明：                                                   |
|* 本姊妹文件中的函数用于渲染右侧面板，所以主要内容是一个渲染函数        |
\*---------------------------------------------------------- */

namespace EditAreaUI{                                       // EditAreaUI BEGIN

// 该函数用于渲染右侧面板，所以是本文件中的核心函数
	void render(
	const JsonIO::JsonPath& containerPath,
	const JsonIO::Docs& doc,
	const JsonIO::Docs& config,
	QWidget* formHost, 
	const std::function<JsonIO::Responses(const QJsonValue&,const JsonIO::JsonPath&)>& editorFunc
   );

	void clear(QWidget* formHost);
	
}                                                           // EditAreaUI END

