# 架构概览

> 对应提交：`62de08c`（2026-12-13）
> 读者：三个月后的自己
> 目的：回答“我现在在哪”和“这段代码该放哪”

---

## 0. 这份文档解决什么问题

项目一旦超过七八个文件，问题就不再是“会不会写”，而是：

```text
这个函数该放哪个文件？
这个数据该由谁持有？
我改这里会不会影响那边？
```

所以本文只写三件事：**分层、数据流、职责边界**。  
具体的函数签名和错误码看 `doc/API.md`。

---

## 1. 分层与依赖方向

```text
main.cpp
  └─ XG_OperatorEditor（QMainWindow，控制器 + Ui）
       ├─ Ui::XG_OperatorEditor        （自动生成，只有这里能碰）
       ├─ JsonIO::Docs                 （文档，唯一真相）
       ├─ QStandardItemModel           （树的数据）
       ├─ UITree::*                    （建表 / 建树 / 标题 / 翻译）
       └─ editArea::*（计划）           （右侧面板）
            └─ JsonIO / templates_AK   （底层，不认识 UI）
```

依赖只能**从上往下**：

```text
显示层  →  逻辑层  →  底层
```

反过来一律禁止：

```text
✗ jsonio.cpp   include 任何 QtWidgets
✗ templates.*  认识 QStandardItem / QLabel
✗ UITree       认识 ui_*.h
```

---

## 2. 文件地图

| 文件 | 层 | 职责 | 允许依赖 | 状态 |
|---|---|---|---|---|
| `include/LogicParts/jsonUtils/jsonStatus.hpp` | 基础 | `Responses` / `DisplayMode` / `WritingPolicy` | 无 | ✅ |
| `include/LogicParts/jsonUtils/jsonio.hpp`<br>`src/.../jsonio.cpp` | 文档 | 路径类型、读写、增删改、`Docs` | QtCore | ✅ |
| `include/LogicParts/templates.hpp`<br>`src/.../templates.cpp` | 数据 | `itemProperty` / `editType` / 模板构造 | QtCore | 🟡 仅 basic、health |
| `include/LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp` | 数据 | AK 预置路径 + 字段表 | 上面两层 | 🟡 |
| `include/LogicParts/jsonUtils/jsontree_UI.hpp`<br>`src/.../jsontree_UI.cpp` | 视图逻辑 | 父子表、建树、标题、翻译 | QtGui + 文档层 | 🟡 进行中 |
| `include/LogicParts/editArea_UI.hpp`<br>`src/.../editArea_UI.cpp` | 视图逻辑 | 右侧面板 | QtWidgets | ⬜ 空占位 |
| `include/xg-operatoreditor.hpp`<br>`src/xg-operatoreditor.cpp`<br>`src/xg-operatoreditor.ui` | 控制器 | 持有 Ui / Docs / model，接线 | 全部 | 🟡 |
| `src/main.cpp` | 启动 | 创建并显示窗口 | 控制器 | 🟡 有冗余 |

图例：✅ 稳定 ｜ 🟡 进行中 ｜ ⬜ 未开始

---

## 3. 数据流水线

每次“加载文档 → 显示树”都走这条链：

```text
ExampleOperator.json
  │
  ├─ Docs::rootObject()                          QJsonObject
  │     （唯一真相；所有读操作都从这里出发）
  │
  ├─ JsonIO::refreshRawData(root)                JsonPathSheet
  │     （全量路径：含标量、含根路径 {}、跳过 _meta）
  │
  ├─ UITree::makeChildPathTable(sheet, root)     QHash<JsonPath, JsonPathSheet>
  │     （过滤：只留容器；丢弃 declaration）
  │
  ├─ UITree::makeModel(parent, root, {}, table)  QStandardItemModel
  │     （每行写入 PathRole = 完整 JsonPath）
  │
  └─ 选中                                        QModelIndex → JsonPath
        └─ JsonIO::valueAt(root, path)           QJsonValue
              └─ 右侧面板（计划）                按 editType 生成控件
```

关键点：

```text
PathRole 是唯一的“身份”。不要从显示文本反推路径。
QJsonValue 只在需要“值”的时候取，树本身只存路径。
```

---

## 4. 三条硬规则

### 规则 1：`ui_*.h` 只出现在主类里

