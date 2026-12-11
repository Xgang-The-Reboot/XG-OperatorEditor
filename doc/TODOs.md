# TODO
## 计划
### 图例

- [ ] 处于规划阶段
- [ ] ==正在进行中==
	- [x] ~~子项目不完全结束~~
	- [ ] ==父项目也会被标记为正在进行中==
- [x] ~~完结撒花~~

### 正式TODOs
可以参考本手写文件
![手写文件](/home/nozmot/projects/QT-projects/XG-OperatorEditor/DesignMaterials/handWritingProjectStructure.png)
感谢群友的指导
![指导](/home/nozmot/projects/QT-projects/XG-OperatorEditor/DesignMaterials/1795620658586.png)
- [ ] 前置工作
	- [x] ~~写一份标准 json 确定文档处理标准~~
		- [x] ~~大致标准~~
		- [x] ~~机器友好标准~~
		可以参考酒馆世界书的组织格式
		不能详细，至少最后一个类必须用自己开发的编辑器包进去
	- [x] ~~确定大致架构，并提前连接可能用到的库~~
	- [ ] *（可选）把仓库丢到GitHub开源，方便大家跟踪开发状况*
	- [x] ~~确定要实现哪部分逻辑并用头文件的形式保存下来~~
		- [x] ~~jsonio -- Json读写处理，使用**Qt**的json库~~
		- [x] ~~jsonPacking -- Json 编辑包装类~~
		这一项可以为之后进行世界卡导出铺路
	- [ ] 学习相关基本理论
		- [x] Qjson*
		- [x] QFile
		- [x] QSaveFile
		- [ ] QHash 查表会用，要不然靠约定只能是脆弱同盟
		- [ ] QDir
		- [ ] Qt 代理
			- [ ] QStyledItemDelegete
			这个代理（控制器）支持个性化，所以大家一般用它
		- [ ] QTreeView
			- [ ] QStandardItemModel
<!-- 			 NOTICE 删除了 QAbstractItemModel 项目，因为 QStantardItemModel 是基于 QAbstractItemModel 的 -->
		- [ ] Qt Designer
			- [ ] 界面
			- [ ] Action 编辑器
			- [ ] 信号/槽编辑器
			- [ ] 动态 UI 加载
