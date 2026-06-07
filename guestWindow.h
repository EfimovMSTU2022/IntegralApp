#ifndef GUESTWINDOW_H
#define GUESTWINDOW_H

#include <QMainWindow>
#include <QVector>
#include "operatorswindow.h"
#include "functionswindow.h"
#include "methodswindow.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class guestWindow;
}
QT_END_NAMESPACE

class guestWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit guestWindow(QWidget *parent = nullptr);
    ~guestWindow();

private slots:
    void on_btn_equal_clicked();

    void on_btn_clear_clicked();

    void on_btn_operators_clicked();

    void on_btn_functions_clicked();

    void on_btn_methods_clicked();

private:
    Ui::guestWindow *ui;
    //указатели на диалоговые окна
    operatorsWindow *operators;
    functionsWindow *functions;
    methodsWindow *methods;
    //переменные для графика
    double xBegin, xEnd, h, X;
    int N;
    QVector<double> x,y;
};
#endif // GUESTWINDOW_H
