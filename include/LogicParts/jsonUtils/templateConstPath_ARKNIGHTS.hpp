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
// NOTICE 已迁移到 QRC 系统！
inline const QString EXAMPLE_FILE = ":/template_AK/Resources/ExampleOperator.json";
inline const QString CONFIG_AK = ":/template_AK/Resources/config_ARKNIGHTS.json";

// 我收回上次提交的话：在做好锚点解析前，该文件还需要简单服役
inline const JsonIO::JsonPath archiveBasic= {
	JsonIO::PathNode::fromKey(QStringLiteral("Operator")), 
	JsonIO::PathNode::fromKey(QStringLiteral("Basic")), 
};
 
}                                                           // path END
}                                                           // templates_AK END
#endif
