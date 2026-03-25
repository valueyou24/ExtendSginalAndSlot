#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include "commander.h"
#include "soldier.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MyWidget;
}
QT_END_NAMESPACE

class MyWidget : public QWidget
{
    Q_OBJECT

public:
    MyWidget(QWidget *parent = nullptr);
    ~MyWidget();

private:
    Ui::MyWidget *ui;

    Commander* commander;
    Soldier* soldier;
    Soldier* soldier2;
public slots:
    void onBtnsClicked();
};
#endif // MYWIDGET_H