- [ ] 开发过程
	- [x] 处理Json类包装问题，这也是之后允许用户添加自定义类/模板的关键，我只需要保证一个声明类
	已经由 Docs 类承担，之后的工作由它进行
	- [ ] 保证基本功能正常运行
		- [x] Json文档的IO
			- [x] 硬编码功能验证
			- [x] ==**Input** 递归只读读取==
				- [x] 遍历读取，获取整体结构
				- [ ] *（可选）目前构造路径的方式太麻烦了，有没有什么法子简化一下路径增删改*
				- [x] 指定读取，获取某一条目
				- [x] 基本完成，但是还有错误检查机制需要做。利用好 Json 的键都是字符串的特性
				- [x] 已经结束了错误检查机制
				- [x] 对象树递归
				- [x] 访问路径下面的条目，比如一个档案文本和标题甚至单独把数组拉出来
			- [x] ==**Output** 递归写入==
				- [x] 创建模板条目，为调用 `create*` 系列函数做准备 请翻看 **存档->模板** 条目段获取细节
				- [x] 怎么保存，保存的逻辑该怎么设计
				- [x] 增添某一个值
				- [x] **删除某一个值** 值得庆祝，这是第一个我自己调试发现问题并解决掉的函数
			- [ ] ~~最后，把 `JsonIO` 同 `xg-operatoreditor` 类联系起来~~
			但是怎么联系呢？难不成要把 [jsonio](/home/nozmot/projects/QT-projects/XG-OperatorEditor/include/LogicParts/jsonUtils/jsonio.hpp) 中的所有函数全部包装成类函数吗？
			还真不一定，因为 json 工具函数全都是随意调用的函数，只是被命名空间包裹起来了，我完全可以只在主类中开门调用这些不能直接 connect 掉的函数，
			对于 `QTreeView` 也是同理，后端处理数据（比如 goJson 函数拿原始路径， StandardItemModel 处理建树），前端用来展示
			- [x] 或者自成一派叫 `Docs`
	- [ ] *(上一条完成后)* 完善错误兜底机制
		- [ ] 设置严格模式：（默认**不开启**），我需要对我的模板负责
			- [ ] 完全严格：只能在给定的框架里撰写，禁止增删对象
			- [ ] 选择性严格：仅能增删预定义的对象，适合酒馆角色卡创作
		- [ ] 允许用户无视错误直接读取（弹窗通知并弹出一个有颜色的横幅提醒用户）
		理论上应该也能正常读取，因为本质就是Json编辑器，所谓的类型安全检查只是保证确确实实是我这个编辑器生成的，我也可以一个模板提供多个版本（比如其他UP开发的干员编辑器格式，前提是人家愿意把存档规范开放出来，要不然我也只能瞎猜，这也是为什么我不用二进制保存格式，最烦加密存储了）
		- [ ] 能不能正确读取（正确读取包括无视错误）
			- [x] 硬编码功能验证
			- [ ] 无视错误
		- [ ] 能不能正常保存（正确保存包括无视错误）
			- [x] 硬编码功能验证
			- [ ] 无视错误
		- [x] 完善报错机制
			- 目前有两个选择，一个是状态码机制，另一个是布尔返回值机制，我现在是两个都有，目前正在侧重于状态码机制
			*已经确定是状态码机制，我后面写其他项目代码代码可能会延续这个风格*
	- [ ] UI核心控件与后台逻辑交互
		- [ ] 文档的快捷开启（似乎需要处理命令行参数）
		- [ ] 文档的内容删改
		- [ ] 一键保存
	- [ ] *（上面都完事了再来）* UI打磨
		- [ ] *左边结构树*：把递归读取的对象名称送给 `treeView`
		- [ ] *右边编辑器*：根据原定设计把每一个页面该怎么显示都做好
		*具体细节请看尾部* ***UI设计*** *部分*
```text
treeView					|scroolArea
.root						|干员名称：|comboBox选择语言| __QLineEdit__
|declaration(不编辑)			|干员代号：|comboBox选择语言| __QLineEdit__
|operator					|生日：	 ^DateEdit^
|基础信息		<编辑中>			|xx不应该在 operator::基础信息 中被编辑xx 档案：因为是对象且未被单独明确指示要在这里被编辑
|archive					|
|   |...					|
							|
							|
							|
```
		这样做文件可读性更好，但是我作为开发者就要吃大便了，因为要不停拆 `QJsonValue` 再 `toT()` 
		- [x] 或者根据下面的问题，重新修改文件规范
		这样就有一个问题：人是活的，人知道什么类该在哪里编辑，什么类不该，人能一眼看出哪个类大，哪个类小，马上就知道哪个用 comboBox 放在一页，哪个不应该。
		所以为了减低机器识别压力，可以这么处理规范。
		- ~~每一页 ScrooArea 的对象递归深度为*0*，也就是本对象中所有要在一页中编辑的内容均**不是子对象**，如果要想编辑分层内容，比如 `root::operator::code::<langrage>`，则 code 应该是数组，而并非对象，可读性由C++代码中的枚举进行保证，也就是 [templates.hpp](../include/LogicParts/templates.hpp) ~~
		- ~~ 如果是子对象，那么就丢到对象树中让用户跳转~~
		- 这段内容过时了
		> 写到这里的时候模板文件应该改了
			
		- [ ] 允许长文本编辑区改文字大小，不然高分屏用户就得拿显微镜写文档了
		- [ ] 转成代码写入UI吧，终于意识到 Designer 不灵活的问题了
		
- [ ] 关键工作
	- [ ] 
		妈的赶紧装一个 `MinGW` 这个程序是要给Windows用户用的
		*或*
		用自己的Windows台式机装一套编译套件（我笔记本是仅Linux，但我没有教条到都装上Linux，我有个台式Win）
		- [ ] 理论上可以发布`Linux/Windows`双版本
			- [ ] Linux
			- [ ] Windows
