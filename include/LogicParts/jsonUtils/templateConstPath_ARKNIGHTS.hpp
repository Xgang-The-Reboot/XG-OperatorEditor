#ifndef CONSTPATH_ARKNIGHTS_HPP
#define CONSTPATH_ARKNIGHTS_HPP
# include "jsonio.hpp"
# include "LogicParts/templates.hpp"                        // jsonio.hpp 中已经包含了 templates.hpp 但是为防止一些意外错误，这里再加上

# include <climits>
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
// NOTICE 已迁移到 QRC 系统！
inline const QString EXAMPLE_FILE = ":/template_AK/Resources/ExampleOperator.json";
inline const QString CONFIG_AK = ":/template_AK/Resources/config_ARKNIGHTS.json";

/* NOTICE
 * 第一版文件中每个对象都会有 .meta 信息，导致了文件的臃肿，第二版文件是一次“扁平化更新”（请参照 Minecraft 1.13 更新）
 * 存下来的存档大家的权限都是 rwx，我没设置二进制存储
 * （我明确表示 FXXK 加密存储，但和 C/C++ 本身一样：我给你了自由，代价是我不能时刻周到地保证你的所作所为都有人兜底）
 * 所以我对于是否启用这里的硬编码的最有效而且是唯一的标准是
 * 看一眼 isFor_XG-editor 、 templateType 、 schemaVersion ，仅此而已
 * 同时设置了默认回退防止文件根本开不动(那不就是普通 JSON 文档编辑器吗)
 * 
 * 真有用户作死那我也没招
 */

// 该位置……就是 Operator 根目录
inline const JsonIO::JsonPath archiveOperator= {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")),  
};

// 该位置指向存有干员 基本信息 的 对象，可以使用该路径访问这几个键 BEGIN
// Scalars
// Name
// Code
// Date_Of_Birth
inline const JsonIO::JsonPath archiveBasic= {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Basic")), 
};

inline const JsonIO::JsonPath archiveName= {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Basic")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Name")), 
};

inline const JsonIO::JsonPath archiveCode= {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Basic")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Code")), 
};

inline const JsonIO::JsonPath archiveDate_Of_Birth= {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Basic")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Date_of_Birth")), 
};
// -------------------------------------------------------- END

// 该位置指向存有干员 基本信息->所有标量的 对象
inline const JsonIO::JsonPath archiveBasic_Scalars = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Basic")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Scalars")), 
};

// 该位置指向存有干员 所有档案 的 对象
inline const JsonIO::JsonPath archiveFile = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("File")), 
};

// 该位置指向存有干员 健康体检状况 的 对象
inline const JsonIO::JsonPath archiveClinical = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("File")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Clinical_Analysis_AND_Physical_Exam")),  
};

// 该位置指向存有干员 *所有*履历 的 对象
inline const JsonIO::JsonPath archiveStory= {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("File")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Story")), 
};

// 该位置指向存有干员 主要履历 的 数组 
inline const JsonIO::JsonPath archiveMain= {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("File")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Story")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Main")), 
};

// 该位置指向存有 干员密录 的 数组
inline const JsonIO::JsonPath archiveRecord = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("File")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Story")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Operator_Record")), 
};

// 该位置指向存有 干员语音 的 数组
inline const JsonIO::JsonPath archiveDialogue = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("File")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Dialogue")),  
};

// 该位置指向存有 干员技能文案 的 数组
inline const JsonIO::JsonPath archiveSkills = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Skill")), 
};

// 该位置指向存有 干员天赋文案 的 数组
inline const JsonIO::JsonPath archiveTalent = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Talent")), 
};

// 该位置指向存有干员 晋升文案 的 数组
inline const JsonIO::JsonPath archivePromotion = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Promotion")), 
};

// 该位置指向存有 干员潜能提升文案 的 数组
inline const JsonIO::JsonPath archivePotential = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Potential")), 
};

