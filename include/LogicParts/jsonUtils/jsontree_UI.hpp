#pragma once

# include <QStandardItem>
# include <QStandardItemModel>
# include <QHash>
# include <QJsonValue>

# include "jsonio.hpp"
# include "templateConstPath_ARKNIGHTS.hpp"

/*--------------------------------------------------------------------*\
 * 文档声明：
 * 本源码及配套 .cpp 源码依据名称规范是专门用于建立树视图（主页面左方树状导航栏）的，
 * 关于右侧编辑区，则由 editArea 管理
 * 
 * 所有与 editor_ui 有交互的函数均被放在 xg-operatoreditor.hpp/cpp 姊妹文件中
 *--------------------------------------------------------------------*/

// 依旧先用 Ui 命名空间包裹
namespace UITree{                                               // Ui BEGIN
	// 先用 空壳 把所有需要干的事情写出来
	enum ItemRoles{
		PathRole = Qt::UserRole + 1, 
		TypeRole,                                                 // 这个是条目对应的Json数据类型，现在做核心工作可以先不用，之后要是做一些增强功能（比如高亮）可能会用到
	};
	
	void makeModel(
		QStandardItem* parentItem
		, QJsonValue rootValue
		, const JsonIO::JsonPath& parentPath                      // 初始父路径就是空的根
		, const QHash<JsonIO::JsonPath, JsonIO::JsonPathSheet>& relativeHashTable
	  );
	QHash< JsonIO::JsonPath, JsonIO::JsonPathSheet > makeChildPathTable ( const JsonIO::JsonPathSheet& pathSheet, const QJsonValue& rootValue );

	QString translate(
	 const QString& src_text
   , const QHash<QString, templates_AK::schema::itemProperty>& dictionary 
   );

   QHash<QString, templates_AK::schema::itemProperty> dictOf(const JsonIO::JsonPath& container);
	
	// 下面这些目前设计是不对外公开的辅助函数
	void get_iP_Hash_From();
}                                                           // Ui END
