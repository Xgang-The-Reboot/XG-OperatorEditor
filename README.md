# XG-OperatorEditor
一个用 Qt 和 C++ 原生实现的明日方舟干员档案编辑器

> [!IMPORTANT]
> 本自述文件目前仍处于草稿阶段，在结束撰写之前不会开源，最多仅用于小范围分发

## 项目概况
本项目是主要是做一个 以 Qt 为框架的 Json 编辑器（明日方舟干员档案特化……不一定哦，但是我喜欢玩粥，所以就从方舟开始）
目前正在进行 **扁平化更新 Part.2 -- 协议独立**
> 对应分支为 "FlattingUpgrade-Pt.2"

## 版权声明
本工程中的所有代码按照规划均按照 GPLv3 进行开源分发（目前没有完全决定）。
程序资源文件夹下的 `ExampleOperator.json` 仅用于程序功能示意，
所有的游戏相关资源，包括术语、设定、世界观等资源版权归其对应版权方所有，目前使用如下：
- 《明日方舟》 -- HYPERGRYPH 鹰角网络

## 本工程结构
如下
```text
格式：
.根文件夹(Root)
|文件夹/(注释)
|   |- 文件 (注释)
|[[被标记为项目文件的文件夹]]/(注释)

注：带有 "*" 通配符的指代所有相关文件
-----------------------
.XG-OperatorEditor(Root)
|- .gitignore	(git 忽略目录)
|- CMakeLists.txt
|- LocalNotes.md (我的个人笔记)
|
|doc/	(各种文档)
|   |- TODOs.md 	(待办事项)
|   |- API.md	(本项目中含有的 API )[AI生成]
|   |- ARCHITECTURE.md	(项目结构文档)[AI生成]
|
|include/	(存放所有头文件)
|   |LogicParts/	(逻辑模块)
|   |   |jsonUtils/	(Json处理)
|   |   |   |- json*.hpp	 (所有半通用json处理逻辑)
|   |   |   |- templateConstPath_*.hpp 	(模板文件的对应路径和目录译名速查表，* 代表模板游戏名称，当前只有 ARKNIGHTS/明日方舟 )(即将废弃)
|   |   |- editArea_UI.hpp 	(对编辑区进行处理)
|   |   |- templates.hpp 	(各类模板对应的元素和常量值速查表)
|   |- xg-operatoreditor.hpp 	(项目主类)
|
|[[src]]/	(项目源码文件)
|   |LogicParts_src/* 	(该目录所有文件均是对头文件的实现)
|   |Resources/*	(该项目的所有外部资源，比如示例文件/Logo 等资产)
|   |- buildInResources.qrc		(资源管理文件)
|   |- CMakeLists.txt
|   |- mian.cpp 	(主函数)
|   |- xg-operatoreditor.cpp	 (对相应头文件的实现)
|   |- *.ui	 (编辑器主 UI 请使用 Qt Widget Designer 打开)
|
```

## 提交日志中的符号示意
`++` 增添了新内容

`--` 删除了部分内容

`**` 修改了一些已有内容

`!!` 自查时发现的 Bug/功能缺失/功能缺陷 等问题

`??` 自己的一些思考和疑问

## AI 使用披露
我使用了 AI 来辅助我的开发、文档生成、过程答疑和部分配置文件的迁移。
- 源代码（`.cpp` / `.hpp` / `.ui`）：由本人编写，AI 不直接修改
- 文档：`doc/API.md`、`doc/ARCHITECTURE.md` 由 AI 生成
- 模板配置：`src/Resources/config_AK.json` 由 AI 根据现有硬编码表迁移生成

**使用的模型：** `deepseek V4.1-flash`
