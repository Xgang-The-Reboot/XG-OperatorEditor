#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <QJsonObject>
#include <QList>
#include <QString>

/* NOTE
 * 这个文件统一存放“模板相关”的内容。
 *
 * 分成两层：
 *   1. templateSchema：所有模板共用的 UI 描述类型
 *   2. templates_AK：明日方舟模板专用的表、路径生成和数据构造函数
 *
 * 以后新增原神、星穹铁道等模板时，建议新增：
 *   namespace templates_GNSN { ... }
 *   namespace templates_HKSR { ... }
 * 而不是把新模板继续塞进 templates_AK。
 */

// ============================================================================
// 通用模板 UI 描述
// ============================================================================

namespace templateSchema {                                  // BEGIN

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
};

}                                                           // namespace templateSchema END

// ============================================================================
// 明日方舟模板
// ============================================================================

namespace templates_AK {
// 干员星级表------------------------------------BEGIN
namespace star {

enum Code {
    UNDEFINED = 0,
    machine = 1,
    reday = 2,
    formal = 3,
    elite = 4,
    experienced = 5,
    eliteExp = 6,
};

inline const QList<QString> CodeList {
    QStringLiteral("未定义"),
    QStringLiteral("支援机械"),
    QStringLiteral("预备干员"),
    QStringLiteral("正式干员"),
    QStringLiteral("精英干员"),
    QStringLiteral("资深干员"),
    QStringLiteral("高级资深干员")
};

}                                                           // namespace level END

// 体检评级表-------------------------------------BEGIN
namespace PhysicalExam {

// 不要忘记，enum 不需要加 const 限定，因为 enum 本身就是对常量常数的一种有意义表示，在之前只能搞“全局枚举量”
enum ExamGrade {
    lacking = 0,
    bad = 1,
    normal = 2,
    std = 3,
    exellent = 4,
    elite = 5,
};

inline const QList<QString> GradeList {
    QStringLiteral("缺陷"),
    QStringLiteral("较差"),
    QStringLiteral("普通"),
    QStringLiteral("标准"),
    QStringLiteral("优良"),
    QStringLiteral("卓越")
};

}                                                           // namespace PhysicalExam END


// 创建一个通用模板对象，该模板适用于干员 
//	 主要履历/密录/语音/基建技能/技能/逸闻/潜能提升描述/天赋文本 档案
QJsonObject createGeneralObj();

// 创建一个适用于 晋升编辑器 的模板对象
QJsonObject createPromotionObj();
QJsonObject createPromotionNeedObj();

// 创建一个适用于 干员模组编辑器 的模板对象，注意 Module 是不带 s 的 单数形式
QJsonObject createOperatorModuleObj();

} // namespace templates_AK

#endif // TEMPLATES_H
