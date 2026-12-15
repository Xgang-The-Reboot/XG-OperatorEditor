#include <QJsonValue>
#include <QLabel>
#include <QLineEdit>
#include <QFormLayout>

#include "LogicParts/editArea_UI.hpp"

namespace EditAreaUI{                                       // EditAreaUI BEGIN


// 目前这个函数出现部分重大 Bug ，会导致程序崩溃或进入死循环
	void render(JsonIO::JsonPath containerPath, const JsonIO::Docs& doc, QWidget* formHost)
	{
	 
		QFormLayout* form = qobject_cast<QFormLayout*>(formHost->layout());
		if (!form){                                               // 文档中提到如果没安装 layout 就会返回一个空指针
			form = new QFormLayout(formHost);                        // 没安装就给人家装一个
		}
		// 下面的段错误应该查出问题来了，上面的 if 写错成 if(form) 了，到下面的时候 form 是空的
		
		//删除表单视图的所有控件对
		//这块代码会导致程序出现段错误，上网了解得知段错误通常是访问了不该访问的内存地址导致的
		//（比如越界访问（这三行代码的问题很可能是这个）或者对空指针解引用）
		while (form->rowCount()>0){
			form->removeRow(form->rowCount()-1);                     // 连续删一个直到没有
		}
		
		const auto& refDict = UITree::dictFor(containerPath);
		
		const JsonIO::Docs::dataSet requestResult = doc.get(containerPath);
		if (requestResult.responseCode != JsonIO::Responses::OK){
			QLabel* errMessage = new QLabel(formHost);
			errMessage->setAlignment(Qt::Alignment(Qt::AlignHCenter));
			errMessage->setText(QStringLiteral("容器加载失败，错误码：%1").arg(int(requestResult.responseCode)));
		}
		
		const QJsonValue targetValue = requestResult.value;
		if (targetValue.isObject()){
			const auto& tempObject = targetValue.toObject();
			for (auto it = tempObject.constBegin();it != tempObject.constEnd();it++){
				if (!JsonIO::isVisible(it.key())){
					continue;
				}
				
				// 坏事了，字典里没有的东西干脆不创建控件了，更别提什么 auto 自动判断了，不过这不是什么大问题。
				// 比起到处崩溃死循环，这个问题简直人畜无害，不就是字典不够大，不够全，加就是了，就是 dictFor 函数需要简单修一下逻辑
				if (const auto& itOf_iP = refDict.constFind(it.key()); itOf_iP != refDict.constEnd()){
					const auto iP = itOf_iP.value();
					switch (iP.useType){
						case templateSchema::editType::QLineEdit :{
							auto* label = new QLabel(formHost);
							label->setText(UITree::translate(it.key(), refDict));
							label->setAlignment(Qt::AlignLeft);
							auto* lineEdit = new QLineEdit(formHost);
							lineEdit->setText(it.value().toString());
							form->addRow(label, lineEdit);
		  break;
						}
						default :{
		  break;                                                  // 暂时先啥都不干
						}
					}
				}
			}
		}
	}
}                                                           // EditAreaUI END
