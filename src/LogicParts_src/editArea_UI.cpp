#include <climits>
#include <cfloat>

#include <QJsonValue>
#include <QLabel>

#include <QLineEdit>
#include <QPlainTextEdit>
#include <QCheckBox>
#include <QSpinBox>
#include <QDoubleSpinBox>

#include <QWidget>
#include <QFormLayout>

#include "LogicParts/editArea_UI.hpp"

namespace{                                                  // Anoymous BEGIN

// 该函数用于创建控件，是 render 函数的附属函数，首要任务是为其服务
// 该函数将会进行两份重载，根据进入的 容器 是对象还是数组选用不同的函数（学学函数重载）
// 有点不对劲，我今天刚学的函数模板，简单用法就是“将参数类型当作参数”，完成类似的算法（工作）
// 我的需求是：根据 属性表中定义的 *类型* 创建 *不同类型* 的控件
// 
// 但是别后悔太早，先这么干。
// 在实际工程中这种做法也并不羞耻，而且甚至还更灵活了点？
// 因为虽然是干类似的活，但是每个控件都会有一点小差别，比如 textEdit 就是 setText 而 *SpinBox 就是 setValue

/* NOTE 对于部分控件的默认策略说明
 * CAUTION 注意，是默认策略！特别指定的项目不适用（比如年月日）
 * 
 * QSpinBox && QDoubleSpinBox =================== BEGIN
 * 上下限设置：
 * 目前没有什么条目会用到负数，所以下限统一设置为 0 / 0.0
 * 而上限……欢迎发挥想象力，统一为能存储的最大值！ INT_MAX / DBL_MAX
 * 快快创建属于你的 2147483647 星干员吧！
 * ?!大大!?
 * ============================================== END
 * 
 * 性别 ========================================== BEGIN
 * 性别使用的并不是 QComboBox ，而是 QLineEdit 
 * 这是因为我懒，没想好 QComboBox 怎么处理（划掉）为了给大家自由度，
 * 毕竟之前断罪者就出过先例
 * =============================================== END 
 */

	// 参数全部都是直接“穿透”到本函数中的，所以更坐实了该函数依附于 render 函数的本质
	void creatWidget(
	 const QJsonObject::const_iterator& itOf_Object
   , const QHash<QString, templateSchema::itemProperty>& refDict
   , QWidget* formHost
   , QFormLayout* formLayout
   ){
	   // 因为每个表单项目只有右面的控件不同，所以先创建标签，到时候一块给表单加上
		const auto& itOf_iP = refDict.constFind(itOf_Object.key());
		
		QLabel* label = new QLabel(formHost);
		label->setText(UITree::translate(itOf_Object.key(), refDict));
		label->setAlignment(Qt::AlignLeft);
		
		if (itOf_iP != refDict.constEnd() ){                      // 如果字典中能查到就按照字典中的属性创建控件，遇见 Indirect 和默认啥也不干，因为那个地位相当于一个占位符
			switch (itOf_iP.value().useType){
				case templateSchema::editType::QLineEdit :{
					QLineEdit* lineEdit = new QLineEdit(formHost);
					lineEdit->setText(itOf_Object.value().toString());
					formLayout->addRow(label, lineEdit);
					return ;
				}
				case templateSchema::editType::QTextEdit :{
					QPlainTextEdit* textEdit = new QPlainTextEdit(formHost);
					textEdit->appendPlainText(itOf_Object.value().toString());
					formLayout->addRow(label, textEdit);
					return ;
				}
				case templateSchema::editType::QCheckBox :{
					QCheckBox* checkBox = new QCheckBox(formHost);
					if (itOf_Object.value().toBool()){
						checkBox->setCheckState(Qt::CheckState::Checked);     // 能理解为什么要用枚举，因为选中还有半选中状态，三个状态用布尔值扛不住
					}else{
						checkBox->setCheckState(Qt::CheckState::Unchecked);
					}
					formLayout->addRow(label, checkBox);
					return ;
				}
				case templateSchema::editType::QSpinBox :{
					QSpinBox* spinBox = new QSpinBox(formHost);
					spinBox->setMinimum(0);
					// 目前没有什么条目会用到负数，所以直接给你个 0 ，但是最大的话……凯尔希、牢博和牢普的年龄估计用 ULL 是存不下的哦，所以不设置上限了
					// TM的，没人告诉我默认上限是 99 啊，
					spinBox->setMaximum(INT_MAX);
					spinBox->setValue(itOf_Object.value().toInt());
					formLayout->addRow(label, spinBox);
					return ;
				}
				case templateSchema::editType::QDoubleSpinBox :{
					QDoubleSpinBox* dblSpinBox = new QDoubleSpinBox;
					dblSpinBox->setMinimum(0.0);
					dblSpinBox->setMaximum(DBL_MAX);                       // 上面有坑，这里也得防着
					dblSpinBox->setValue(itOf_Object.value().toDouble());
					formLayout->addRow(label, dblSpinBox);
					return ;
				}
				default :{
		break;
	// 上面都是干完活就跑，如果没跑，那么一定是遇到了需要默认回退的情况，所以默认是 break 然后接下面
	// 你问为什么没写 QComboBox 因为用到 QComboBox 的都是容器，再写的话会和建树逻辑冲突，也就是出现两个地方改的同一个东西，保守起见，先不管。
	// 所以这份注释就是告诉自己别忽略了
				}
			}
		}
		// 默认回退情况：
		switch (itOf_Object.value().type()){
			case QJsonValue::String :{                               // 方案解释：字符串但是不清楚多大，默认用大块的 textEdit 兜底
				QPlainTextEdit* textEdit = new QPlainTextEdit(formHost);
				textEdit->appendPlainText(itOf_Object.value().toString());
				formLayout->addRow(label, textEdit);
				return ;
			}
			case QJsonValue::Bool :{
				QCheckBox* checkBox = new QCheckBox(formHost);          // 方案讲解（？！讲解释！？）：布尔值默认用 checkBox 兜底
				if (itOf_Object.value().toBool()){
					checkBox->setCheckState(Qt::CheckState::Checked);
				}else{
					checkBox->setCheckState(Qt::CheckState::Unchecked);
				}
				formLayout->addRow(label, checkBox);
				return ;
			}
			case QJsonValue::Double :{                               // 方案讲解：QJsonValue::Double 把整型和双精浮点都装进去了，保安全用 DoubleSpinBox
				QDoubleSpinBox* dblSpinBox = new QDoubleSpinBox;
				dblSpinBox->setMinimum(0.0);
				dblSpinBox->setMaximum(DBL_MAX);
				dblSpinBox->setValue(itOf_Object.value().toDouble());
				formLayout->addRow(label, dblSpinBox);
				return ;
			}
			default :{
				delete label;
	   break;                                                  // 其他情况就别创建控件了，要么容器要么啥也没有，同时 QLabel 也别留着，赶紧回收掉
			}
		}
}

}                                                           // Anoymous END
namespace EditAreaUI{                                       // EditAreaUI BEGIN


