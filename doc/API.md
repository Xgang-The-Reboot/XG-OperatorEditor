# XG-OperatorEditor API 手册

> 对应提交：`5b1af14`（2026-12-11）
> 适用范围：`JsonIO` / `Docs` / `templates` / `templateConstPath_ARKNIGHTS`
> 状态：显示层（`jsontree_UI`）尚未实现，相关章节标注为「规划」

本文档是**使用手册**，不是设计文档。目标是回答三个问题：

1. 这个函数怎么调、失败时给什么？
2. 这个结构体里每个字段是什么意思？
3. 有哪些已经踩过的坑，不要再踩一次？

约定：

```text
路径写法    /operator/basic/level        对象键
            /operator/archive/voices[0]  数组下标
返回值      "未定义" 指 QJsonValue::Undefined
状态        一律指 JsonIO::Responses
```

---

## 目录

1. [项目分层与依赖规则](#1-项目分层与依赖规则)
2. [快速开始](#2-快速开始)
3. [路径系统](#3-路径系统)
4. [状态码 Responses](#4-状态码-responses)
5. [低层 API：JsonIO](#5-低层-apijsonio)
6. [高层封装：Docs](#6-高层封装docs)
7. [模板系统（schema）](#7-模板系统schema)
8. [显示层：jsontree_UI（规划）](#8-显示层jsontree_ui规划)
9. [文件格式契约](#9-文件格式契约)
10. [已知边界行为与坑](#10-已知边界行为与坑)
11. [构建与验证](#11-构建与验证)
12. [维护约定](#12-维护约定)

---

## 1. 项目分层与依赖规则

| 文件 | 层 | 职责 | 是否依赖 UI |
|---|---|---|---|
| `jsonStatus.hpp` | 基础 | `Responses` / `DisplayMode` / `WritingPolicy` 枚举 | 否 |
| `jsonio.hpp` / `.cpp` | 逻辑核心 | 路径系统、读写、增删改、`Docs` | 否 |
| `templates.hpp` / `.cpp` | 逻辑核心 | schema 类型、AK 模板表、条目构造 | 否 |
| `templateConstPath_ARKNIGHTS.hpp` | 逻辑核心 | 预置路径 + AK 字段表 | 否 |
| `jsontree_UI.hpp` / `.cpp` | 显示 | `QStandardItemModel`、role、排序、翻译 | 是 |
| `xg-operatoreditor` | 显示/控制器 | 主窗口、持有 `Docs` 与模型 | 是 |

规则只有一条，但必须守住：

```text
显示层  →  可以依赖逻辑层
逻辑层  →  绝对不 include 任何 Qt Widgets
```

`Docs` 不认识树，`JsonIO` 不认识 `QStandardItem`。  
一旦反过来，单元测试和换 UI 都会变得不可能。

---

## 2. 快速开始

### 2.1 打开文档并读一个值

```cpp
#include "LogicParts/jsonUtils/jsonio.hpp"

using namespace JsonIO;

Docs doc(QStringLiteral("/path/to/ExampleOperator.json"));
if (!doc.isOK) {
    // 加载失败：文件打不开 / 不是 JSON / 不是本编辑器文件
    return;
}

const JsonPath levelPath{
    PathNode::fromKey(QStringLiteral("operator")),
    PathNode::fromKey(QStringLiteral("basic")),
    PathNode::fromKey(QStringLiteral("level")),
};

Docs::dataSet r = doc.get(levelPath);
if (r.responseCode != Responses::OK) {
    // 路径不存在或类型不对
    return;
}

qDebug() << r.value.toInt();       // 6
```

### 2.2 改一个值并保存

```cpp
Docs::dataSet r = doc.replace(QJsonValue(7), levelPath);
if (r.responseCode != Responses::OK) {
    // 失败时 doc 内部的 rootObj 不会被修改
    return;
}

if (!doc.saveTo(QStringLiteral("/path/to/ExampleOperator.json"))) {
    // 写文件失败（权限 / 磁盘）
}
```

### 2.3 遍历拿路径表（建树前用）

```cpp
Responses code;
const JsonPathSheet sheet = refreshRawData(doc.get({}).value, &code);
if (code != Responses::OK) { /* 目前只可能是 OverRecursed */ }

// NOTICE sheet 包含所有节点（含标量）和根路径 {}，建树前必须自己过滤
```

---

## 3. 路径系统

### 3.1 类型一览

```cpp
enum class PathType { key = 0, index = 1 };

struct PathNode {
    PathType type  = PathType::key;
    QString  key;              // type == key 时有效，否则为空
    int      index = -1;       // type == index 时有效，否则为 -1

    static PathNode fromKey(const QString setKey);
    static PathNode fromIndex(const int setIndex);
};

using JsonPath      = QList<PathNode>;   // 一条路径
using JsonPathSheet = QList<JsonPath>;   // 一张路径表
```

区分 key / index 的意义：

```text
["operator", "basic", "level"]     对象：按字符串取
["voices", 0, "title"]             数组：按下标取
```

如果只用 `QStringList` 存路径，`[0]` 会被压成字符串，取值时要再解析。  
`PathNode` 就是为了消除这一步。

### 3.2 构造路径

```cpp
// 逐个节点构造
JsonPath p{
    PathNode::fromKey("operator"),
    PathNode::fromKey("archive"),
    PathNode::fromKey("voices"),
    PathNode::fromIndex(0),
};

// 在已有路径上追加（推荐，避免手抄错）
JsonPath child = subPath(p, "title");   // QString 隐式转 KeyOrIndex
JsonPath next  = subPath(p, 0);         // int     隐式转 KeyOrIndex
```

`subPath` 会**复制**父路径再追加，返回新路径，不修改原路径。

### 3.3 `KeyOrIndex` 与隐式转换

```cpp
struct KeyOrIndex {
    PathType type = PathType::key;
    QString  key;
    int      index = -1;

    KeyOrIndex(const QString& setKey);   // 非 explicit，故意允许隐式转换
    KeyOrIndex(int setIndex);            // 非 explicit
};
```

用途只限于 `subPath` 的第二个参数，让调用处写成 `subPath(p, "name")` 而不是 `subPath(p, PathNode::fromKey("name"))`。

### 3.4 已知缺失：`PathNode` 没有 `operator==`

**这是目前最重要的待补项。** 后果：

```cpp
path.mid(0, n) != parentPath       // 编译失败：QList 比较需要元素可比较
QHash<JsonPath, …>                 // 需要 operator== 和 qHash
path.contains(someNode)            // 同样需要 operator==
```

在实验场用 `QStringList` 时这些都能直接跑，换到 `JsonPath` 会突然编不过。

建议补在 `jsonio.hpp` 的 `PathNode` 之后：

```cpp
inline bool operator==(const PathNode& a, const PathNode& b)
{
    return a.type == b.type && a.key == b.key && a.index == b.index;
}
inline bool operator!=(const PathNode& a, const PathNode& b) { return !(a == b); }
```

（`key`/`index` 在另一种类型下分别是空串/-1，所以三个字段全比是安全的。）

以后若要用 `QHash<JsonPath, …>`，还需要：

```cpp
size_t qHash(const JsonPath& path, size_t seed = 0);
```

### 3.5 `QVariant` 支持

`jsonio.hpp` 末尾已经声明：

```cpp
Q_DECLARE_METATYPE(JsonIO::JsonPath);
```

所以可以直接放进 role：

```cpp
item->setData(QVariant::fromValue(path), PathRole);
const JsonPath p = index.data(PathRole).value<JsonPath>();
```

---

## 4. 状态码 `Responses`

定义在 `jsonStatus.hpp`。

| 枚举 | 值 | 含义 | 典型触发点 |
|---|---|---|---|
| `Undefined` | 0 | 默认值，表示“没设置过” | 函数没走到赋值分支 |
| `OK` | 200 | 正常 | 成功 |
| `NotFound` | 404 | 路径/键/下标不存在 | `valueAt` / `removeAt` |
| `Forbbidon` | 403 | 拒绝 | 文件不是本编辑器文件、目标不可扩展 |
| `NotAnObject` | 405 | 根不是 JSON 对象 | `load` |
| `KeyIsAlreadyExist` | 406 | 键已存在 | `creatAt` 向对象插入重复键 |
| `WrongType` | 407 | 路径节点类型与容器不符 | 对象里给了 index / 数组里给了 key |
| `EmptyLocation` | 408 | 空路径 | `removeAt` |
| `Unterminited` | 416 | 未使用 | — |
| `OverRecursed` | 444 | 递归超限（上限 32） | `refreshRawData` |
| `ExpextedError` | 500 | 文件/IO 层错误 | `load` 打不开、`saveTo` commit 失败 |
| `GoldenGlow` | 0107 | 彩蛋（八进制写法，实际 71） | 未使用 |

拼写说明：`Forbbidon` / `ExpextedError` / `Unterminited` 都是**现存拼写**，改掉会破坏调用点，因此保留。

### 使用模式

```cpp
Responses code = Responses::Undefined;
const QJsonValue v = valueAt(root, path, &code);
if (code != Responses::OK) { /* 处理 */ }
```

指针参数都可以传 `nullptr`，表示“我不关心错误码”：

```cpp
const QJsonValue v = valueAt(root, path);   // 失败时返回 Undefined
```

### 已知不一致

```text
JsonIO::saveTo   → bool + Responses*
Docs::saveTo     → 只有 bool，不暴露错误码
```

---

## 5. 低层 API：JsonIO

### 5.1 `load`

```cpp
QJsonValue load(const QString& filePath, Responses* responseCode = nullptr);
```

| 项 | 说明 |
|---|---|
| 成功返回 | 根对象（`QJsonValue`，`isObject() == true`） |
| 失败返回 | `Undefined`（**不是空对象**） |
| 状态码 | `OK` / `ExpextedError` / `NotAnObject` / `Forbbidon` |

加载会做三重校验：

```text
1. 文件能打开
2. 内容是 JSON object
3. declaration.isFor_XG-editor == true
```

第 3 条是硬门槛：**不是本编辑器写出的文件一律拒绝**。

> NOTICE 失败时返回 `Undefined`。如果你写成 `load(p).toObject()`，会得到一个空对象并且看不出错误——必须看状态码。

### 5.2 `saveTo`

```cpp
bool saveTo(const QString& filePath,
            const QJsonObject& saveRootObj,
            Responses* responseCode = nullptr);
```

| 项 | 说明 |
|---|---|
| 返回 | 成功 `true`，失败 `false` |
| 状态码 | `OK` / `Forbbidon`（打不开）/ `ExpextedError`（commit 失败） |

- 使用 `QSaveFile`，写失败不会破坏原文件。
- `QJsonDocument::toJson()` 默认缩进，输出是人类可读的多行 JSON。

### 5.3 `refreshRawData`

```cpp
JsonPathSheet refreshRawData(const QJsonValue& rootV, Responses* err = nullptr);
```

- 遍历整个文档，收集**每一个节点**的路径。
- 内部跳过对象里的 `_meta`。
- **包含根路径 `{}`**（空路径），它是返回列表的第一个元素。
- **包含标量节点**的路径——它是一张“全量路径表”，不是“可显示节点表”。
- 深度上限 32；超限返回 `OverRecursed`，此时返回**已收集的部分**。

典型用法（建树前过滤）：

```cpp
JsonPathSheet visible;
for (const JsonPath& p : sheet) {
    const QJsonValue v = valueAt(root, p);
    if (v.isObject() || v.isArray())      // 你的设计：树上只放容器
        visible.append(p);
}
```

### 5.4 `valueAt`

```cpp
QJsonValue valueAt(const QJsonValue& srcValue,
                   const JsonPath& location,
                   Responses* err = nullptr);
```

| 项 | 说明 |
|---|---|
| 空路径 | 返回 `srcValue` 本身（`OK`） |
| 中途遇到标量 | `NotFound`，返回 `Undefined` |
| 键不存在 | `NotFound`，返回 `Undefined` |
| 成功 | `OK`，返回目标值（可能是 `null`，与 `Undefined` 不同） |

> 边界现状（2026-12-11 实测）：
> 数组分支的越界判断写成了 `index < 0 && index > size`，逻辑上恒为假（且应为 `||`、`>=`），
> 所以目前**没有任何越界拦截**。但 Qt 6 的 `QJsonArray::at()` 对越界/负下标返回 `Undefined`，
> 再由下一层递归转成 `NotFound`，因此实际行为正确、不会崩。
> 仍需修的是类型判断：`arr` 上给 key 节点时应返回 `WrongType`，而不是靠 `Undefined` 兜成 `NotFound`。

### 5.5 `creatAt`

```cpp
QJsonValue creatAt(const QJsonObject& rootObj,
                   const JsonPath& path,
                   const QString& newKey,
                   const QJsonValue& newValue,
                   Responses* responseCode = nullptr);
```

语义：**只增不改**。`path` 指向的必须是容器。

| 目标类型 | 行为 |
|---|---|
| Object | 插入 `newKey : newValue`；键已存在 → `KeyIsAlreadyExist`，原样返回 |
| Array | `append(newValue)`，**`newKey` 被忽略** |
| Undefined | `NotFound` |
| 标量 | `Forbbidon`（不可扩展） |

返回值：

```text
成功 → 新的根对象
失败 → 传入的原根对象（未修改）
```

> NOTICE 函数名是 `creatAt`（不是 `createAt`），历史拼写，调用时照抄。

### 5.6 `removeAt`

```cpp
QJsonValue removeAt(const QJsonValue& srcValue,
                    const JsonPath& location,
                    Responses* responseCode = nullptr);
```

| 情况 | 状态码 |
|---|---|
| 空路径 | `EmptyLocation` |
| 父是对象，最后节点是 key，键存在 | `OK` |
| 父是对象，最后节点不是 key | `WrongType` |
| 父是对象，键不存在 | `NotFound` |
| 父是数组，最后节点是 index 且在范围内 | `OK` |
| 父是数组，下标越界 | `NotFound` |
| 父是数组，最后节点是 **key** | `WrongType` |
| 父是标量 / `Undefined` | `Forbbidon` |

---

## 6. 高层封装：Docs

```cpp
class Docs {
public:
    struct dataSet {
        QJsonValue value        = QJsonValue::Undefined;
        Responses  responseCode = Responses::Undefined;
    };

    explicit Docs(const QString& filePath);
    void setRoot(const QString& filePath);

    dataSet get(const JsonPath& location) const;
    dataSet add(const QString& whatName, const QJsonValue& whatValue, const JsonPath& toWhere);
    dataSet remove(const JsonPath& what);
    dataSet replace(const QJsonValue& whatValue, const JsonPath& toWhere);
    bool    saveTo(const QString& filePath) const;

    bool isOK = true;

private:
    QJsonObject rootObj;   // 唯一真相源
};
```

### 6.1 方法表

| 方法 | 是否改内存 | 返回值含义 | 失败时 |
|---|---|---|---|
| `get` | 否 | `value` = 目标值 | `value` = `Undefined` |
| `add` | 是 | `value` = 新根 | 根不变 |
| `remove` | 是 | `value` = 新根 | 根不变 |
| `replace` | 是 | `value` = 新根 | 根不变 |
| `saveTo` | 否 | `true` = 写盘成功 | 返回 `false` |
| `setRoot` | 是 | 无 | 直接 return，不改动 |

### 6.2 标准调用形状

```cpp
Docs::dataSet r = doc.replace(newValue, path);
if (r.responseCode != Responses::OK) {
    // r.value 是原根（未修改）
    return;
}
// 成功：doc 内部 rootObj 已更新为 r.value
```

`add` / `remove` / `replace` 三个函数内部都会：

```cpp
results.value = 低层函数(...);
rootObj = results.value.toObject();   // 成功时是新根，失败时还是原根
```

所以“失败不改文档”是由低层函数“失败返回原值”保证的。

### 6.3 `isOK` 的边界

```text
isOK 只反映 构造 / setRoot 的结果
后续 add / remove / replace 失败不会把它改成 false
```

如果你需要“文档当前是否健康”，得自己根据每次的 `responseCode` 判断。

### 6.4 尚未实现

```text
✗ 脏标记（dirty）
✗ 撤销 / 重做
✗ 保存失败时的错误码细化
```

---

## 7. 模板系统（schema）

### 7.1 通用类型

```cpp
namespace templateSchema {

enum class editType {
    Auto,            // 类型自动推断
    Indirect,        // 容器节点：树上的中间节点，本身不可编辑
    QLineEdit,
    QTextEdit,
    QComboBox,
    QCheckBox,
    QSpinBox,
    QDoubleSpinBox,
};

struct itemProperty {
    QString  key     = "NONE";   // 原始键
    QString  title   = "未定义"; // 显示用译文
    int      order   = -1;       // 兄弟间显示顺序
    editType useType = editType::Auto;
};
}
```

### 7.2 AK 字段表

定义在 `templateConstPath_ARKNIGHTS.hpp` 的 `templates_AK::schema`：

| 表 | 作用容器 | 首行含义 |
|---|---|---|
| `itemProperty_Basic` | `operator/basic` | `{"basic", "基础信息", 999, Indirect}` |
| `itemProperty_Health` | `operator/archive/health` | `{"health", "基础健康检查", 999, Indirect}` |

约定：

```text
每张表的第一行 = 容器自己（order = 999，editType = Indirect）
其后的行      = 该容器的直接字段
order         = 兄弟之间从小到大显示
```

### 7.3 查表建议

不要用**裸 key** 建全局表：

```text
main.contents 和 secrets.contents 都叫 "contents"
```

两种可行方案：

```text
A. 一张表 + 裸 key          → 只在“每张表独立一个 QHash”时成立
B. 一张总表 + 完整路径 key  → QHash<QString, itemProperty>，路径用 "/" 拼接
```

无论哪种，**未命中必须回退**：

```cpp
itemProperty fallback;
fallback.key     = path.last();
fallback.title   = path.last();
fallback.useType = editType::Auto;
```

回退保证“schema 只是装饰层”：表写漏了，最坏结果是显示英文键、用默认控件，而不是树少一截。

### 7.4 枚举与常量

| 名称 | 内容 |
|---|---|
| `templates_AK::level::Code` | 星级：`machine=1` … `eliteExp=6` |
| `templates_AK::level::CodeList` | 对应中文：支援机械 … 高级资深干员 |
| `templates_AK::health::ExamGrade` | 评级：`lacking=0` … `elite=5` |
| `templates_AK::health::GradeList` | 对应中文：缺陷 … 卓越 |
| `templates_AK::createArchiveItem()` | 生成一条 `{title, text, _meta}` 的档案条目 |

### 7.5 预置路径

`templates_AK::path` 中的路径**全部指向容器**，用于只读展示或固定编辑区：

```text
archiveBasic    /operator/basic
archiveHealth   /operator/archive/health
archiveMain     /operator/archive/materials/main/contents      （数组）
archiveSecrets  /operator/archive/materials/secrets/contents   （数组）
archiveVoice    /operator/archive/voices/contents              （数组）
Invalid_Test    非法路径，用于测试健壮性
EXAMPLE_FILE    示例文件绝对路径（开发用，发布前应改为资源内嵌）
```

---

## 8. 显示层：`jsontree_UI`（规划）

现状：`include/LogicParts/jsonUtils/jsontree_UI.hpp` 只有 `#pragma once`，`.cpp` 只有两行 include，**尚未实现**。

约定职责：

```text
持有      QStandardItemModel
维护      PathRole（JsonIO::JsonPath）、KindRole、EditorType 等自定义 role
负责      建树、按 schema 排序、翻译标题
不负责    读写文件（交给 Docs）
```

边界示例：

```cpp
item->setData(QVariant::fromValue(path), PathRole);   // 已支持：JsonPath 有 metatype
```

规划中的规则：

```text
树       = 只读导航（DisplayRole 只是标签，永不写回 JSON）
面板     = 标签用 QLabel，可编辑的值用对应控件
排序     = 建 item 之前对路径表排序；不要依赖 QStandardItemModel::sort()
```

---

## 9. 文件格式契约

一个可被本编辑器打开的文件必须满足：

```text
1. 根是 JSON 对象
2. declaration.isFor_XG-editor == true
3. 编码 UTF-8，人类可读（缩进、不加密、不二进制）
```

顶层结构：

```text
declaration                     声明与权限
operator
├─ basic                        基本信息
└─ archive
   ├─ health                    体检
   ├─ materials
   │  ├─ main.contents[]        履历条目
   │  └─ secrets.contents[]     密录条目
   └─ voices.contents[]         语音条目
```

关于 `_meta`：

```text
- 显示层跳过，不建节点
- 内含 isDisplay / writingPolicy 等元信息
- 内置模板的权限在代码里硬编码，因此“打开前只检查声明”是安全的
```

关于顺序：

```text
对象键的顺序 = QJsonObject 内部字母序，不保留书写顺序
数组顺序     = 原序，且是用户可编辑的顺序
```

所以**显示顺序不能依赖 JSON 书写顺序**，只能来自 `itemProperty.order` 或路径表顺序。

---

## 10. 已知边界行为与坑

### 10.1 `removeAt` 的错误码顺序（已修复）

旧版本先检查下标范围、再检查节点类型，而 key 节点的 `index` 是 `-1`，所以“数组 + key 节点”永远先进越界分支，返回 `NotFound`。

现在类型检查在前：

```cpp
removeAt(root, {…, PathNode::fromKey("x")})   // 父是数组 → WrongType，文档不变
```

回归用例已覆盖：对象+index、数组+key 都应返回 `WrongType`。

### 10.2 `valueAt` 的越界闸门是死代码

```cpp
if (lenth < 0 && lenth > srcArr.size())   // 恒为假：不可能同时 <0 且 >size
```

应该是：

```cpp
if (lenth < 0 || lenth >= srcArr.size())
```

当前不影响结果，因为 Qt 6 的 `QJsonArray::at()` 对越界返回 `Undefined`，下一层递归把它变成 `NotFound`。但两点要注意：

```text
1. 这段是误导性代码：读代码的人会以为“有保护”，实际没有
2. 一旦以后去掉 getAt 开头的 isUndefined 判断，问题立刻暴露
```

建议一并补上类型检查，与 `removeAt` 保持一致：

```cpp
} else if (srcValue.isArray()) {                       // 数组分支
    const PathNode& node = location.at(depth);

    if (node.type != PathType::index) {
        if (err) *err = Responses::WrongType;
        return false;
    }
    if (node.index < 0 || node.index >= srcArr.size()) {
        if (err) *err = Responses::NotFound;
        return false;
    }

    auto recValue = srcArr.at(node.index);
    return getAt(recValue, location, receiver, maxDepth, err, depth + 1);
}
```

变量名 `lenth` 也建议改成 `index` 或 `idx`。

### 10.3 `load` 失败返回 `Undefined`，不是空对象

```cpp
QJsonObject o = load(path).toObject();   // 失败时 o 是空对象，且没有错误信息
```

必须看 `Responses`。

### 10.4 `refreshRawData` 包含标量与根路径

它返回的是**全量**路径表。建树前必须过滤容器，且要忽略第一个空路径。

### 10.5 `QJsonObject` 字母序

`{ "name":…, "level":… }` 遍历出来是 `level`、`name`。任何“按书写顺序显示”的想法都会失败。

### 10.6 `Docs::saveTo` 不返回错误码

失败只知道 `false`，不知道是权限还是磁盘。排查时直接看 `qDebug` 输出。

### 10.7 `isOK` 不随编辑变化

见 6.3。

### 10.8 `PathNode` 缺 `operator==` / `qHash`

见 3.4。这是从 `QStringList` 迁移到 `JsonPath` 时第一个会挡住的编译错误。

### 10.9 枚举拼写

`Forbbidon` / `ExpextedError` / `Unterminited` 是现存拼写，保留。

### 10.10 `EXAMPLE_FILE` 是绝对路径

`templateConstPath_ARKNIGHTS.hpp` 里的示例路径绑定了开发机目录，发布前应改为内嵌资源或相对路径。

---

## 11. 构建与验证

```bash
cmake -S . -B build
cmake --build build -j"$(nproc)"
./build/src/xg-operatoreditor
```

- `main.cpp` 目前只负责启动窗口，**不含自动化测试**。
- 建议给 `JsonIO` 单独建一个测试目标（只链接 `Qt6::Core`，不链接 Widgets），覆盖：
  `valueAt` 正常/缺失/越界/类型不符、`removeAt` 各分支、`Docs` 增删改查 + 保存后重载。
- `ExampleSave.json` 是测试输出，已在 `.gitignore` 中。

---

## 12. 维护约定

改动下列内容时，**必须**同步更新本文档：

```text
[ ] 任何公开函数签名
[ ] 任何状态码的触发条件
[ ] PathNode / JsonPath / itemProperty 的字段
[ ] 文件格式契约（第 9 节）
[ ] 第 10 节的“已知边界行为”
```

提交信息里至少写清三件事：

```text
做了什么 / 为什么现在做 / 怎么验证的
```

版本记录：

| 日期 | 提交 | 内容 |
|---|---|---|
| 2026-12-11 | `5b1af14` | 首版：JsonIO / Docs / 模板系统 / 已知坑 |
| 2026-12-11 | 工作区 | `removeAt` 错误码顺序修复；补 `Q_DECLARE_METATYPE(JsonPath)`；标注 `valueAt` 死代码与待修项 |
