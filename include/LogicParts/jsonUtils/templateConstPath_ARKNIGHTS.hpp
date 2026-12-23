#ifndef CONSTPATH_ARKNIGHTS_HPP
#define CONSTPATH_ARKNIGHTS_HPP
# include "jsonio.hpp"
# include "LogicParts/templates.hpp"                        // jsonio.hpp 中已经包含了 templates.hpp 但是为防止一些意外错误，这里再加上

# include <QString>

// 简称提示：
// GDTL - GuarDianTaLe - 守望传说(OutChina)/坎公骑冠剑(InChina)
// BA - BlueArchive - 碧蓝档案/蔚蓝档案 (同义)
// 注意，坎公骑冠剑/碧蓝档案 这类韩国二游我不知道为什么自成一派，反正这俩和下面四个不一样
// 
// >> -- ArknightsLike 类方舟配置枚举
// AK - ArKnights - 明日方舟
// 
// >> -- MihoyoLike 类米哈游配置枚举
// AKE - ArKnightsEndfiled - 明日方舟：终末地
// GNSN - GeNShiNimpact - 原神
// HKSR - HonKaiStarRail - 崩坏：星穹铁道

namespace templates_AK{                                          // BEGIN
namespace path{                                             // BEGIN
// NOTICE 已迁移到 QRC 系统！
inline const QString EXAMPLE_FILE = ":/template_AK/Resources/ExampleOperator.json";
inline const QString CONFIG_AK = ":/template_AK/Resources/config/config_ARKNIGHTS.json";
 
 // 锚点解析已完成，最后一个硬编码路径已经退役
}                                                           // path END
}                                                           // templates_AK END
#endif