// 该位置指向存有 干员模组文案 的 数组
inline const JsonIO::JsonPath archiveOperatorModules = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Operator_Modules")), 
  };

// 该位置指向存有 干员基建技能文案 的 数组
inline const JsonIO::JsonPath archiveBaseSkills = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Base_Skills")), 
  };


// 该位置指向存有 干员逸闻 的 数组。
// 您可以在里面撰写任何您想写的东西，创作幕后、一些想法……甚至是备忘录！
// 因为并不是主要内容，所以放在最后
inline const JsonIO::JsonPath archiveTrivia = {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("File")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Trivia")), 
};

// 删除了非法路径，不占用宝贵的自动补全空间了

}                                                           // path END

namespace schema{                                           // shema BEGIN
/* NOTE 文档提示：
 * 该部分文档存储一些常量条目属性表，用于自动创建控件
 * 和上面的 archivePath 以及之后的 create* 系列函数配合使用
 * 回退了每个文件夹自带其父容器属性的设计，这种设计也有其意义，至少知道了父子关系，同时翻译系统应该也能正常进行
 */


// 让 templates_AK 继续可以使用 itemProperty / editType 这两个名字，
// 同时也允许其它模板直接使用 templateSchema::itemProperty。
using generalSchema::editType;
using generalSchema::itemProperty;

// 厚礼蟹，上一次提交刚把通用表删了现在又加回来了
// 但是这个通用表不是为了翻译的，是为了排 title 和 text 这种内容的
// 你会发现有一些顺序重合了，但是这些本来就是同一个条目的不同表达
inline const QList<itemProperty> itemProperty_General{
	{"title", "标题", 0, editType::QLineEdit}, 
	{"name", "物品名称", 0, editType::QLineEdit}, 
	{"text", "正文", 1, editType::QPlainTextEdit}, 
	{"need", "需求量", 1, editType::QSpinBox}, 
	{"story", "故事文本", 2, editType::QPlainTextEdit}, 
};

// 语言家字典，语言无国界！
// 仅提供译文，顺序由系统自动按首字母排列
inline const QList<itemProperty> itemProperty_Linguist{
{"Name", "真名", 1, editType::Indirect}, 
{"Code", "代号", 2, editType::Indirect}, 
	{"Chinese_Simplified", "中文", INT_MAX, editType::QLineEdit}, 
	{"English", "英文", INT_MAX, editType::QLineEdit}, 
	{"Traditional_Chinese", "繁体中文", INT_MAX, editType::QLineEdit}, 
	{"Japanese", "日文", INT_MAX, editType::QLineEdit}, 
	{"Korean", "韩文", INT_MAX, editType::QLineEdit}, 
	{"Russian", "俄文", INT_MAX, editType::QLineEdit}, 
};


// 该字典适用于 路径 /Operator/*
inline const QList<itemProperty> itemProperty_Operator{
{"Operator", "干员总览", INT_MAX, editType::Indirect}, 
	{"Basic", "基本信息", 0, editType::Indirect}, 
	{"Talent", "天赋", 1, editType::Indirect}, 
	{"Skill", "技能", 2, editType::Indirect}, 
	{"Base_Skills","基建技能", 3, editType::Indirect}, 
	{"Promotion","晋升", 4, editType::Indirect}, 
	{"Operator_Modules", "模组", 5, editType::Indirect}, 
	{"Potential", "潜能", 6, editType::Indirect}, 
	{"File", "档案", 7, editType::Indirect}, 
};

inline const QList<itemProperty> itemProperty_Basic{
{"Basic", "基础信息", INT_MAX, editType::Indirect}, 
	{"Scalars", "基础标量", 0, editType::Indirect}, 
	{"Name", "真名", 1, editType::Indirect}, 
	{"Code", "代号", 2, editType::Indirect}, 
	{"Date_of_Birth", "出生日期", 3, editType::Indirect}, 
};

inline const QList<itemProperty> itemProperty_BasicScalars{
{"Scalars", "基础标量", INT_MAX, editType::Indirect}, 
	{"Star", "星级", 0, editType::QSpinBox}, 
	{"Class", "职业", 1, editType::QLineEdit}, 
	{"Branch", "分支", 2, editType::QLineEdit}, 
	{"Internal_Name", "内部代号", 3, editType::QLineEdit}, 
	{"Gender", "性别", 4, editType::QLineEdit}, 
	{"Combat_Experience", "战斗经验", 5, editType::QLineEdit}, 
	{"Place_of_Birth", "出生地", 6, editType::QLineEdit}, 
	{"From", "出身地", 7, editType::QLineEdit}, 
	{"Belong_To", "阵营", 8, editType::QLineEdit}, 
	{"Race", "种族", 9, editType::QLineEdit}, 
	{"Height", "身高", 10, editType::QSpinBox}, 
  };

inline const QList<itemProperty> itemProperty_BasicDate_of_Birth{
{"Date_of_Birth", "出生日期", INT_MAX, editType::Indirect}, 
	{"Year", "年", 0, editType::QSpinBox}, 
	{"Month", "月", 1, editType::QSpinBox}, 
	{"Day", "日", 2, editType::QSpinBox}, 
};

  
  
// 该路径表适用于 路径 /Operator/Promotion/* 全部容器
inline const QList<itemProperty> itemProperty_Promotion = {
{"Promotion","晋升", INT_MAX, editType::Indirect}, 
	{"title", "条目标题", 0, editType::QLineEdit}, 
	{"text", "升级说明", 1, editType::QPlainTextEdit}, 
	{"materials", "需求材料", 2, editType::Indirect}, 
};
  
// 该路径表适用于 路径 /Operator/File/* 全部容器
inline const QList<itemProperty> itemProperty_File{
{"File", "档案", INT_MAX, editType::Indirect}, 
	{"Clinical_Analysis_AND_Physical_Exam", "基础健康检查", 0, editType::Indirect}, 
	{"Story", "履历", 1, editType::Indirect}, 
	{"Dialogue", "语音记录",2, editType::Indirect}, 
	{"Trivia", "逸闻", 3, editType::Indirect}, 
};
  
// 该路径表适用于 路径 /Operator/File/Clinical_Analysis_AND_Physical_Exam/* 全部
inline const QList<itemProperty> itemProperty_Clinical{
{"Clinical_Analysis_AND_Physical_Exam", "基础健康检查", INT_MAX, editType::Indirect}, 
	{"Infection_Status", "感染者", 0, editType::QCheckBox}, 
	{"Cell_Originium_Assimilation", "体细胞与源石融合率", 1, editType::QDoubleSpinBox}, 
	{"Is_CRYstalized", "体表是否有结晶", 2, editType::QCheckBox}, 
	{"Blood_Originium_Crystal_Density", "血液源石结晶密度", 3, editType::QDoubleSpinBox}, 
	{"Physic_Strength", "物理强度", 4, editType::QComboBox}, 
	{"Mobility", "战场机动", 5, editType::QComboBox}, 
	{"Physical_Resilience", "生理耐受", 6, editType::QComboBox}, 
	{"Tactical_Acumen", "战术规划", 7, editType::QComboBox}, 
	{"Combat_Skill", "战斗技巧", 8, editType::QComboBox}, 
	{"Originium_Arts_Assimilation", "源石技艺适应性", 9 , editType::QComboBox}, 
};

// 该路径表适用于 路径 /Operator/File/Story/* 全部容器，也就是说这是排列容器位置的
inline const QList<itemProperty> itemProperty_Story{
{"Story", "履历", INT_MAX, editType::Indirect}, 
	{"Main", "主要履历档案", 0, editType::Indirect}, 
	{"Operator_Record", "干员密录", 1, editType::Indirect}, 
};

}                                                           // schema END
}                                                           // templates_AK END
#endif
