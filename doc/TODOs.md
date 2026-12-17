# TODO
## 计划
### 图例

- [ ] 处于规划阶段
- [ ] ==正在进行中==
	- [x] 子项目不完全结束
	- [ ] ==父项目也会被标记为正在进行中==
- [x] 完结撒花

### 正式TODOs
- [ ] 前置工作
	- [x] 写一份标准 json 确定文档处理标准
		- [x] 大致标准
		- [x] 机器友好标准
		可以参考酒馆世界书的组织格式
		不能详细，至少最后一个类必须用自己开发的编辑器包进去
	- [x] 确定大致架构，并提前连接可能用到的库
	- [ ] *（可选）把仓库丢到GitHub开源，方便大家跟踪开发状况*
		- [ ] 选择协议：初步选择是 GPL 但是要说明只有代码部分是 GPL（Qt 明确要求使用社区版本 Qt 的代码必须用 (L)GPL 开源）。关于游戏相关二创内容，根据鹰角官方的态度和两个 Wiki （[PRTS](https://prts.wiki) 和 [国际 Wiki 站](https://arknights.wiki.gg)）的做法，可以尝试使用 [CC-BY-NC-SA-4.0 协议](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.en) 进行共享；其中还有我的自设（模板文件中的 纳兹莫特 ），该角色的权利完全属于我，我选择 `CC-BY-NC-SA` 共享
<!-- 为什么一到协议方面就得扯皮好一阵子 -->
		- [ ] 数据脱敏
			- [ ] 和群友的聊天记录是否无痕
			- [ ] 示例模板文件是否增加上去
			- [ ] 代码中写死的绝对路径怎么办（这是我最头疼的）
		- [ ] 撰写 README
	- [x] 确定要实现哪部分逻辑并用头文件的形式保存下来
		- [x] jsonio -- Json读写处理，使用**Qt**的json库
		- [x] jsonPacking -- Json 编辑包装类
		这一项可以为之后进行世界卡导出铺路
	- [ ] 学习相关基本理论
		- [x] Qjson*
		- [x] QFile
		- [x] QSaveFile
		- [x] QHash 查表会用，要不然靠约定只能是脆弱同盟
			- [x] 基本用法：大号字典
			- [x] qHash() 进阶用法：自定义任意类型的键
		- [ ] QDir
		- [ ] Qt 代理
			- [ ] QStyledItemDelegete
			这个代理（控制器）支持个性化，所以大家一般用它
		- [x] QTreeView
			- [x] QStandardItemModel
		- [ ] ==Qt 控件的代码动态添加（之前一直用的是 Qt Designer，现在该对自己负责了）==
			- [ ] ==Qt 控件是有层级的，这个层级是怎么组织的呢？==
			- [ ] 
<!-- 		
NOTICE 删除了 QAbstractItemModel 项目，因为 QStantardItemModel 是基于 QAbstractItemModel 的 -->
		- [ ] Qt Designer
			- [x] 界面
			- [ ] Action 编辑器
			- [ ] 信号/槽编辑器
			- [ ] 动态 UI 加载
- [ ] 开发过程
	- [x] 处理Json类包装问题，这也是之后允许用户添加自定义类/模板的关键，我只需要保证一个声明类
	已经由 Docs 类承担，之后的工作由它进行
	- [x] 保证基本功能正常运行
		- [x] Json文档的IO
			- [x] 硬编码功能验证
			- [x] **Input** 递归只读读取
				- [x] 遍历读取，获取整体结构
				- [x] 目前构造路径的方式太麻烦了，有没有什么法子简化一下路径增删改
				- [x] 指定读取，获取某一条目
				- [x] 基本完成，但是还有错误检查机制需要做。利用好 Json 的键都是字符串的特性
				- [x] 对象树递归
				- [x] 访问路径下面的条目，比如一个档案文本和标题甚至单独把数组拉出来
			- [x] **Output** 递归写入
				- [x] 创建模板条目，为调用 `create*` 系列函数做准备
				- [x] 怎么保存，保存的逻辑该怎么设计
				- [x] 增添某一个值
				- [x] 删除某一个值
			- [x] 或者自成一派叫 `Docs`
	- [ ] *(同步进行)* 完善错误兜底机制
		- [ ] 能不能正确读取（正确读取包括无视错误）
			- [x] 硬编码功能验证
			- [ ] 无视错误
		- [ ] 能不能正常保存（正确保存包括无视错误）
			- [x] 硬编码功能验证
			- [ ] 无视错误
		- [x] 完善报错机制
			- 目前有两个选择，一个是状态码机制，另一个是布尔返回值机制，我现在是两个都有，目前正在侧重于状态码机制
			*已经确定是状态码机制，我后面写其他项目代码代码可能会延续这个风格*
			关键在于怎么守好自己的规矩，这就是写代码的时候需要考虑的事情
			
	- [ ] UI 打磨
		明确：现在有三个管理UI的代码文件对 `xg-operatoreditor.hpp/cpp`、`jsontree_UI.hpp/cpp`、`editArea_UI.hpp/cpp`
		还有一个目前想不到作用的 `editArea.hpp/cpp` 文件对，现在已经删掉
		- [x] 首先把模型建立好，保证树视图能正常显示
			- [x] 关键在于优化寻找孩子的算法，目前的算法是 `O(n^2)` 狗屎级遍历算法，简单暴力但是很费劲，*新设计已采用，临时设计已删除*
			- [x] 进行建模，达成此待办的时候把翻译系统也做好了
			- [x] 进行排序
		- [x] ==然后让右侧编辑区能根据左侧显示的当前项目进行响应==
			- [x] 首先进行报信测试，选择了左侧的索引之后右侧能够显示出内容，显示什么先别管，怎么显示也先别管
			- [ ] ==进行智能响应，其实就是硬编码各种字典(itemProperty/iP)，到这里的时候模板文件进行了一次大型更新，很多东西都要跟着做适配==
				- [x] 先撰写字典，最好一个容器一个字典，默认回退空
				- [ ] ==然后优化字典选取函数 `dictFor` ，按照路径的精准度进行选取/回退==
					- [ ] 主要是处理容器翻译，因为访问到一个容器的时候其翻译在上一层，当然也可以选择在原先的表中再加一项
				- [ ] *(可选)* 想想 QComboBox 类的怎么办，实在不行现在的也可以用
		- [ ] 最后就是文件的写回，*具体设计放在下面*（树视图的自动重建也依赖这部分内容）
			- [ ] →*(同时)*| 编码固定链接
			- [ ] |*(同时)*← 编写新对象创建函数
		
		- [ ] 最最后是一些小改进或者功能更新，比如允许个性化编辑器什么的，到这里必须公开源码，光靠我自己实在太累
		（参考 [notepad--](https://github.com/cxasm/notepad--) 项目，已经看过了，那个也用Qt写的，相当于一个跨平台且不依赖 KDE框架 的 Kate，但现在别看，50多 MiB 的安装包就算只有十分之一是源码那也是很恐怖的量）
		<!-- NOTICE 给 Agent 的提示：如果你需要查看项目链接，请确认用户的宿主机有访问 GitHub 的网络条件，否则你会卡在这里的 -->
		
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
	- [ ] 找喜欢写文字的人做测试（我有这个用户群体），必须听取反馈。程序好不好，我说了不算，我的服务群体说了算
	
- [ ] 后续展望
	- [ ] 提供多文件编辑功能，类似 Kate（现在似乎有这方面的地基了）
	- [ ] 提供更多模板（看 [templateConstPath_ARKNIGHTS.hpp](../include/LogicParts/jsonUtils/templateConstPath_ARKNIGHTS.hpp)）
	- [ ] 加入网络IO（创意工坊说是……这是好主意啊！）
	- [ ] 多语言支持（我预计选择使用 Qt 的 `.qm` 方案）
	↓
	- [ ] 接入群主的剧情演绎器（**特别红线**：禁止WebEngine，我最讨厌浏览器程序了）
	
# TODO 区域中提到的临时设计
## 右侧编辑器响应内容
*先假设我能非常轻松的让代码获取所有需要用到的部件*
**已知：**
刚建好的树如果不设置默认光标位置的话是不会选中任何一个的，这其实是一个好事，意味着我可以制作欢迎界面
**行为链条：**
用户鼠标点击左侧面板 
-> 左侧面板发出带有*当前点击路径索引的条目*
-> 由右侧面板接收
-> 右侧面板根据接收到的路径访问 Json 容器
-> 根据容器中的条目查询*哈希表*中对应条目的控件类型
-> 根据查询到的控件类型来 创建控件 填充信息（比如标签和实际的内容） 插入到 editor_ui 中

很容易就能发现这个过程需要频繁与 UI 和 Doc 进行操作，所以可以选择将 `editor_ui*` 和 `const & editor_Doc` 传进去，分别使用传递指针（Qt 指针语法）和传递引用（现在只读访问的话可以使用 const 引用，之后写写回的话可能会用到非 const 引用），这样可以让 editArea_UI 该干的事情而不必把代码污染到主类
**伪代码设计：**
```cpp
// editArea_UI.cpp
render( const QStandardItem& item, const JsonIO::Docs& doc, const QMainWindow* m_ui ){ // CAUTION 不标准的 slot : 参数过多，仅作功能示意
	// 清空右侧面板的控件，为下一份控件绘制做准备
	const QJsonValue targetContainer = doc.get(item.data(PathRole)); // 拿取容器
	const auto& refDict = UITree::dictFor(item.data(PathRole));		// NOTICE 该函数目前还在 jsonTree.cpp 中被匿名名空间包裹着，既然要用到，暴露出来不是什么问题
	
	//两个容器分支
	if (targetContainer.isObject){
		const auto tempObj = targetContainer.toObject();
		在 m_ui->mainEditorView 中 创建一个 表单 // 在本编辑器中表单应该是：不创建就一直不创建，要创建就只用这一个，原先是放在每一个 case 下面，发现不管怎样都得创建一个表单，所以放这来了
		for (auto it = tempObj.constBegin();it!=tempObj.constEnd();it++){
			if (it.key()==QStringLiteral("_meta")){
				continue;
			}
			
			const auto iP = refDict.constFind(it.key());
			if (iP==refDict.constEnd()){	// 字典中找不到字段
				
			}
			switch (iP.value().useType){
				case QLineEdit :{	// 不标准的代码
					在 表单 左侧部分 新建一个 标签，文本使用 UITree::tranlate(it.key(),refDict);
					在 表单 右侧部分 新建一个 QLineEdit 
					向 QLineEdit 中填充内容（it.value().toString()）
				}
				case QTextEdit :{
					在 表单 左侧部分 新建一个 标签，文本从 哈希表 中获取
					在 表单 右侧部分 新建一个 QTextEdit
					向 QTextEdit 中填充内容（it.value().toString()）
				}
				case /* 其它同理 */:{
				//...
				}
				default :{
					向 表单 中增加一个 defaultWidget(it.value())  // TODO 这个函数目前是一个规划中函数
				}
			}
		}
	}
	if (targetContainer.isArray){	// 在当前情况下，数组中的元素格式是比较固定的
		// 先不对数组进行操作，看看标准对象分支是怎么行为的
		
		// 如果要对数组进行操作，那么要知道：
		// 点击 “内容 -> <标题>” 的条目返回的实际上是一个 Json 对象 的地址，别忘了，它不是一个简单的字符串！
	}
	
	// 一切完事之后
	m_ui->mainEditorView->设置垂直 layout
}
```
## 文件的写回
想的是当用户离开所指的页面时候再写进内存中的对象，当用户使用保存时就会再调用一遍写入并保存，脏标记之后再说。
