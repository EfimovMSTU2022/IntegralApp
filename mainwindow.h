#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include "operatorswindow.h"
#include "functionswindow.h"
#include "methodswindow.h"
#include "user.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    //конструктор главного окна, принимает ссылку на текущего пользователя,
    //т.к. перенастраивает параметры окна по роли пользователя
    MainWindow(QWidget *parent = nullptr, const User& currentUser = User());
    ~MainWindow();

private slots:
    //слот кнопки "=" (вычислить)
    void on_btn_equal_clicked();

    //слот кнопки "clear" (очистка полей ввода)
    void on_btn_clear_clicked();

    //слот кнопки "операции" (справка для ввода математических операций)
    void on_btn_operators_clicked();

    //слот кнопки "функции" (справка для ввода метматических операций)
    void on_btn_functions_clicked();

    //слот кнопки "методы" (справка для используемых методов численного интегрирования)
    void on_btn_methods_clicked();

    //слот кнопки "добавить пользователя"
    void on_btn_addUser_clicked();

    //слот кнопки "редактировать пользователя"
    void on_btn_editUser_clicked();

    //слот кнопки "удалить пользователя"
    void on_btn_removeUser_clicked();

private:
    Ui::MainWindow *ui;
    //указатели на диалоговые окна
    operatorsWindow *operators;
    functionsWindow *functions;
    methodsWindow *methods;
    //переменные для графика
    double xBegin, xEnd, h, X;
    int N;
    QVector<double> x,y;
    //текущий пользователь
    User user;

    void showError(const QString &message);
};

#endif // MAINWINDOW_H
