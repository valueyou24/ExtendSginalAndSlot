#include "soldier.h"
#include<QDebug>

Soldier::Soldier(QObject *parent)
    : QObject{parent}
{}

void Soldier::fight()
{
    qDebug() << "Fight!";
}

void Soldier::fight(QString s)
{
    //qDebug() << "Fight for " << s;

    //禁用字符串的""输出
    qDebug().noquote() << "Fight for " << s;
}

void Soldier::escape()
{
    qDebug() <<"I'm afraid of death,escape...";
}
