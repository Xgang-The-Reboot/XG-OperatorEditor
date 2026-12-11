#pragma once

// 依旧先用 Ui 命名空间包裹
namespace Ui{                                               // Ui BEGIN
	// 先用 空壳 把所有需要干的事情写出来
	enum ItemRoles{
		
	};
	
	void init_Model();
	void init_EditorProperty();
	
	void makeTree();
	
	// 下面这些目前设计是不对外公开的辅助函数
	void get_iP_Hash_From();
}                                                           // Ui END