<!-- NOTICE 我已经有Wine和Proton了，Qt程序已经确认能在Proton环境跑（鹰角启动器纯Qt5写的，甚至能吃到我在宿主机灌进去的环境变量） -->
	- [ ] 自测一遍，将自己的自设写进去
	- [ ] 找喜欢写文字的人做测试（我有这个用户群体），必须听取反馈
- [ ] 后续展望
	- [ ] 提供多文件编辑功能，类似 Kate
	- [ ] 提供更多模板
	- [ ] 加入网络IO
	↓
	- [ ] 接入群主的剧情演绎器（**特别红线**：禁止WebEngine，我最讨厌浏览器程序了）
	
## 想法
不做还真不知道这是个多么宏大的工程，基本上算是个小型Kdevelop了，只不过是管Json的。
感觉要是自己在课余时间全栈开发的话，应该一个寒假应该是不太够的
我其实喜欢这种感觉（不会只有我这样吧，我很早就听闻但凡和Linux有深度接触的程序员都愿意把自己喜欢的事情做到极致而尽量压缩他们认为非必要的事情，并乐此不疲……我还真是这样）


# 存档
主要都是已经废弃掉的内容，要不然怎么叫存档
## 自定义的文档规范

标准Json不支持注释，所以这里连带着注释先复制一份，爆红是正常的
### 初版 （已废弃）

```json
{
	//先声明文档，防止错误地读入不是本编辑器的文件
	"declaration" : {
	"isFor_XG-editor" : true,		//编辑器标识符，读不到或者读到后值非真直接拒绝打开文件
	"templateType" : "ARKNIGHTS"	//模板类型
	},
	"operator" : {
		"level" : 6,		//干员星级，从 1 开始
		"levelCodeList" : [		//干员星级对应职称表，这个表我没想好是放在源码文件还是读取json，或者两个地方放都可以，只要我不读取就能跑（
			false,			//这是一个占位符，用来把起点顶到 1 （几乎所有编程语言的 “数字起点”都是 0 ）
			"支援机械",
			"预备干员",
			"正式干员",
			"精英干员",
			"资深干员",
			"高级资深干员"
		],
		"name" : {			//干员名称基类
			"cn" : "纳兹莫特",
			"en" : "Nozmot",
			"jp" : ""
		},
		"code" : {			//干员代号基类
			"cn" : "纳兹莫特",	//在明日方舟中，真名就是代号的并不少见
			"en" : "Nozmot",	//英文代号根据明日方舟设计：必须显示；但是咱没有这么多条条框框，这部分自由交给作者
			"jp" : ""
		},
		"sex" : "男",			//这个就不用说了吧
		"fightingExp" : "没有战斗经验",
		"born" : "？？？",		//出生地
		"form" : "拉特兰",		//出身
		"belongTo" : "拉特兰",	//归属阵营
		"race" : "萨卡兹",		//种族
		"height" : 179,			//身高，你别给我进去一个浮点数，JS对类型是不严格的，但是C++对类型严格
		"birthday" : {			//生日，这个在前端会使用一个时间选择器来操作
			"year" : 1100,
			"month" : 3,
			"day" : 23
		},
		"archive" : {		//档案基类
			"health" : {		//体检：这部分包含混合类型的数据
				"isAffected" : true,	//是否感染者？
				"mergeRate" : 0,		//体细胞与源石融合度
				"isCRYstalized" : false,//是否有体表源石结晶，"cry" 被单独提出来大写是小巧思 // cry v.哭 -> 表示矿石病给感染者带来了痛苦，正巧 "结晶化" 一词中包含 "cry" 字段
				"CRYstalizition" : 0.13,//血液源石结晶密度
				"examGrade" : {				//综合体检测试
					"physicStrength" : 2,		//物理强度
					"flexible" : 2,				//战场机动
					"physicTolerance" : 1,		//生理耐受
					"tacticalPlanning" : 0,		//战术规划
					"tacticalSkill" : 0,		//战术技巧
					"originiumTolerance" : 4	//源石技艺适应性
				},
				"examGradeList" : [			//评级表，因为要提高自由度，这个表一定是要可拓展的，但是怎么拓展？
					"缺陷",
					"较差",
					"普通",
					"标准",
					"优良",
					"卓越"
				]
			},

			//测试组织形式，用数组访问最大的问题还不是可拓展性，而是越界访问和可读性，JS数组中没有枚举……但是我可以在写C++代码的时候用枚举，
			//但是枚举的使用前提就是 *目标有限* ，显然不能用在自定义编辑器里
			//我认为用数组的组织方式是一个败笔，需要改 （已经改完）
			"materials" : {			//档案文本基类
				"main" : {
					"25" : {
						"title" : "信赖 25" ,
						"text" : "正文在这里",
						"isEnable" : true
					},
					"?!GAYGAY!?" : {
						"title" : "信赖 阿达希尔",
						"text" : "正文在这里",
						"isEnable" : true
					}
				},
				"secrets" : {		//秘录基类
					"hisFirstGun" : {
						"Title" : "他的第一把铳",
						"text" : "按照律法，每一位拉特兰公民成年后均可领取属于他们自己的铳，而荣获此荣誉的人……\n通常是萨科塔\n",
						"isEnable" : true
					}
				}
			},
			"voices" : {		//语音记录
				"__ARKNIGHTS__" : {
					"title" : "标题",
					"text" : "明日方舟"
				},
				"greeting" : {
					"title" : "问候",
					"text" : "早啊博士！唔……没什么要说的了……"
				}
			}
		}
	}
}

```

