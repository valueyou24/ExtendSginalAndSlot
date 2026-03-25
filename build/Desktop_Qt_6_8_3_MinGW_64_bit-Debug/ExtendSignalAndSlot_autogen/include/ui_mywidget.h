/********************************************************************************
** Form generated from reading UI file 'mywidget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MYWIDGET_H
#define UI_MYWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MyWidget
{
public:
    QVBoxLayout *verticalLayout;
    QSpacerItem *verticalSpacer1;
    QPushButton *btnAction;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnStart;
    QPushButton *btnStop;
    QSpacerItem *verticalSpacer_2;

    void setupUi(QWidget *MyWidget)
    {
        if (MyWidget->objectName().isEmpty())
            MyWidget->setObjectName("MyWidget");
        MyWidget->resize(602, 447);
        verticalLayout = new QVBoxLayout(MyWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalSpacer1 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer1);

        btnAction = new QPushButton(MyWidget);
        btnAction->setObjectName("btnAction");
        QFont font;
        font.setPointSize(14);
        btnAction->setFont(font);

        verticalLayout->addWidget(btnAction);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        btnStart = new QPushButton(MyWidget);
        btnStart->setObjectName("btnStart");
        btnStart->setFont(font);

        horizontalLayout->addWidget(btnStart);

        btnStop = new QPushButton(MyWidget);
        btnStop->setObjectName("btnStop");
        btnStop->setFont(font);

        horizontalLayout->addWidget(btnStop);


        verticalLayout->addLayout(horizontalLayout);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer_2);


        retranslateUi(MyWidget);

        QMetaObject::connectSlotsByName(MyWidget);
    } // setupUi

    void retranslateUi(QWidget *MyWidget)
    {
        MyWidget->setWindowTitle(QCoreApplication::translate("MyWidget", "MyWidget", nullptr));
        btnAction->setText(QCoreApplication::translate("MyWidget", "\344\277\241\345\217\267\350\277\236\346\216\245\344\277\241\345\217\267", nullptr));
        btnStart->setText(QCoreApplication::translate("MyWidget", "\345\220\257\345\212\250", nullptr));
        btnStop->setText(QCoreApplication::translate("MyWidget", "\345\201\234\346\255\242", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MyWidget: public Ui_MyWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MYWIDGET_H
