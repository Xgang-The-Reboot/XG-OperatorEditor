# 模板-配置 文件对编写指南

本文档将会告诉您本编辑器使用的配置文件和模板文件格式，方便您编写自己的角色格式
（我尤其考虑了二游）

> [!TIP]
> 在阅读本文件之前，我十分建议您先了解 Json 语法，参考资料：

- [菜鸟教程](https://www.runoob.com/json/json-syntax.html)
- [Wikipedia](https://zh.wikipedia.org/zh-cn/JSON)

## 配置文件

### 名词解释

#### 文档

您所编辑的文件 Json 被称作“文档”，这份文件是您的主要心血结晶。

#### 配置

文档所依赖的编辑器控件创建*规则*被称为 “配置”，没有配置，您的文档只能用比较原始的方式进行显示和编写。

硬编码在代码中的配置不仅导致作为用户的您被锁定在方舟生态，作为开发者的我也会苦于编码的不便。

于是在扁平化更新之后正式添加上了对配置文件的支持。

#### anchors 锚点

> [!IMPORTANT]
> 该部分配置尚未启用，在目前的版本中，您尚不需要编写锚点内容

该位置用于存储供程序快速访问的锚点，仅需使用混合数组进行编写即可，程序内部在读取时会自动转化为可处理的格式

格式

```json
	"anchors" : {
		".charaName" : ["path","to",0,"character's","name"]
	}
```

#### enum 枚举

每个游戏中都会有一些有序、有限且长期稳定的量，我称之为*枚举*。以下是常见的枚举量：

**等级职称**，比如明日方舟各个星级对应的职业职称；

**职业种类**，比如明日方舟中一直没有变动过的职业种类；

**元素种类**，比如原神中的七元素；

武器种类；职业分支 等

#### itemProperty 条目属性

> [!NOTE]
> 从技术上，该条目是完全可选的，该内容的存在意义是为了用户体验
 
每一个字段不仅仅有数据本身，要想让用户能比较舒畅地进行编辑，还需要将字段进行包装，告诉编辑器应该按照什么样的规则生成编辑控件，并如何建立前后端的数据联系。一个条目包含如下属性：
 
- `<key>` 键：和您文档中的相关条目完全匹配，否则程序会无法解析
- `translation` 译文：Json 文档中的所有键应统一使用英文进行编写。对于非英文母语者来说，直接阅读键可能会有些困难，该属性用于提供译文，目前仅提供单个语言支持，后续会对多语言做拓展支持。
- `order` 顺序：默认情况下，Qt 会按照键的首字符 Ascii 顺序进行排列。该属性指定您希望的顺序，防止内容顺序错乱
- `editType` 编辑控件类型：默认类型并非完全如您所愿。该属性用于控制使用何种控件类型，本编辑器支持的控件类型如下图所示，名称完全按照 Qt 官方命名

[使用的示例文件](StaticFiles/WidgetDisplay.json)

[使用的示例配置](StaticFiles/config_WIDGET_DISPLAY.json)

![支持的控件](StaticFiles/DisplayOfWidgets.png)

- `enum`*(可选)* 使用的枚举表：该属性通常和 `editType` 为 `QComboBox` 的条目配合使用，填入位于 `enums` 中的键即可建立两者的联系

一个完整的条目属性示例如下

```json
	"item" : {
		"order" : 0,
		"translation" : "条目名称",
		"editType" : "QLineEdit",
		"enum" : "MY_ENUM_TABLE"
	}
```

### 基本

**命名规范：** `config_<Template_Type>.json`

 程序会在内部识别文档声明区的 `Template_Type` 字段并字符串拼接后严格匹配，若无法匹配则退化到默认兼容

**结构：** 目前版本的的配置文件遵循如下结构：

- `.declaration` -- 声明数据区：用于写入元数据  
- `enums` -- 枚举数组：用数组的形式将您要添加的枚举。我十分建议您*完全确定*您要添加的量是**有序**且**有限**的才考虑添加枚举数组，否则请使用其他编辑方法如 `QLineEdit`/`QPlainTextEdit` 等
- `itemProperty` -- 条目属性列表：用于按照 `Json 路径` 的组织方式存储条目属性*集合*。

### .declaration 声明数据区

该位置用于进行元数据声明，一个完整的声明必须包含以下内容

```json
    ".declaration": {
        "isFor_XG-editor" : true,
        "Type_Match": "<Template_Type内容>",
        "Schema_Version": 2
    }
```

还有其他可选内容，完整的声明如下

```json
    ".declaration": {
        "isFor_XG-editor" : true,
        "Name": "程序配置_明日方舟",
        "Template_Type": "CONFIG",
        "Type_Match": "ARKNIGHTS",
        "Schema_Version": 2
    }
```

是的，配置文件本身也有 `TemplateType` 字段，这部分内容目前没用，我准备做内置配置编辑器的时候再利用该键值对

不进行正确的声明会导致程序拒绝打开配置文件，对于文档文件也是同理。

### enums 枚举量数据区

该位置用于放置所有枚举量，按照如下的格式

```json
	"enums" : {
		"enum0" : [
			"str0",
			"str1",
			2,
			3.00
		],
		"enum1" : [
			"..."
		]
	}
```

要想在条目属性中链接到对应的枚举表，请在编辑条目属性时添加如下键值对：

```json
"enum" : "YOUR-ENUM-TABLE"
```

> [!NOTE]
> 注意，枚举表只有当 `editType` 为 `QComboBox` 的时候才会被解析。

### itemProperty 条目属性数据区

> [!IMPORTANT]
> 这部分的内容尚未定稿，将可能在未来版本中变动
> 原因：目前的条目属性和条目属性数据区的组织并不完善

您可以在此写入条目属性表，表的命名格式是 `key0/key1/key2`，就像您的电脑文件管理器路径按照 `home/USERNAME/Download/file.suffix`(Mac/Linux) 或 `C:\downloads\file.suffix`(Windows) 来分隔不同路径一样。

事实上，本配置文件的撰写语法上大量参考了 Linux 文件系统

内部的每一个条目属性就和 [条目属性解释](#itemProperty-条目属性) 那样来编写

> [!IMPORTANT]
> 这样就要求您的 文档 Json 键 **不允许出现** 字符 `/` ，否则会导致严重的行为错误。

遇见数组下标，忽略即可，因为程序在解析的时候也是忽略数组下标的。

您可以编写 `GENERAL` 通用表，该表将会作为文档的自动回退来使用。

这是例子

```json
	"itemProperty" : {
		"GENERAL" : {
			"item0" : {
				"..." : "..."
			}
		},
		"key0" : {
			"item0" : {
				"order" : 0,
				"translation" : "条目0",
				"editType" : "QLineEdit" 
			},
			"item1" : {
				"..." : "..."
			},
		},
		"key0/key1" : {
			"..." : {
				"..." : "..."
			}
		}
	}
```


