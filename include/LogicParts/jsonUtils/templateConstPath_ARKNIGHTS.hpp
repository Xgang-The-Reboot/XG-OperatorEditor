#ifndef CONSTPATH_ARKNIGHTS_HPP
#define CONSTPATH_ARKNIGHTS_HPP
# include "jsonio.hpp"
# include "LogicParts/templates.hpp"                        // jsonio.hpp 中已经包含了 templates.hpp 但是为防止一些意外错误，这里再加上

# include <QString>

// 简称提示：
// GDTL - GuarDianTaLe - 守望传说(OutChina)/坎公骑冠剑(InChina)
// 注意，坎公骑冠剑相对本枚举中的其他游戏没那么像
// 
// AK - ArKnights - 明日方舟
// AKE - ArKnightsEndfiled - 明日方舟：终末地
// GNSN - GeNShiNimpact - 原神
// HKSR - HonKaiStarRail - 崩坏：星穹铁道
// BA - BlueArchive - 碧蓝档案/蔚蓝档案 (同义)

namespace templates_AK{                                          // BEGIN
namespace path{                                             // BEGIN
// 模板文件路径肯定得继续留着（虽然不能是这个路径），到时候让模板文件作为程序内嵌资源的一部分分发出去
inline const QString EXAMPLE_FILE = "/home/nozmot/projects/QT-projects/XG-OperatorEditor/DesignMaterials/ExampleOperator.json";

/* NOTICE
 * 此处存放的所有路径 对应的元素 都是被我指定好在同一个 scroolArea 显示的，
 * 这也是为什么我在  templates.hpp 中说对于内建模板不需要判断元数据中的权限，
 * 因为权限都被我硬编码写好了，
 * 但是毕竟存下来的存档大家的权限都是 rwx，我没设置二进制存储
 * （我明确表示 FXXK 加密存储，但和 C/C++ 本身一样：我给你了自由，代价是我不能时刻周到地保证你的所作所为都有人兜底）
 * 所以我对于是否启用这里的硬编码的最有效而且是唯一的标准是
 * 看一眼 /declaration/isFor_XG-editor 、 templateType 、 schemaVersion 仅此而已
 * 真有用户作死那我也没招
 */

// 该位置指向存有干员 基本信息 的 对象
inline const JsonIO::JsonPath archiveBasic= {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("basic")), 
};

// 该位置指向存有干员 健康体检状况 的 对象
inline const JsonIO::JsonPath archiveHealth = {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("health")),  
};

// 该位置指向存有干员 主要履历 的 数组 
inline const JsonIO::JsonPath archiveMain= {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("materials")), 
	JsonIO::PathNode::fromKey(QStringLiteral("main")), 
	JsonIO::PathNode::fromKey(QStringLiteral("contents")) 
};

// 该位置指向存有 干员密录 的 数组
inline const JsonIO::JsonPath archiveSecrets = {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("materials")), 
	JsonIO::PathNode::fromKey(QStringLiteral("secrets")), 
	JsonIO::PathNode::fromKey(QStringLiteral("contents")) 
};

// 该位置指向存有 干员语音 的 数组
inline const JsonIO::JsonPath archiveVoice = {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("voices")),  
	JsonIO::PathNode::fromKey(QStringLiteral("contents"))
};

// 调试用的非法路径，用来提升 getAt 代码健壮性的，正常代码别用！！！ 
inline const JsonIO::JsonPath Invalid_Test = {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("materials")), 
	JsonIO::PathNode::fromKey(QStringLiteral("secrets")), 
	JsonIO::PathNode::fromKey(QStringLiteral("contents")), 
	JsonIO::PathNode::fromKey(QStringLiteral("test"))
};

}                                                           // path END

namespace schema{                                           // shema BEGIN

// 让 templates_AK 继续可以使用 itemProperty / editType 这两个名字，
// 同时也允许其它模板直接使用 templateSchema::itemProperty。
using templateSchema::editType;
using templateSchema::itemProperty;

// 这是一个综合表，目前仅用于翻译时的默认字典回退
inline const QList<itemProperty> itemProperty_General{
	{"contents", "内容", 999, editType::Indirect}, 
	{"operator", "干员", 999, editType::Indirect}, 
	{"archive", "档案", 999, editType::Indirect}, 
	{"materials", "履历", 999, editType::Indirect}, 
	{"voices", "语音记录", 999, editType::Indirect}, 
	{"main", "主要", 999, editType::Indirect}, 
	{"secrets", "密录", 999, editType::Indirect}, 
};

inline const QList<itemProperty> itemProperty_Basic{
	{"basic", "基础信息", 999, editType::Indirect}, 
	{"level", "星级", 0, editType::QComboBox}, 
	{"name", "真名", 1, editType::Indirect}, 
	{"code", "代号", 2, editType::Indirect}, 
	{"sex", "性别", 3, editType::QComboBox}, 
	{"fightingExp", "战斗经验", 4, editType::QLineEdit}, 
	{"born", "出生地", 5, editType::QLineEdit}, 
	{"from", "出身地", 6, editType::QLineEdit}, 
	{"belongTo", "阵营", 7, editType::QLineEdit}, 
	{"race", "种族", 8, editType::QLineEdit}, 
	{"height", "身高", 9, editType::QSpinBox}, 
	{"birthday", "生日", 10, editType::Indirect},                // 生日是三个 QSpinBox 所以本质上生日本身是 Indirect
  };
  
inline const QList<itemProperty> itemProperty_Health{
	{"health", "基础健康检查", 999, editType::Indirect}, 
	{"isAffected", "感染者", 0, editType::QCheckBox}, 
	{"mergeRate", "体细胞与源石融合率", 1, editType::QDoubleSpinBox}, 
	{"isCRYstalized", "体表是否有结晶", 2, editType::QCheckBox}, 
	{"CRYstalizition", "血液源石结晶密度", 3, editType::QDoubleSpinBox}, 
	{"physicStrength", "物理强度", 4, editType::QComboBox}, 
	{"flexible", "战场机动", 5, editType::QComboBox}, 
	{"physicTolerance", "生理耐受", 6, editType::QComboBox}, 
	{"tacticalPlanning", "战术规划", 7, editType::QComboBox}, 
	{"tacticalSkill", "战斗技巧", 8, editType::QComboBox}, 
	{"originiumTolerance", "源石技艺适应性", 9 , editType::QComboBox}, 
};

}                                                           // schema END
}                                                           // templates_AK END
#endif
