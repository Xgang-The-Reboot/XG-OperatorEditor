#pragma once


#include <QString>

	
// 彩蛋类，只为了在代码中藏彩蛋，相关提交应该在日志中隐藏（正常提交别这样做！！）
class OPERATOR
	{

public:
	inline explicit OPERATOR(const QString& setName,const int setStar )
	{
		name = setName;
		star = setStar;
	}
	
	inline QString getName() const
	{
		return name;
	}
	inline int getStar() const
	{
		return star;
	}
private:
	QString name;
	int star;
};

