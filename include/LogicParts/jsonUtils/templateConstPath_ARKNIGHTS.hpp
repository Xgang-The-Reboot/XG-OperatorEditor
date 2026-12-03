#ifndef CONSTPATH_ARKNIGHTS_HPP
#define CONSTPATH_ARKNIGHTS_HPP
# include "jsonio.hpp"
# include <QString>

// 简称提示：
// AK - ArKnights - 明日方舟
// AKE - ArKnightsEndfiled - 明日方舟：终末地
// GNSN - GeNShiNimpact - 原神
// HKSR - HonKaiStarRail - 崩坏：星穹铁道
// BA - BlueArchive - 碧蓝档案/蔚蓝档案

namespace path_AK{                                          // BEGIN

// 模板文件路径肯定得继续留着（虽然不能是这个路径），到时候让模板文件作为程序内嵌资源的一部分分发出去
inline const QString ExampleFilePath = "/home/nozmot/projects/QT-projects/XG-OperatorEditor/DesignMaterials/ExampleOperator.json";

/* NOTICE
 * 此处存放的所有路径 对应的元素 都是被我指定好在同一个 scroolArea 显示的，
 * 这也是为什么我在  sheets.hpp 中说对于内建模板不需要判断元数据中的权限，
 * 因为权限都被我硬编码写好了，
 * 但是毕竟存下来的存档大家的权限都是 rwx，我没设置二进制存储
 * （我明确表示 FXXK 加密存储，但和 C/C++ 本身一样：我给你了自由，代价是我不能时刻周到地保证你的所作所为都有人兜底）
 * 所以我对于是否启用这里的硬编码的最有效而且是唯一的标准是
 * 看一眼 /declaration/isFor_XG-editor 、 templateType 、 schemaVersion 仅此而已
 * 真有用户作死那我也没招
 */

// 该位置指向存有干员基本信息的 对象
inline const JsonIO::JsonPath archiveBasic= {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("basic")), 
};

// 该位置指向存有干员健康体检状况的 对象
inline const JsonIO::JsonPath archiveHealth = {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("health")),  
};

// 该位置指向存有干员主要履历的 数组 
inline const JsonIO::JsonPath archiveMain= {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("materials")), 
	JsonIO::PathNode::fromKey(QStringLiteral("main")), 
	JsonIO::PathNode::fromKey(QStringLiteral("contents")) 
};

// 该位置指向存有干员密录的 数组
inline const JsonIO::JsonPath archiveSecrets = {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("materials")), 
	JsonIO::PathNode::fromKey(QStringLiteral("secrets")), 
	JsonIO::PathNode::fromKey(QStringLiteral("contents")) 
};

// 该位置指向存有干员语音的 数组
inline const JsonIO::JsonPath archiveVoice = {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("voices")),  
	JsonIO::PathNode::fromKey(QStringLiteral("contents"))
};

// 调试用的非法路径，用来提升 getAt 代码健壮性的
inline const JsonIO::JsonPath Invalid_Test = {
	JsonIO::PathNode::fromKey(QStringLiteral("operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("archive")), 
	JsonIO::PathNode::fromKey(QStringLiteral("materials")), 
	JsonIO::PathNode::fromKey(QStringLiteral("secrets")), 
	JsonIO::PathNode::fromKey(QStringLiteral("contents")), 
	JsonIO::PathNode::fromKey(QStringLiteral("test"))
};

} //命名空间结束 END
#endif
