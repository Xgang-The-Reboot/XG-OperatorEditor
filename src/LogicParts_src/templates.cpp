#include "LogicParts/templates.hpp"
#include "LogicParts/jsonUtils/jsonio.hpp"


generalSchema::editType generalSchema::editType_cast(const QString& eT_String)
{
	if (eT_String == QStringLiteral("QLineEdit")){
	 return editType::QLineEdit;
   }
	if (eT_String == QStringLiteral("QPlainTextEdit") || eT_String == QStringLiteral("QTextEdit")){
	 return editType::QPlainTextEdit;
   }
	if (eT_String == QStringLiteral("QComboBox")){
	 return editType::QComboBox;
   }
	if (eT_String == QStringLiteral("QCheckBox")){
	 return editType::QCheckBox;
   }
	if (eT_String == QStringLiteral("QSpinBox")){
	 return editType::QSpinBox;
   }
	if (eT_String == QStringLiteral("QDoubleSpinBox")){
	 return editType::QDoubleSpinBox;
   }
	return editType::Auto;
}

// 该函数错误检查机制并不完善
const generalSchema::itemProperty generalSchema::iP_cast(
	const QJsonObject::const_iterator& fromConfig, 
	JsonIO::Responses* responseCode
  ){
	generalSchema::itemProperty result;
	
	result.key = fromConfig.key();                             // key 一定存在，否则参数根本传不来
	if (fromConfig.value().isObject()){
		const auto& v = fromConfig.value().toObject();
		if (v.contains("editType")){
			result.useType = editType_cast(v.value("editType").toString());
		}
		if (v.contains("order")){
			result.order = v.value("order").toInt();
		}
		if (v.contains("translation")){
			result.title = v.value("translation").toString();
		}
		if (v.contains("enum")){
			result.enumLocation = JsonIO::subPath({JsonIO::PathNode::fromKey("enums")}, v.value("enum").toString());
		}
	}else{
		if (responseCode){
			*responseCode = JsonIO::Responses::NotAnObject;
		}
	}
	return result;
}

const JsonIO::JsonPath generalSchema::path_cast(const QJsonArray anchor, JsonIO::Responses* responseCode)
{
	JsonIO::JsonPath result;
	
	if (!anchor.isEmpty()){
		for (const auto& node : anchor){
			if (node.isString()){
				result.append(JsonIO::PathNode::fromKey(node.toString()));
			}else if (node.isDouble()){
				int idx = node.toInt();
				if (idx < 0){
					if (responseCode){
						*responseCode = JsonIO::Responses::BadRequest;
					}
					result.clear();
					return result;
				}
				result.append(JsonIO::PathNode::fromIndex(node.toInt()));
			}else{
		// 出现其他内容可以断定是锚点写错了，报错并清空已搭建的路径
				if (responseCode){
					*responseCode = JsonIO::Responses::BadRequest;
				}
				result.clear();
				return result;
			}
		}
	}else{
		if (responseCode){
			*responseCode = JsonIO::Responses::BadRequest;
		}
		return result;
	}
	if (responseCode){
		*responseCode = JsonIO::Responses::OK;
	}
	return result;
}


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

