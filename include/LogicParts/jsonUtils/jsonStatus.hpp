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

enum class GetErrs{
	OK = 200, 
	NotFound = 404,  
	OverRecursed = 101, 
	Unterminited = 111,
  };

} // -----------------------------------------------END

# endif
