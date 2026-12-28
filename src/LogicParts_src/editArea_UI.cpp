#include <climits>
#include <cfloat>
#include <algorithm>

#include <QObject>

#include <QJsonValue>
#include <QJsonArray>
#include <QStringList>

#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QCheckBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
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
	 const  JsonIO::JsonPath& containerPath
   , const QStringList& sortedIndexKeys
   , const QJsonObject& srcObj
   , const JsonIO::Docs& config
   , const QHash<QString, generalSchema::itemProperty>& refDict
   , QWidget* formHost
   , QFormLayout* formLayout
   , const std::function<JsonIO::Responses(const QJsonValue&,const JsonIO::JsonPath&)>& editorFunc
   ){
	   for (const QString& key : sortedIndexKeys){
		
			const auto& itOf_iP = refDict.constFind(key);
			
			QLabel* label = new QLabel(formHost);
			label->setText(UITree::translate(key, refDict));
			label->setAlignment(Qt::AlignLeft);
			
			if (itOf_iP != refDict.constEnd() ){                      // 如果字典中能查到就按照字典中的属性创建控件，否则进入默认回退
				switch (itOf_iP.value().useType){
					case generalSchema::editType::QLineEdit :{
						QLineEdit* lineEdit = new QLineEdit(formHost);
						lineEdit->setText(srcObj.value(key).toString());
						
						QObject::connect(lineEdit, &QLineEdit::textEdited, 
								lineEdit, 
								[containerPath, editorFunc, key](const QString& editedText){
									editorFunc(QJsonValue(editedText), JsonIO::subPath(containerPath, key));
								}
								);

						formLayout->addRow(label, lineEdit);
						break ;
					}
					
					// 留着 QTextEdit 做兼容，防止我又改坏什么东西
					case generalSchema::editType::QTextEdit :
					case generalSchema::editType::QPlainTextEdit :{
						QPlainTextEdit* textEdit = new QPlainTextEdit(formHost);
						textEdit->appendPlainText(srcObj.value(key).toString());
						
						QObject::connect(textEdit, &QPlainTextEdit::textChanged, 
										textEdit,
										[containerPath, editorFunc, key, textEdit](){
											editorFunc(QJsonValue(textEdit->toPlainText()), JsonIO::subPath(containerPath, key));
										}
										);

						formLayout->addRow(label, textEdit);
						break ;
					}
					case generalSchema::editType::QCheckBox :{
						QCheckBox* checkBox = new QCheckBox(formHost);
						if (srcObj.value(key).toBool()){
							checkBox->setCheckState(Qt::CheckState::Checked);
						}else{
							checkBox->setCheckState(Qt::CheckState::Unchecked);
						}
						
						QObject::connect(checkBox, &QCheckBox::clicked, 
											checkBox, 
											[containerPath, editorFunc, key](bool checkState){
												editorFunc(QJsonValue(checkState), JsonIO::subPath(containerPath, key));
											}
										);
						
						formLayout->addRow(label, checkBox);
						break ;
					}
					case generalSchema::editType::QSpinBox :{
						QSpinBox* spinBox = new QSpinBox(formHost);
						spinBox->setMinimum(0);
						// 目前没有什么条目会用到负数，所以直接给你个 0 ，但是最大的话……凯尔希、牢博和牢普的年龄估计用 ULL 是存不下的哦，所以不设置上限了
						// TM的，没人告诉我默认上限是 99 啊？！
						spinBox->setMaximum(INT_MAX);
						spinBox->setValue(srcObj.value(key).toInt());
						
						QObject::connect(spinBox, &QSpinBox::valueChanged, 
											spinBox, 
											[containerPath, editorFunc, key](int newValue){
												editorFunc(QJsonValue(newValue), JsonIO::subPath(containerPath, key));
											}
										);
						
						formLayout->addRow(label, spinBox);
						break ;
					}
					case generalSchema::editType::QDoubleSpinBox :{
						QDoubleSpinBox* dblSpinBox = new QDoubleSpinBox;
						dblSpinBox->setMinimum(0.0);
						dblSpinBox->setMaximum(DBL_MAX);                       // 上面有坑，这里也得防着
						dblSpinBox->setValue(srcObj.value(key).toDouble());
						dblSpinBox->setSingleStep(0.01);
						
						QObject::connect(dblSpinBox, &QDoubleSpinBox::valueChanged, 
											dblSpinBox, 
											[containerPath, editorFunc, key](double newValue){
												editorFunc(QJsonValue(newValue), JsonIO::subPath(containerPath, key));
											}
										);
						
						formLayout->addRow(label, dblSpinBox);
						break ;
					}
					case generalSchema::editType::QComboBox :{
						QComboBox* comboBox = new QComboBox;
      
						const QJsonArray& enumList = config.get(itOf_iP.value().enumLocation).value.toArray();
						for (const auto enumItem : enumList){
							if (enumItem.isString()){
								comboBox->addItem(enumItem.toString());
								continue;
							}
							if (enumItem.isDouble()){
								comboBox->addItem(QStringLiteral("%1").arg(enumItem.toInt()));
								continue;
							}
							// 其他情况不管，因为经过分析，布尔值、容器 都没有合理的解释（至少是目前）放入 QComboBox
						}
						comboBox->setCurrentIndex(srcObj.value(key).toInt());
						
						// 目前情况下，用基于下标的修改就挺好，因为我本来也是用下标表示的原来的值
						QObject::connect(comboBox, &QComboBox::currentIndexChanged, 
											comboBox,
											[containerPath, editorFunc, key](const int nowIdx){
												editorFunc(QJsonValue(nowIdx), JsonIO::subPath(containerPath, key));
											}
										);
						
						formLayout->addRow(label, comboBox);
						break;
					}
					default :{
						delete label;
						break;
					}
				}
			}else{
		// 默认回退情况：
				switch (srcObj.value(key).type()){
					case QJsonValue::String :{                               // 方案解释：字符串但是不清楚多大，默认用大块的 textEdit 兜底
						QPlainTextEdit* textEdit = new QPlainTextEdit(formHost);
						textEdit->appendPlainText(srcObj.value(key).toString());
						
						QObject::connect(textEdit, &QPlainTextEdit::textChanged, 
											textEdit,
											[containerPath, editorFunc, key, textEdit](){
												editorFunc(QJsonValue(textEdit->toPlainText()), JsonIO::subPath(containerPath, key));
												}
											);
						
						formLayout->addRow(label, textEdit);
						break ;
					}
					case QJsonValue::Bool :{
						QCheckBox* checkBox = new QCheckBox(formHost);          // 方案讲解（？！讲解释！？）：布尔值默认用 checkBox 兜底
						if (srcObj.value(key).toBool()){
							checkBox->setCheckState(Qt::CheckState::Checked);
						}else{
							checkBox->setCheckState(Qt::CheckState::Unchecked);
						}
						
						QObject::connect(checkBox, &QCheckBox::clicked, 
											checkBox, 
											[containerPath, editorFunc, key](bool checkState){
												editorFunc(QJsonValue(checkState), JsonIO::subPath(containerPath, key));
											}
										);
						
						formLayout->addRow(label, checkBox);
						break ;
					}
					case QJsonValue::Double :{                               // 方案讲解：QJsonValue::Double 把整型和双精浮点都装进去了，保安全用 DoubleSpinBox
						QDoubleSpinBox* dblSpinBox = new QDoubleSpinBox;
						dblSpinBox->setMinimum(0.0);
						dblSpinBox->setMaximum(DBL_MAX);
						dblSpinBox->setValue(srcObj.value(key).toDouble());
						dblSpinBox->setSingleStep(0.01);
						
						QObject::connect(dblSpinBox, &QDoubleSpinBox::valueChanged, 
											dblSpinBox, 
											[containerPath, editorFunc, key](double newValue){
												editorFunc(QJsonValue(newValue), JsonIO::subPath(containerPath, key));
											}
										);
						
						formLayout->addRow(label, dblSpinBox);
						break ;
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
	}
}

}                                                           // Anoymous END

namespace EditAreaUI{                                       // EditAreaUI BEGIN


	void render(
	 const JsonIO::JsonPath& containerPath,
	 const JsonIO::Docs& doc,
	 const JsonIO::Docs& config,
	 QWidget* formHost, 
	 const std::function<JsonIO::Responses(const QJsonValue&,const JsonIO::JsonPath&)>& editorFunc
   ){
		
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
			form->removeRow(form->rowCount()-1);
		}
		
		const auto& refDict = UITree::dictFor(
			containerPath, config
		  );
		
		const JsonIO::Docs::dataSet requestResult = doc.get(containerPath);
		
		if (requestResult.responseCode != JsonIO::Responses::OK){
			QLabel* errMessage = new QLabel(formHost);
			errMessage->setAlignment(Qt::Alignment(Qt::AlignHCenter));
			errMessage->setText(QCoreApplication::translate("UI", "容器加载失败，错误码 %1 : %2")
								.arg(int(requestResult.responseCode)).arg(JsonIO::response_cast(requestResult.responseCode)));
			form->addRow(errMessage);
			return;
		}
		
		const QJsonValue targetValue = requestResult.value;
		
		// 进行排序
		if (targetValue.isObject()){
			const auto tempObject = targetValue.toObject();
			
			// 直接排序的应该是键
			QStringList sortedKeys;
			auto orderOf = [&refDict](const QString& key){
				const auto& itOf_iP = refDict.constFind(key);
				return itOf_iP != refDict.constEnd() ? itOf_iP.value().order : INT_MAX ;
			};
			
			// 先把原始索引放进去
			for (auto it = tempObject.constBegin();it != tempObject.constEnd();it++){
				if (!JsonIO::isVisible(it.key())){
					continue;
				}
				sortedKeys.append(it.key());
			}
			
			// 然后进行排序主工程
			std::stable_sort(sortedKeys.begin(), sortedKeys.end(),
			[&orderOf](const QString& keyA, const QString& keyB){
				return orderOf(keyA) < orderOf(keyB);
			}
	 );

			creatWidget(containerPath, sortedKeys, tempObject, config, refDict, formHost, form, editorFunc);
		}
	}
	
	void clear(QWidget* formHost){
	QFormLayout* form = qobject_cast<QFormLayout*>(formHost->layout());
	if (!form){
		return ;		                                                // 没安装就退出，没必要清除
	}
	while (form->rowCount()>0){
		form->removeRow(form->rowCount()-1);
		}
	return;
	}

}                                                           // EditAreaUI END

