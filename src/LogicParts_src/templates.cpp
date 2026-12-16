#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/jsonio.hpp"

// 我知道可以直接 return 一个对象，但是那样不太好读，所以使用创建变量操作再统一返回的方式
// 这些函数需要依赖 templateConstPath_*.hpp 文件中的固定路径配合和实现稳定的效果

QJsonObject templates_AK::createGeneralObj(){
	
	QJsonObject templateGeneralObj_AK{
	 {"title",QStringLiteral("请输入标题文本")},
	 {"text",QStringLiteral("请输入正文文本")}
   };
	return templateGeneralObj_AK;
}

QJsonObject templates_AK::createPromotionObj()
	{
	 QJsonObject templatePromotionObj_AK
	 {
		{"title", "请输入晋升项目标题"}, 
		{"text", "请输入晋升效果说明"}
	 };
	 
	 QJsonArray materialsArr_AK;                               // 造一个空数组
	 materialsArr_AK.append(createPromotionNeedObj());
	 
	 templatePromotionObj_AK.insert("materials", materialsArr_AK);
	 return templatePromotionObj_AK;
	}

	// 这个函数是上面函数的依赖项之一，也是一个独立的内容
QJsonObject templates_AK::createPromotionNeedObj()
	{
	 QJsonObject templatePromotionNeedObj_AK
	 {
		{"name", "请输入需要的材料"}, 
		{"need", 0}
	};
	return templatePromotionNeedObj_AK;
	}

QJsonObject templates_AK::createOperatorModuleObj()
	{
	 QJsonObject templateOperatorModule_AK
	 {
		{"title", "请输入模组标题"}, 
		{"text", "请输入模组三级效果"}, 
		{"story", "请输入模组故事"}
	};
	return templateOperatorModule_AK;
	}