### 修改后的文件规范 （仍然已废弃，以最新的模板文件为准）
我参考了一下酒馆世界书的json文档格式，发现数组很适合大量Json对象的写入，这些Json对象都有 *量大、顺序敏感（由用户自定义顺序）、对象本身的名称不重要* 的特点，
而且，尤其是数组 **顺序敏感** 的特性，可以在一定程度上解决“无法排序”的问题
所以
**不应该放弃使用数组，而应积极采用数组**

修改后的规范在下面
```json
{
	"declaration" : {
		"_meta" : {
			"isDisplay" : false,
			"writingPolicy" : 0
		},
		"isFor_XG-editor" : true,
		"templateType" : "ARKNIGHTS",
		"schemaVersion" : 1,
		"templateVersion" : "0.0.1",
		"author" : "Xgang",
		"link" : "https://xgang-the-reboot.top"
	},
	"operator" : {
		"_meta" : {
			"isDisplay" : true,
			"writingPolicy" : 1
		},
		"level" : 6,
		"name" : {
			"_meta" : {
				"isDisplay" : true,
				"writingPolicy" : 2
			},
			"cn" : "纳兹莫特",
			"en" : "Nozmot",
			"jp" : null
		},
		"code" : {
			"_meta" : {
				"isDisplay" : true,
				"writingPolicy" : 2
			},
			"cn" : "纳兹莫特",
			"en" : "Nozmot",
			"jp" : null
		},
		"sex" : "男",
		"fightingExp" : null,
		"born" : null,
		"form" : "拉特兰",
		"belongTo" : "拉特兰",
		"race" : "萨卡兹",
		"height" : 179,
		"birthday" : {
			"_meta" : {
				"isDisplay" : true,
				"writingPolicy" : 1
			},
			"year" : 1100,
			"month" : 3,
			"day" : 23
		},
		"archive" : {
			"_meta" : {
				"isDisplay" : true,
				"writingPolicy" : 2
			},
			"health" : {
				"_meta" : {
					"isDisplay" : true,
					"writingPolicy" : 1
				},
				"isAffected" : true,
				"mergeRate" : 0,
				"isCRYstalized" : false,
				"CRYstalizition" : 0.13,
				"examGrade" : {
					"_meta" : {
						"isDisplay" : true,
						"writingPolicy" : 1
					},
					"physicStrength" : 2,
					"flexible" : 2,
					"physicTolerance" : 1,
					"tacticalPlanning" : 0,
					"tacticalSkill" : 0,
					"originiumTolerance" : 4
					}
				},
			"materials" : {
				"_meta" : {
					"isDisplay" : true,
					"writingPolicy" : 1
				},
				"main" : {
					"_meta" : {
						"isDisplay" : true,
						"writingPolicy" : 2
					},
					"contents" : [
					{
						"_meta" : {
							"isDisplay" : true,
							"writingPolicy" : 1
						},
						"title" : "信赖 25" ,
						"text" : "正文在这里",
						"isEnable" : true
					},
					{
						"_meta" : {
							"isDisplay" : true,
							"writingPolicy" : 1
						},
						"title" : "信赖 阿达希尔",
						"text" : "正文在这里",
						"isEnable" : true
					}
					]
				},
				"secrets" : {
					"_meta" : {
						"isDisplay" : true,
						"writingPolicy" : 2
					},
					"contents" : [
						{
						"_meta" : {
							"isDisplay" : true,
							"writingPolicy" : 1
							},
						"Title" : "他的第一把铳",
						"text" : "按照律法，每一位拉特兰公民成年后均可领取属于他们自己的铳，而荣获此荣誉的人……\n通常是萨科塔\n",
						"isEnable" : true
						}
					]
				}
			},
			"voices" : {
				"_meta" : {
					"isDisplay" : true,
					"writingPolicy" : 2
				},
				"contents" : [
					{
					"_meta" : {
						"isDisplay" : true,
						"writingPolicy" : 1
					},
					"title" : "标题",
					"text" : "明日方舟"
					},
					{
					"_meta" : {
						"isDisplay" : true,
						"writingPolicy" : 1
						},
					"title" : "问候",
					"text" : "早啊博士！唔……没什么要说的了……"
					}
				]
			}
		}
	}
}


```

