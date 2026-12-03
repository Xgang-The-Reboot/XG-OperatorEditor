#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/jsonio.hpp"

QJsonObject createArchiveItem(){
	QJsonObject metaInfo{
	 {"isDisplay",true},
	 {"writingPolicy",int(JsonIO::WritingPolicy::fixed)}
   };
	// 先把上面的解决了
	QJsonObject templateArchiveItem_AK{
	 //其实把这两个的值设置成空也行
	 {"title",QStringLiteral("请输入标题文本")},
	 {"text",QStringLiteral("请输入正文文本")}
   };
	//然后……进行插入，修改原始对象

	templateArchiveItem_AK.insert("_meta",metaInfo);
	return templateArchiveItem_AK;
}