```text
只有 xg-operatoreditor.cpp 能 #include "ui_xg-operatoreditor.h"
```

因为它是生成代码，跟着 .ui 文件变。其他文件一旦引用，改界面就会连锁编译失败。

### 规则 2：底层永远不认识 UI

```text
jsonio.* / templates.* / templateConstPath_* 不许 include QtWidgets
```

判断方法：把这两个文件单独编译成静态库，能过就说明没漏。

### 规则 3：`UITree` / `editArea` 只放函数，不存状态

```text
它们是无状态的辅助层：输入路径/表/控件，输出 item/控件
状态只在两处：XG_OperatorEditor（Ui、model、索引）和 Docs（文档内容）
```

无状态的好处：可以脱离窗口测试，也不会出现“两个人各持一份文档”。

---

## 5. 每层该做什么 / 不该做什么

### `JsonIO`（底层）

```text
做：路径表示、读取、增删改、错误码、路径表遍历
不做：显示、排序、翻译、控件
```

### `templates_AK`（数据）

```text
做：字段描述表（key/title/order/editType）、预置路径、条目构造
不做：任何“怎么用”的逻辑
```

### `UITree`（视图逻辑，无状态）

```text
做：路径表 → 父子表；父子表 → item 树；路径 → 标题
不做：持有 model、连接信号、操作 Ui
```

### `editArea`（视图逻辑，计划）

```text
做：给定“容器路径 + 值”，生成/更新右侧控件
不做：决定选谁（那是主类的活）
```

### `XG_OperatorEditor`（控制器）

```text
做：持有 Ui、Docs、model；连接信号；响应选中；调度上面两层
不做：算法细节、路径解析、schema 查询
```

---

## 6. schema 的两个接入点

`itemProperty` 只在两个地方被查询：

| 位置 | 查什么 | 用途 |
|---|---|---|
| `UITree::titleOf` / `makeModel` | `itemProperty.title` | 树上显示中文 |
| `editArea`（计划） | `itemProperty.useType` + `.title` | 面板选控件 + 标签 |

约定：

```text
未命中 → 回退：title 用原文 key，editType 用 Auto
schema 只做装饰，不决定节点是否存在（存在性由 JSON 决定）
```

---

## 7. 名词表

| 中文 | 代码 | 说明 |
|---|---|---|
| 路径 | `JsonPath` | 一串 `PathNode`，表示 JSON 中的位置 |
| 节点 | `PathNode` | 路径的一段：key 或 index |
| 路径表 | `JsonPathSheet` | 多条路径 |
| 条目 | `QStandardItem` | 模型里的一行 |
| 容器 | object / array | 可以展开 |
| 字段 | 对象的一个键值对 | 面板编辑的对象 |

术语要求：

```text
“条目”只指 QStandardItem；“路径”只指 JsonPath。
不要在注释里用“条目”指路径——之前因此产生过一次设计误解。
```

---

## 8. 当前里程碑

```text
M1 树稳定        过滤 + 去 declaration + 标题 + 数组      ✅ 基本完成
M2 译文          dictOf + translate                       ← 现在
M3 排序          order + stable_sort
M4 面板只读      editArea_UI + editType
M5 写回 + 保存   replace + 脏标记
```

一次只做一关。每关完成时更新本文件第 8 节和第 2 节的状态列。

---

## 9. 已知待整理

```text
[ ] main.cpp 里多余的 JsonIO::Docs 实例（未使用，且写死 /home 路径）
[ ] XG_OperatorEditor::testDoc 目前是 public
[ ] UITree 中 translate / dictOf / get_iP_Hash_From 只有声明，没有定义
[ ] editArea_UI 是空文件，却已加入 CMake
[ ] templateConstPath_ARKNIGHTS.hpp 中 EXAMPLE_FILE 是绝对路径
[ ] dictFor 每次调用都重建 QHash（性能重复劳动，改法：函数内 static 缓存）
[ ] XG_OperatorEditor::init_Model 里的调用链过长（测试期遗留，待拆成局部变量）
```

---

## 10. 维护约定

改动下列内容时，同步更新本文档：

```text
[ ] 新增 / 删除文件
[ ] 跨层依赖（谁能 include 谁）
[ ] 数据流的顺序变化
[ ] 里程碑状态
```

提交信息里写清三件事：**做了什么 / 为什么现在做 / 怎么验证的**。