## 模板条目
这些条目都是通用模板，包裹在对应的命名空间中，需要用到时直接 `createT()` ，
调用的时候调用对象插入（然后把旧的 ~~放到转转回收~~ 释放）
但是具体不想怎么插入，想这些模板结构
### AK 明日方舟模板 
**新的 信赖档案条目/密录档案条目/语音档案条目**
全都用这一套模板
```json
{
"_meta" : {
	"isDisplay" : true,
	"writingPolicy" : 1
},
"title" : "标题",
"text" : "明日方舟"
}
```
所以根据 `QJsonObject` 的构造函数规范，需要这样一个代码
```cpp
QJsonObject createArchiveItem(){
	QJsonObject metaInfo{
	 {"isDisplay",true},
	 {"writingPolicy",int(JsonIO::WritingPolicy::fixed)}
 };
	QJsonObject templateArchiveItem_AK{
	 //其实把这两个的值设置成空也行
	 {"title",QStringLiteral("请输入标题文本")},
	 {"text",QStringLiteral("请输入正文文本")}
 };
	//然后……进行插入，修改原始对象

	templateArchiveItem_AK.insert("_meta",metaInfo);
	return templateArchiveItem_AK;
  }
```
这还只是创建了一个模板对象，还得插入到预定位置。
我觉得这样还是不够灵活，再造一个直接把对象添加到对应数组后头的函数
```cpp
bool appendArchiveItem(JsonPath targetLocation){
	targetArray
	getAt(targetLocation,targetArray);
	targetArray.aappend(createArchiveItem());
	return true;
}
```
这个函数只是原理展示，真要写上去那肯定比这个复杂。
以及目前 `getAt` 函数行为和 `createArchiveItem` 不一样，我在想要不要把 `getAt` 改成返回 QJsonValue ，错误信息丢给 errHandler

## 删除某一个条目
现在的材料是：
- 路径起点 `rootObject`
- 一个元素位置 `location` 比如我想删掉 `{K"operator",K"archive",K"voices",I(1)}`（K=`key`；I=`Index`）
这样的话删除某一个值就是到达对应的父节点然后执行删除操作
调用 对象：`.remove(key)` 和 数组：`.remove(index)` 方法
那我就需要获取 `{K"operator",K"archive",K"voices"}` 并执行 `.remove(1)` 的操作
看起来很简单不是吗？背后可都是和大肥鏖战出来的基础，核心的递归思想我到现在仍然没有完全搞懂

