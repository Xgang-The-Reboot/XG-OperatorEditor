本文件内容：

<!--toc:start-->
- [XG-OperatorEditor](#xg-operatoreditor)
  - [项目概况](#项目概况)
  - [项目特色](#项目特色)
  - [版权声明](#版权声明)
  - [本工程结构](#本工程结构)
  - [提交日志中的符号示意](#提交日志中的符号示意)
  - [AI 使用披露](#ai-使用披露)
<!--toc:end-->

# XG-OperatorEditor

一个用 Qt 和 C++ 原生实现的明日方舟干员档案编辑器

## 项目概况

本项目是主要是做一个 以 Qt 为框架的 Json 编辑器（明日方舟干员档案特化……不一定哦，但是我喜欢玩粥，所以就从方舟开始）

整体是边学习边编写，所以石山代码可能会比较多，当然，学的也会很多，请见 [本笔记](LocalNotes.md#本文件的目的)

目前已经完成了文件的打开和数组元素条目的增删


## 项目特色

主要是以下两点

- [x] 数据驱动的编辑器，告别硬编码，编写 `config_*` 配置文件和 对应的模板文件 即可进行创作，详情请看 [配置文件编写指南](doc/TemplateCreatingGuide.md)
- [ ] 兼容导出 `SillyTavern` 世界书（尚未到达此开发阶段）

## 版权声明

本工程中所有的

- 源代码：按照 `GPL-3.0-only` 分发
- 示例文件：按照 `CC-BY-NC-SA-4.0` 进行分发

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
|   |- TemplateCreatingGuide.md (模板-配置 文件对编写指南)
|Notes/  (笔记，准备用于整理 LocalNotes.md )
|   |Qt/  
|   |STL/
|   |- README.md 	(笔记索引)
|
|include/	(存放所有头文件)
|   |LogicParts/	(逻辑模块)
|   |   |jsonUtils/	(Json处理)
|   |   |   |- json*.hpp	 (所有半通用json处理逻辑)
|   |   |   |- templateConstPath_*.hpp (已弃用，其职责被 config_*.json 取代)
|   |   |- editArea_UI.hpp 	(对编辑区进行处理)
|   |   |- templates.hpp 	(涉及到模板的部分都放在这里)
|   |- xg-operatoreditor.hpp 	(项目主类)
|   |- XGOE_AboutMe.hpp  (项目“关于我”页面)
|
|[[src]]/	(项目源码文件)
|   |LogicParts_src/* 	(该目录所有文件均是对头文件的实现)
|   |Resources/*	(该项目的所有外部资源，比如示例文件/模板配置/Logo 等资产)
|   |- buildInResources.qrc		(资源管理文件)
|   |- CMakeLists.txt
|   |- mian.cpp 	(主函数)
|   |- xg-operatoreditor.cpp	 (对相应头文件的实现)  
|   |- XGOE_AboutMe.cpp 	(对相应头文件的实现)
|   |- *.ui	 (编辑器主 UI 请使用 Qt Widget Designer 打开)
|
```

## 提交日志中的符号示意

`++` 增添了新内容

`--` 删除了部分内容

`**` 修改了一些已有内容

`!!` 自查时发现的 Bug/功能缺失/功能缺陷 等问题

`!?` 有惊无险，在撰写日志时意识到的

`??` 自己的一些思考和疑问

## AI 使用披露
我使用了 AI 来辅助我的开发、文档生成、过程答疑和部分配置文件的迁移。

- 源代码（`.cpp` / `.hpp` / `.ui`）：由本人编写，AI 不直接修改

**使用的模型：** `deepseek V4.1-flash`