	void render(JsonIO::JsonPath containerPath, const JsonIO::Docs& doc, QWidget* formHost)
	{
	 
		QFormLayout* form = qobject_cast<QFormLayout*>(formHost->layout());
		if (!form){                                               // 文档中提到如果没安装 layout 就会返回一个空指针
			form = new QFormLayout(formHost);                        // 没安装就给人家装一个
		}
		
		// 如果发现 get 到的内容不对劲，就直接清空表单，因为此时不应该显示内容
		if (doc.get(containerPath).responseCode != JsonIO::Responses::OK){
			while (form->rowCount()>0){
				form->removeRow(form->rowCount()-1);
			}
			return;
		}
		
		while (form->rowCount()>0){
			form->removeRow(form->rowCount()-1);                     // 连续删一个直到没有
		}
		
		const auto& refDict = UITree::dictFor(containerPath);
		
		const JsonIO::Docs::dataSet requestResult = doc.get(containerPath);
		if (requestResult.responseCode != JsonIO::Responses::OK){
			QLabel* errMessage = new QLabel(formHost);
			errMessage->setAlignment(Qt::Alignment(Qt::AlignHCenter));
			errMessage->setText(QStringLiteral("容器加载失败，错误码：%1").arg(int(requestResult.responseCode)));
			form->addRow(errMessage);
			return;
		}
		
		const QJsonValue targetValue = requestResult.value;
		if (targetValue.isObject()){
			const auto& tempObject = targetValue.toObject();
			for (auto it = tempObject.constBegin();it != tempObject.constEnd();it++){
				if (!JsonIO::isVisible(it.key())){
					continue;
				}
				creatWidget(it, refDict, formHost, form);
				
				
	// 坏事了，字典里没有的东西干脆不创建控件了，更别提什么 auto 自动判断了，不过这不是什么大问题。
	// 比起到处崩溃死循环，这个问题简直人畜无害，不就是字典不够大，不够全，加就是了，就是 dictFor 函数需要简单修一下逻辑
	// 首先需要思考一下逻辑：
	// 字典中查询不到的字段是不是应该直接拒绝创建控件？答案当然不是
	// 所以我应该*不*进行这次判断，直接进入创建控件阶段，当开始创建控件的时候再检查，检查发现找不到就进入兜底阶段。而不应该是先检查是否有这个字段再进入控件创建阶段
				// if (const auto& itOf_iP = refDict.constFind(it.key()); itOf_iP != refDict.constEnd()){
				// 	const auto iP = itOf_iP.value();
				// 	switch (iP.useType){
				// 		case templateSchema::editType::QLineEdit :{
				// 			auto* label = new QLabel(formHost);
				// 			label->setText(UITree::translate(it.key(), refDict));
				// 			label->setAlignment(Qt::AlignLeft);
				// 			auto* lineEdit = new QLineEdit(formHost);
				// 			lineEdit->setText(it.value().toString());
				// 			form->addRow(label, lineEdit);
		  // break;
				// 		}
				// 		default :{
		  // break;                                                  // 暂时先啥都不干
				// 		}
					}
				}
			}

}                                                           // EditAreaUI END