伪代码设计：
```cpp
//该函数是基础函数，不建议直接对外使用，五个参数谁tm记得住
QJsonValue removeAt(
	const QJsonValue srcValue
	,const JsonPath location
	,Responses* responseCode=nullptr
	, int maxDepth, int depth=0)
{
	如果 depth = maxDepth-1	//也就是到达父对象
		判断 srcValue 的类型
		是对象？
			转成 srcObj
			如果 要删除的项目 存在于 srcObj 中
				删除 path.last().key 键值对
				把 srcObj 送给 replaceAt 并 return
			否则 
				报错 给 responseCode
				状态码是 404 不存在
				return srcValue
		是数组？
			转成 srcArr
			如果下标没有越界，也就说明了存在该元素
				删除 path.last().index
				把 srcArr 送给 replaceAt 并 return
			否则 
				报错 给 responseCode
				状态码是 404 不存在
				return srcValue
	否则//说明还没到地方，不用处理，继续走
		访问 srcValue 的 path.at(depth) 处的值 到 recValue		//这里对怎么访问做了很粗略的简化
			直接传递给下一次 removeAt 并 return
}
```
或者下面的设计
```cpp
QJsonValue removeAt(
	const QJsonValue srcValue
	,const JsonPath location
	,Responses* responseCode=nullptr
	, int maxDepth, int depth=0)
{
	auto valueBottom = srcValue.toObject().valueAt(path.at(depth-1)))//这里就体现了包装成类的好处，语义明确代码还简单
	//之后的和上面一样，如果要展开
	判断 valueBottom 的类型
	是对象？
		转成 srcObj
		如果 要删除的项目 存在于 srcObj 中
			删除 path.last().key 键值对
			把 srcObj 送给 replaceAt 并 return
		否则 
			报错 给 responseCode
			状态码是 404 不存在
			return srcValue
	是数组？
		转成 srcArr
		如果下标没有越界，也就说明了存在该元素
			删除 path.last().index
			把 srcArr 送给 replaceAt 并 return
		否则 
			报错 给 responseCode
			状态码是 404 不存在
			return srcValue
}

```

## UI 设计
大致和这个图片展示的一样
![手写程序结构](/home/nozmot/projects/QT-projects/XG-OperatorEditor/DesignMaterials/handWritingProjectStructure.png)
这里用控件设计器简单做一做
发现表单布局空间很适合我目前的主编辑区域布局
![就是这个](/home/nozmot/图片/屏幕截图/截图_26-12-03_1.png)



## 自动建树
### 直接遍历建树

要明确，建树需要使用 `item` ，并使用 `setData()` 函数来指定每一个 item 应该存储的数据
首先从一个最简单的建树开始
咱看看到现在我有哪些材料
我有
一个根 Json 对象 `rootObj`
一个路径表 `pathSheet`
对应的路径 `path`
一个模型 `dataModel`
模型自带的初始不可见根节点 `.invisibleRoot()`
为了简单，假设我现在不需要操心处理路径到底是字符串还是数组下标
我要建立的是路径树，所以一切标量不应该放进树中
如果碰见数组，我在访问其中的每个元素时应该使用 title 当作 item 标题

咱先把目录建立好，至于通过视图选择到对应的数据暂时先不考虑
```cpp
// 输入 父节点& parentItem | const Json值& jsonValue | 下标 按值传递 i =0
makeTreeView(){
	如果 深度超限
		直接返回
	如果 jsonValue 是 对象
		遍历其中所有 键值对
			如果 键 是 "_meta"
				跳过
/*			先不做这些
			否则 如果 键 与 表中条目 匹配
					将 查询出来的翻译 在 parentItem（直系父亲）上 创建节点
				(否则) 
					直接使用 当前键 在 parentItem 上 创建节点
*/
			直接使用 当前键 在 parentItem 上 创建节点
			进入 下一次递归
			调用 makeTreeView();
	如果 jsonValue 是 数组
		下标 i 归零
		遍历其中所有 元素 使用 i 表示 下标
			如果 元素i 是 对象
				查询是否包含 "title"
					有 使用 标题文本 在 parentItem 上 创建节点
					无 使用 下标 i 在 parentItem 上 创建节点
			如果 元素i 是 数组
				同本分支
			如果 元素i 是 标量
				同标量分支
			调用 makeTreeView();
	如果 jsonValue 是 标量
		直接跳过（什么也不做）
}
```
### 通过路径表建立索引树
已知 MVC 中有一个角色机制，就是为了保证数据和视图分离
每一个 item 都有 `.data` 和 `.setData` 两个函数，具体原型如下
```cpp
QVariant QStandardItem::data(int role=Qt::UserRole + 1)
void QStandardItem::setData(QVariant data, int role=Qt::UserRole + 1)
```
分别是：用什么身份取得对应的数据 和 将什么数据存入条目中的什么身份中
我们的材料是：
- 一张路径表，其中记录了所有容器的路径
- 模型自带的初始不可见根节点，作为起始点
- 层级深度

