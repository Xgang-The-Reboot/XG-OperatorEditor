// SPDX-License-Identifier: GPL-3.0-only

#pragma once

# include <QStandardItem>
# include <QStandardItemModel>
# include <QHash>
# include <QList>
# include <QJsonValue>

# include "jsonio.hpp"
# include "templateConstPath_ARKNIGHTS.hpp"

/*---------------------------------------------------------------------*\
 * 文档作用：                                                            *
 * 本源码及配套 .cpp 源码依据名称规范是专门用于建立/操作树视图                  *
 * （主页面左方树状导航栏）的                                               *
 * 关于右侧编辑区，则由 editArea 管理                                       *
 *                                                                      *
 * 至于控件创建放在 editArea 模块中                                        *
\*---------------------------------------------------------------------*/

namespace UITree{                                               // Ui BEGIN
	enum ItemRoles{
		PathRole = Qt::UserRole + 1, 
	};
	
	void makeModel(
		QStandardItem* parentItem
		, QJsonValue rootValue                                    // 文档
		, const JsonIO::Docs& config
		, const JsonIO::JsonPath& parentPath                 // 初始父路径就是空的根
		, const QHash<JsonIO::JsonPath, JsonIO::JsonPathSheet>& relativeHashTable
	  );

	QHash< JsonIO::JsonPath, JsonIO::JsonPathSheet > makeChildPathTable ( const JsonIO::JsonPathSheet& pathSheet, const QJsonValue& rootValue );
	
	const QHash< QString, generalSchema::itemProperty > dictFor(const JsonIO::JsonPath& pathOfDoc, const JsonIO::Docs& usingConfig, JsonIO::Responses* responseCode = nullptr);
	
	// 更新视图，进行局部重建
	JsonIO::Responses updateModel(QStandardItemModel* model, const QModelIndex& index, JsonIO::Docs& doc, const JsonIO::Docs& config);
	
	// 拿译文
	QString translate(
		const QString& src_text
	, const QHash<QString, generalSchema::itemProperty>& dictionary 
	);

	// 通过树状视图进行条目增删
	bool containsNewArrayItem(const JsonIO::Docs& doc, const JsonIO::Docs& config , const JsonIO::JsonPath& locationOfDoc);
	QJsonValue getNewArrayValue(const JsonIO::Docs& config, const JsonIO::JsonPath& locationOfDoc);
	
	JsonIO::Responses addNewArrayItem(JsonIO::Docs& Doc, const JsonIO::Docs& config, const JsonIO::JsonPath& location_ToArrayOfDoc);
	JsonIO::Responses removeArrayItem(JsonIO::Docs& Doc, const JsonIO::JsonPath& location_ToArrayItemOfDoc);

	
}                                                           // END
