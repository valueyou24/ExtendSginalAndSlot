#ifndef SOLDIER_H
#define SOLDIER_H


#include <QObject>

class Soldier : public QObject
{
    Q_OBJECT
public:
    explicit Soldier(QObject *parent = nullptr);

signals:

public slots:
    //通常将槽函数添加在slots后面
    //这个slots也可以不写，建议写上
    //public表示这个槽函数即可以在当前类及其子类的成员函数中调用，也可以在类外部的其他函数调用
    void fight();
    void fight(QString s);
    void escape();


};

#endif // SOLDIER_H