伪代码设计：
```cpp
输入 (QStandardItem* parentItem
	,const QList<QStringList>& pathSheet
	,int depth = 1
	)
{
	遍历 pathSheet 中的所有 path
		如果 depth != path.size()
			continue;
		创建 childItem 
		将 path 以 pathRole 写入 item
		进行下一次调用，输入 (childItem, pathSheet, depth+1)
		把 item 挂在 parentItem 上
}
```
这样的设计好看还容易理解，但是有个最大的问题：

> 就是每次都得重新遍历一遍整个表，最后行为正不正常全看表有没有好好建




## 废弃的伪代码设计

### 草稿：路径访问
假设我们要访问 /operator/name/cn.str 
*(".xxx"后缀指代类型，不由调用者确定，我写在这只是告诉我自己是这个种类而已)*
下面是伪代码
```cpp
//调用的时候传入 
//( rootValue , 一串存着一条 PathNode 的路径 path, receiverJsonValue, 列表大小, ！不要传 depth！ )
//时刻注意，递归的关注点是本层 n 和下一层 n+1 或 n-1
//传递参数的时候确实把整条链给传进去了，但是函数本身不需要也不应该关注整棵树

//函数还有一些保护机制没做好，~~还得加上 QJsonArray 支持~~ 加上了，原理上已经能访问任意路径下的资源了
struct PathNode                                             // segment 这个单词我比较陌生，改成 Node
{
public:
    enum class PathType{
        key,                                                // 键，字符串
        index,                                              // 数组下标，数字
    };
    PathType type = PathType::key;                                       // 判断类型
    QString key; 
    int index = -1;

    static PathNode fromKey(const QString setKey);
    static PathNode fromIndex(const int setIndex);
};

using JsonPath = QList<PathNode>

bool getAt(const QJsonValue& srcValue
			, JsonPath& location
			, QJsonValue& receiver
			, const int maxDepth = location.size()
			// 任意给定原则：路径深度在没确定前是任意的，但是一旦给了，在一定条件下就不能再变
			// 尴尬的是，C++的默认值不让用参数列表里的变量，所以这里的默认值只能手动传进去了
			, int depth=0
			, QString* err = nullptr)
{
//headAt 是一个先锋函数，在拉取对应资源之前先问问在不在
	if( headAt(location) ){
		404 NOT FOUND！Json
		if(err){
			把错误信息报给err
		}
	}
	if( depth > maxDepth){
		出事了！因为一些意外原因走得太深了，需要查一下
		if(err){
			把错误信息报给err
		}
	}
	//你说……这块遍历用 switch-case 能不能挤出一点性能
	如果 srcValue 是 QJsonObject
		转化 srcValue 为 QJsonObject 到 srcObj
		令 recValue = srcObj.value(location.at(depth).key())	// rec == recurse v.递归
		调用 getAt( recValue, [depth+1 或 ++depth] )
		
	否则 如果 srcValue 是 QJsonArray
		转化 srcValue 为 QJsonArray 到 srcArr
		令 recValue = srcArr.at(location.at(depth).index())
		调用 getAt( recValue, depth+1 )
	否则
		根据 srcValue.type() 
			QJsonValue::String:
			QJsonValue::Double:
			//.....
				丢给 receiver ，解析？之后再说
			都不匹配？
				返回 false
				if(!err){
					把错误信息报给err
				}
		返回 true
	return true;
}
//目前这个函数还只能是 headAt，~~还没有把读到的值带出来~~ 现在带出来了
//headAt 函数也行，写个不是坏事。 用 "head" 是参考了 HTTP 的 HEAD 方法
```
