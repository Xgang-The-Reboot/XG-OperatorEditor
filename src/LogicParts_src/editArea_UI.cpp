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

/* NOTE 对于部分控件的默认策略说明
 * CAUTION 注意，是默认策略！特别指定的项目不适用（比如年月日）
 * 
 * QSpinBox && QDoubleSpinBox =================== BEGIN
 * 上下限设置：
 * 目前没有什么条目会用到负数，所以下限统一设置为 0 / 0.0
 * 而上限……欢迎发挥想象力，统一为能存储的最大值！ INT_MAX / DBL_MAX
 * 快快创建属于你的 2147483647 星干员吧！
 * ?!大大!?
 * 
 * 步长设置：
 * QSpinBox 使用默认的 1
 * QDoubleSpinBox 使用 0.01，原因是目前要用到 QDoubleSpinBox 的数据不会出现哪怕个位数的超级大数
 * (啊你说像 阿米娅 融合率超过 20% 的当我没说，自己手动填)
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
   , const QHash<QString, generalSchema::itemProperty>& refDict
   , QWidget* formHost
   , QFormLayout* formLayout
   ){
		const auto& itOf_iP = refDict.constFind(itOf_Object.key());
		
		QLabel* label = new QLabel(formHost);
		label->setText(UITree::translate(itOf_Object.key(), refDict));
		label->setAlignment(Qt::AlignLeft);
		
		if (itOf_iP != refDict.constEnd() ){                      // 如果字典中能查到就按照字典中的属性创建控件，否则进入默认回退
			switch (itOf_iP.value().useType){
				case generalSchema::editType::QLineEdit :{
					QLineEdit* lineEdit = new QLineEdit(formHost);
					lineEdit->setText(itOf_Object.value().toString());
					formLayout->addRow(label, lineEdit);
					return ;
				}
				
				// 留着 QTextEdit 做兼容，防止我又改坏什么东西
				case generalSchema::editType::QTextEdit :
				case generalSchema::editType::QPlainTextEdit :{
					QPlainTextEdit* textEdit = new QPlainTextEdit(formHost);
					textEdit->appendPlainText(itOf_Object.value().toString());
					formLayout->addRow(label, textEdit);
					return ;
				}
				case generalSchema::editType::QCheckBox :{
					QCheckBox* checkBox = new QCheckBox(formHost);
					if (itOf_Object.value().toBool()){
						checkBox->setCheckState(Qt::CheckState::Checked);
					}else{
						checkBox->setCheckState(Qt::CheckState::Unchecked);
					}
					formLayout->addRow(label, checkBox);
					return ;
				}
				case generalSchema::editType::QSpinBox :{
					QSpinBox* spinBox = new QSpinBox(formHost);
					spinBox->setMinimum(0);
					// 目前没有什么条目会用到负数，所以直接给你个 0 ，但是最大的话……凯尔希、牢博和牢普的年龄估计用 ULL 是存不下的哦，所以不设置上限了
					// TM的，没人告诉我默认上限是 99 啊？！
					spinBox->setMaximum(INT_MAX);
					spinBox->setValue(itOf_Object.value().toInt());
					formLayout->addRow(label, spinBox);
					return ;
				}
				case generalSchema::editType::QDoubleSpinBox :{
					QDoubleSpinBox* dblSpinBox = new QDoubleSpinBox;
					dblSpinBox->setMinimum(0.0);
					dblSpinBox->setMaximum(DBL_MAX);                       // 上面有坑，这里也得防着
					dblSpinBox->setValue(itOf_Object.value().toDouble());
					dblSpinBox->setSingleStep(0.01);
					formLayout->addRow(label, dblSpinBox);
					return ;
				}
				default :{
		break;
	// 上面都是干完活就跑，如果没跑，那么一定是遇到了需要默认回退的情况，所以默认是 break 然后接下面
	// BUG 你问为什么没写 QComboBox 因为用到 QComboBox 的都是容器，再写的话会和建树逻辑冲突，也就是出现两个地方改的同一个东西，保守起见，先不管。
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
				dblSpinBox->setSingleStep(0.01);
				formLayout->addRow(label, dblSpinBox);
				return ;
			}
			default :{
		// 其他情况就别创建控件了，要么容器要么啥也没有，同时 QLabel 也别留着，赶紧回收掉
		// 此时 label 还是存在的，但是只是被添加到了表格持有者，而表格持有者是右侧面板，右侧面板的持有者是主窗口
		// 因此如果不删掉的话就会一直留在主窗口里等到主窗口结束再被删掉，有 Qt 父子管理机制之名但未有其实际，和内存泄漏没本质区别，
		// 综合考虑，这个 delete 必须写
				delete label;
	   break;
			}
		}
}

}                                                           // Anoymous END

namespace EditAreaUI{                                       // EditAreaUI BEGIN


	void render(
	 JsonIO::JsonPath containerPath
   , const JsonIO::Docs& doc
   , const JsonIO::Docs& config
   , QWidget* formHost)
	{
		
		QFormLayout* form = qobject_cast<QFormLayout*>(formHost->layout());
		if (!form){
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
			form->removeRow(form->rowCount()-1);                     // 连续删一个直到没有，Qt 没给 QFormLayout 做一键清空功能
		}
		
		const auto& refDict = UITree::dictFor(
			containerPath, config
		  );
		
		const JsonIO::Docs::dataSet requestResult = doc.get(containerPath);
		
		if (requestResult.responseCode != JsonIO::Responses::OK){
			QLabel* errMessage = new QLabel(formHost);
			errMessage->setAlignment(Qt::Alignment(Qt::AlignHCenter));
			errMessage->setText(QStringLiteral("容器加载失败，错误码：%1")
								.arg(int(requestResult.responseCode)));             // 我 IDE 遇见中文的时候语法高亮和自动补全会直接失效，所以换行
			form->addRow(errMessage);
			return;
		}
		
		// BUG 看来是在这里写排序		BEGIN
		const QJsonValue targetValue = requestResult.value;
		if (targetValue.isObject()){
			const auto& tempObject = targetValue.toObject();
		//-------------------------- END
			for (auto it = tempObject.constBegin();it != tempObject.constEnd();it++){
				if (!JsonIO::isVisible(it.key())){
					continue;
				}
				creatWidget(it, refDict, formHost, form);
			}
		}
	}

}                                                           // EditAreaUI END

