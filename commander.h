#ifndef COMMANDER_H
#define COMMANDER_H
#include <QObject>


class Commander : public QObject//继承自QObject
{
    Q_OBJECT//满足Q_OBJECT宏
public:
    explicit Commander(QObject *parent = nullptr);

signals:
    //1.信号只需要声明，不需要实现
    //2.信号的返回值为void
    void go();
    void go(QString s);
    void move();
};

#endif // COMMANDER_H
