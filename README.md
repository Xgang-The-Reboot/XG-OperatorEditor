# 项目概况
本项目是主要是做一个 以 Qt 为框架的 Json 编辑器（明日方舟干员档案特化……不一定哦，但是我喜欢玩粥，所以就从方舟开始）
相关设计材料 被放在了 `DesignMaterials` 文件夹，包括设计构想和一些资产（比如示例文件、图标SVG甚至自己的小彩蛋）
本工程的文档，比如 `TODOs` 被放在 `doc` 文件夹

# 参考工程
如果你需要了解我的 C++ 功底，请查阅[这个项目](../../FnafInTerminal)，文档也在 `doc` 文件夹下
如果你需要了解我的 Qt 功底，那么，这个项目就承担了学习 Qt 的重任

# 本工程结构
如下
```text
格式：
.根文件夹(Root)
|文件夹/(注释)
|   |- 文件 (注释)
|[[被标记为项目文件的文件夹]]/(注释)
-----------------------
.XG-OperatorEditor(Root)
|include/(存放所有头文件)
|   |LogicParts/(逻辑模块)
|   |   |jsonUtils/(Json处理)
|   |   |   |- json*.hpp (所有半通用json处理逻辑)
|   |   |   |- templateConstPath_*.hpp (模板文件的对应路径和目录译名速查表，* 代表模板游戏名称，当前只有 ARKNIGHTS/明日方舟 )
|   |   |- editArea* (对编辑区进行处理，目前尚未开始施工)
|   |   |- templates (各类模板对应的元素和常量值速查表)
|   |- xg-operatoreditor.hpp (项目主类)
|
|[[src]]/(项目源码文件)
|   |LogicParts/* (该目录所有文件均是对头文件的实现)
|   |- mian.cpp (主函数)
|   |- xg-operatoreditor (对相应头文件的实现)
|   |- *.ui (编辑器主 UI)
|
```
