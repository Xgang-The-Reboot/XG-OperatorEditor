#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <QJsonObject>
#include <QJsonArray>
#include <QList>
#include <QString>
#include "jsonUtils/jsonio.hpp"

// ============================================================================
// 通用模板 UI 描述
// ============================================================================

namespace generalSchema                                    {                                  // BEGIN

// 这里的编辑方式用来指示“这个字段应该用哪种控件”。
// Auto 表示根据 QJsonValue 的类型自动推断。
enum class editType {
    Auto,                                                   // 自动判断，相当于未定义了
    Indirect,                                               // 意思就是这是一个树节点，本身无法被直接编辑，需要进去找别的
    QLineEdit,                                              // 短文本常用
    QTextEdit,                                              // 已废弃：有一点对不上需求了，现在主要是用 QPlainTextEdit 来保证存档安全，这个会默认判断文件类型，但是很容易误判成 HTML ，还tm是 Qt 的非标准 HTML
    QPlainTextEdit,                                         // 现在的新宠儿：档案编辑用这个，存档可以比较安全，可移植性也更强 
    QComboBox,                                              // 用于多个同类型或者固定内容的直接选取，但我目前还没想好怎么组织
    QCheckBox,                                              // 是否启用，如果只是做档案编辑，没啥意思，主要是给导出角色卡兼容准备的
    QSpinBox,                                               // 身高体重年龄用这个。生日也用这个，主要原因已经写在最后一行注释了
    QDoubleSpinBox,                                         // 想更细节的话，用这个
    // 不使用 DateEdit：Qt 的日期控件默认按公历处理，
    // 而方舟纪年并不适合直接套用 QDateEdit。
};

// 单个字段的显示属性。
// 组织方式类似 JsonPath，把一个 条目 需要的信息打包在一起。
struct itemProperty {
    QString key = QStringLiteral("__NONE__");                  // 原始键
    QString title = QStringLiteral("__未定义__");              // 要替换显示的 title
    int order = -1;                                      // 在表上的顺序
    editType useType = editType::Auto;                   // 使用的编辑控件
    JsonIO::JsonPath enumLocation = {};                     // 所使用的枚举表位置，默认为根路径用于合法性检查（根必定是对象，只需要检查一下是不是数组就行了）
};

// 写一个从字符串转成 C++ 枚举量的函数
editType editType_cast(const QString& eT_String);

// 再写一个将配置对象转化成 iP 的函数，但是必须用迭代器，因为需要用到键。而且我要用到这个函数通常是因为我要进行遍历
// 最后转化出来的是一个常量，因为其本质是对文件的映射
const itemProperty iP_cast(
	const QJsonObject::const_iterator& fromConfig, 
	JsonIO::Responses* responseCode = nullptr
  );

// 要求参数就必须是数组，从源头杜绝传错参数问题（依赖编译器检查）
const JsonIO::JsonPath path_cast(const QJsonArray anchor, JsonIO::Responses* responseCode = nullptr);
}                                                           // namespace generalSchema END

namespace templates_AK{                                     // templates_AK BEGIN
// 创建一个通用模板对象，该模板适用于干员 
//	 主要履历/密录/语音/基建技能/技能/逸闻/潜能提升描述/天赋文本 档案
QJsonObject createGeneralObj();

// 创建一个适用于 晋升编辑器 的模板对象
QJsonObject createPromotionObj();
QJsonObject createPromotionNeedObj();

// 创建一个适用于 干员模组编辑器 的模板对象，注意 Module 是不带 s 的 单数形式
QJsonObject createOperatorModuleObj();
}                                                           // templates_AK END

#endif // TEMPLATES_H
