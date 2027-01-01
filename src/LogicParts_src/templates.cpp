// SPDX-License-Identifier: GPL-3.0-only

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
