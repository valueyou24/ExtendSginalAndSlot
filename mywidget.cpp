#include "mywidget.h"
#include "ui_mywidget.h"

MyWidget::MyWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyWidget)
{
    ui->setupUi(this);



//1.信号槽重载时：SIGNAL/SLOT
#if 0
    commander = new Commander(this);
    soldier = new Soldier(this);

    connect(commander,SIGNAL(go()),soldier,SLOT(fight()));
    connect(commander,SIGNAL(go(QString)),soldier,SLOT(fight(QString)));

    //发送信号
    emit commander->go();
    emit commander->go("freedom");
#endif

//2.信号槽重载时，函数指针
#if 0
    commander = new Commander(this);
    soldier = new Soldier(this);

    //connect(commander,&Commander::go,soldier,&Soldier::fight);//信号和槽重载后会产生二义性

    void (Commander::*pGo)() = &Commander::go;//函数指针
    void (Soldier::*pFight)() = &Soldier::fight;
    connect(commander,pGo,soldier,pFight);

    void (Commander::*pGoForFreedom)(QString) = &Commander::go;//函数指针
    void (Soldier::*pFightForFreedom)(QString) = &Soldier::fight;
    connect(commander,pGoForFreedom,soldier,pFightForFreedom);

    commander->go();
    commander->go("Freedom");
#endif

//3.信号槽重载的精简写法
#if 0

    //创建两个类的实例
    commander = new Commander(this);
    soldier = new Soldier(this);

    //建立信号和槽的连接


    //使用类模板QOverload
    connect(commander,QOverload<>::of(&Commander::go),soldier,QOverload<>::of(&Soldier::fight));
    connect(commander,QOverload<QString>::of(&Commander::go),soldier,QOverload<QString>::of(&Soldier::fight));

    //使用函数模板qOverload
    connect(commander,qOverload<>(&Commander::go),soldier,qOverload<>(&Soldier::fight));
    connect(commander,qOverload<QString>(&Commander::go),soldier,qOverload<QString>(&Soldier::fight));

    //发送信号
    emit commander->go();
    emit commander->go("freedom");

#endif

//4.一个信号连接多个槽
#if 0
    commander = new Commander(this);
    soldier = new Soldier(this);
    soldier2 = new Soldier(this);


    //士兵1正常fight
    connect(commander,qOverload<>(&Commander::go),soldier,qOverload<>(&Soldier::fight));

    //士兵2开始escape
    connect(commander,qOverload<>(&Commander::go),soldier,qOverload<>(&Soldier::escape));

    //发送信号
    emit commander->go();
#endif

//5.多个信号连接一个槽
#if 0
    commander = new Commander(this);
    soldier = new Soldier(this);


    connect(commander,qOverload<>(&Commander::go),soldier,qOverload<>(&Soldier::fight));
    connect(commander,qOverload<>(&Commander::move),soldier,qOverload<>(&Soldier::fight));

    //发送信号
    emit commander->go();
    emit commander->move();
#endif

//6.信号连接信号
#if 0
    commander = new Commander(this);
    soldier = new Soldier(this);

    connect(ui->btnAction,&QPushButton::clicked,commander,&Commander::move);
    connect(commander,&Commander::move,soldier,&Soldier::escape);



#endif

//7.断开信号连接
#if 0
    commander = new Commander(this);
    soldier = new Soldier(this);


    //使用函数模板qOverload
    connect(commander,qOverload<>(&Commander::go),soldier,qOverload<>(&Soldier::fight));
    connect(commander,qOverload<QString>(&Commander::go),soldier,qOverload<QString>(&Soldier::fight));

    //发送信号
    emit commander->go();
    commander->disconnect();
    emit commander->go("freedom");

#endif

#if 1
    //8.获取发送信号的对象
    connect(ui->btnStart,&QPushButton::clicked,this,&MyWidget::onBtnsClicked);
    connect(ui->btnStop,&QPushButton::clicked,this,&MyWidget::onBtnsClicked);

#endif
}


MyWidget::~MyWidget()
{
    delete ui;
}

void MyWidget::onBtnsClicked()
{
    //qDebug() << "onBbtnsClicked...";
    QObject* sendObj = sender();//利用sender()返回发送的对象
    QPushButton* button = qobject_cast<QPushButton*>(sendObj);//qobject_cast转换为QPushButton对象
    if(button)
    {
        if(button == ui->btnStart)
        {
            qDebug() <<"clicked Start";
        }
        else
        {
            qDebug() <<"clicked Stop";
        }

    }

}
