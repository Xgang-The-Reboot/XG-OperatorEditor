# ifndef JSONSTATUS_HPP
# define JSONSTATUS_HPP


// 处理Json --------------------------------------BEGIN
namespace JsonIO{
// 显示模式，分别是：不显示，同级显示，放到下一层级
// 在修改了代码之后，至少通过内建模板创建的文件不需要了，但是留着以备不时之需
enum class DisplayMode{
	Hiddeen, 
	Together, 
	ChildNode, 
  };

// 用户的修改权限，分别是：只读，仅可修改&&不许增删，可修改&&可增删结构固定的子条目
// 这些在模板文件中被存储为对应的常量数值 0 1 2, 方便在写代码的时候直接使用
enum class WritingPolicy{
	readOnly,                                                  // 只读是有条件只读，从内建文档创建的模板，声明对象不可修改；但是自己创建的模板就随便
	fixed, 
	extensible, 
  };

enum class Responses{
	Undefined =0,                                               // 尚未定义的默认值
	// 2XX 状态码：通常表示没有异常
	OK = 200,                                                  // 报告长官，没有异常
	// 4XX 状态码：通常表示客户端发来的信息有问题，最多的信息种类
	NotFound = 404,                                            // 没找到内容，正常情况下，这个应该最常见
	Forbbidon = 403,                                           // 访问拒绝
	NotAnObject = 405,                                         // 我自己创造的，因为标准 HTTP 状态码中没有对应或类似的，只能自己造
	KeyIsAlreadyExist = 406,                                   // 对应的键已经存在，本质上也是程序理解这个请求但是出于安全考虑没有这么做，至少逻辑上还是等于访问拒绝
	WrongType = 407, 
	EmptyLocation = 408, 
	Unterminited = 416,                                        // 原型是 HTTP 状态码中的请求范围无效
	OverRecursed = 444,                                        // 密4444达
	// 5XX 状态码：通常表示遇到了程序内部出现问题，一般不会用到这个的，因为真出问题了我连发送这个错误的机会也不一定有
	ExpextedError = 500,                                       // 出现位置错误用这个
	
	GoldenGlow = 0107,                                         // 原型是 HTTP 状态码 的 I'm a teapot ，无意义，纯彩蛋，至于八进制，也不管了
};

} // -----------------------------------------------END

# endif
