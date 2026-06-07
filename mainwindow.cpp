#include "qcustomplot.h"
#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "methods.h"
#include "parser.h"
#include <algorithm>
#include <QDebug>
#include "adduserdialog.h"
#include "authorization.h"
#include "user.h"
#include "edituserdiolog.h"
#include "removeuserdiolog.h"
#include <stdexcept>


MainWindow::MainWindow(QWidget *parent, const User& currentUser)
    : QMainWindow(parent), ui(new Ui::MainWindow), user(currentUser)
{
    ui->setupUi(this);
    //скрываем виджет с графиком
    ui->widget->hide();
    ui->gridLayoutWidget->hide();
    //скрываем кнопки админа
    ui->btn_addUser->hide();
    ui->btn_editUser->hide();
    ui->btn_removeUser->hide();
    ui->btn_methods->hide();
    //скрываем методы, кроме первого
    ui->radio_LRect->hide();
    ui->radio_RRect->hide();
    ui->radio_CRect->hide();
    ui->radio_Trap->hide();
    ui->radio_Parabol->hide();
    ui->radio_Runge->hide();
    //ввод функции по умолчанию уменьшен
    ui->horizontalLayoutWidget->setFixedSize(600, 50);

    if (user.getRole() == Role::Guest) {
        ui->radio_LRect->show();
    } else if (user.getRole() == Role::RegularUser) {
        ui->radio_LRect->show();
        ui->radio_RRect->show();
    } else if (user.getRole() == Role::Moderator) {
        ui->radio_LRect->show();
        ui->radio_RRect->show();
        ui->radio_CRect->show();
    } else if (user.getRole() == Role::Editor) {
        ui->radio_LRect->show();
        ui->radio_RRect->show();
        ui->radio_CRect->show();
        ui->radio_Trap->show();
    } else if (user.getRole() == Role::Manager) {
        ui->radio_LRect->show();
        ui->radio_RRect->show();
        ui->radio_CRect->show();
        ui->radio_Trap->show();
        ui->radio_Parabol->show();
    } else if (user.getRole() == Role::SuperUser) {
        ui->radio_LRect->show();
        ui->radio_RRect->show();
        ui->radio_CRect->show();
        ui->radio_Trap->show();
        ui->radio_Parabol->show();
        ui->widget->show();
        ui->gridLayoutWidget->show();
        ui->horizontalLayoutWidget->setFixedSize(1070, 50);
    } else if (user.getRole() == Role::Admin) {
        ui->radio_LRect->show();
        ui->radio_RRect->show();
        ui->radio_CRect->show();
        ui->radio_Trap->show();
        ui->radio_Parabol->show();
        ui->widget->show();
        ui->gridLayoutWidget->show();
        ui->btn_addUser->show();
        ui->btn_editUser->show();
        ui->btn_removeUser->show();
        ui->horizontalLayoutWidget->setFixedSize(1070, 50);
    }

    //шаг для построения графика
    h = 0.01;

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btn_equal_clicked()
{
    std::string funk = ui->line_funk->text().toStdString();
    std::string xDown = ui->line_xDown->text().toStdString();
    std::string xUp = ui->line_xUp->text().toStdString();

    if (funk != "" && xDown != "" && xUp != "" && xDown != "") {
        Parser leftLimParser(xDown);
        Parser rightLimParser(xUp);
        double xD;
        double xU;

        try {
            xD = leftLimParser.evaluate(0);
            xU = rightLimParser.evaluate(0);
        } catch (const runtime_error &e) {
            showError("Ошибка ввода пределов интегрирования!");
            ui->line_result->clear();
        }

        qDebug() << 1;

        double result = 1;

        //TODO: курсор ожидания
        QApplication::setOverrideCursor(Qt::BusyCursor);

        //если пределы указаны в обратном порядке (не ошибка для интеграла)
        if (xD > xU) {
            double temp = xD;
            xD = xU;
            xU = temp;
            result = -1;
        }

        QString res;
        if (!validateFunction(funk, xD, xU)) {
            if (isOddFunction(funk, xD, xU)) {
                result = 0;
                res = QString::number(result, 'f', 3);
                ui->line_result->setText(res);
            } else {
                QMessageBox::warning(nullptr, "Ошибка", "Интеграл расходиться или невозможно установить сходимость. "
                                                        "Возможно, функция имеет точки разрыва или не определена на интервале");
            }
        } else {
            //определение выборанного метода, запись результата
            try {
                if (ui->radio_LRect->isChecked()) {
                    result *= solve(funk, xU, xD, 1, ui->epsilonBox->currentIndex());
                    res = QString::number(result);
                    ui->line_result->setText(res);
                } else if (ui->radio_RRect->isChecked()) {
                    result *= solve(funk, xU, xD, 2, ui->epsilonBox->currentIndex());
                    res = QString::number(result);
                    ui->line_result->setText(res);
                } else if (ui->radio_CRect->isChecked()) {
                    result *= solve(funk, xU, xD, 3, ui->epsilonBox->currentIndex());
                    res = QString::number(result);
                    ui->line_result->setText(res);
                } else if (ui->radio_Trap->isChecked()) {
                    result *= solve(funk, xU, xD, 4, ui->epsilonBox->currentIndex());
                    res = QString::number(result);
                    ui->line_result->setText(res);
                } else if (ui->radio_Parabol->isChecked()) {
                    try {
                        result *= solve(funk, xU, xD, 5, ui->epsilonBox->currentIndex());
                        res = QString::number(result);
                        ui->line_result->setText(res);
                    } catch (const runtime_error& e) {
                        showError("Задайте чётное количество разбиений для метода парабол!");
                        ui->line_result->clear();
                    }
                } else if (ui->radio_Runge->isChecked()) {
                    result *= solve(funk, xU, xD, 6, ui->epsilonBox->currentIndex());
                    res = QString::number(result);
                    ui->line_result->setText(res);
                } else {
                    result = 0;
                }
            } catch (const runtime_error& e) {
                showError("Невозможно вычислить значение! Некорректно задана функция!");
                ui->line_result->clear();
            }
        }

        qDebug() << 3;

        //график
        xBegin = xD;
        xEnd = xU;
        N = (xEnd - xBegin) / h;

        //парсер для расчета точек графика
        Parser parser(funk);

        //очистка векторов от старых точек
        x.clear();
        y.clear();

        //очистка от прошлого графика
        ui->widget->clearGraphs();

        try {
            for (int i = 0; i <= N; i++) {
                X = xBegin + i * h;
                x.push_back(X);
                y.push_back(parser.evaluate(X));
            }

            //мин и макс y для размеров системы координат
            auto yMin = min_element(y.begin(), y.end());
            auto yMax = max_element(y.begin(), y.end());

            //определение области видимости графика (размеры системы координат)
            ui->widget->xAxis->setRange(xBegin - 1, xEnd + 1);
            ui->widget->yAxis->setRange(*yMin - 1, *yMax + 1);

            ui->widget->addGraph();
            ui->widget->graph(0)->addData(x,y);

            //закрашиваем область под графиком
            QBrush brush(QColor(156, 207, 255, 128)); //полупрозрачный синий цвет
            ui->widget->graph(0)->setBrush(brush);

            ui->widget->replot();

        } catch (const std::runtime_error &e) {
            showError("Невозможно построить график! Некорректно задана функция!"); // Показываем предупреждение с текстом ошибки
            ui->line_result->clear();
        }
    } else {
        showError("Похоже, что остались незаполненные поля.");
    }
    QApplication::restoreOverrideCursor();
}


void MainWindow::on_btn_clear_clicked()
{
    //очистка от прошлого график
    ui->widget->clearGraphs();
    ui->widget->replot();
    x.clear();
    y.clear();

    ui->line_funk->clear();
    ui->line_xUp->clear();
    ui->line_xDown->clear();
    ui->line_result->clear();
}


void MainWindow::on_btn_operators_clicked()
{
    operators = new operatorsWindow(this);
    operators->show();
}


void MainWindow::on_btn_functions_clicked()
{
    functions = new functionsWindow(this);
    functions->show();
}


void MainWindow::on_btn_methods_clicked()
{
    methods = new methodsWindow(this);
    methods->show();
}


void MainWindow::on_btn_addUser_clicked()
{
    AddUserDialog diolog;
    QString login;
    QString pswd;
    QString strRole;

    if (diolog.exec() == QDialog::Accepted) {
        login = diolog.getLogin();
        pswd = diolog.getPswd();
        strRole = diolog.getRole();
        if (login != "" && pswd != "" && strRole != "") {
            Role role = parseRole(strRole);
            User user(login, pswd, role);
            UserManager manager("users.txt");
            manager.addUser(user);
        } else {
            showError("Заполните все поля!");
        }
    }
}


void MainWindow::on_btn_editUser_clicked()
{
    EditUserDiolog diolog;
    QString oldLogin;
    QString login;
    QString pswd;
    QString strRole;

    if (diolog.exec() == QDialog::Accepted) {
        UserManager manager("users.txt");
        oldLogin = diolog.getOldLogin();
        login = diolog.getLogin();
        pswd = diolog.getPswd();
        strRole = diolog.getRole();
        if (login != "" && pswd != "" && strRole != "" && oldLogin != "") {
            Role role = parseRole(strRole);
            User updatedUser(login, pswd, role);
            manager.editUser(oldLogin, updatedUser);
        } else {
            showError("Заполните все поля!");
        }
    }
}


void MainWindow::on_btn_removeUser_clicked()
{
    RemoveUserDiolog diolog;
    QString login;

    if (diolog.exec() == QDialog::Accepted) {
        UserManager manager("users.txt");
        login = diolog.getLogin();
        if (login != "") {
            manager.removeUser(login);
        } else {
            showError("Заполните все поля!");
        }
    }
}

void MainWindow::showError(const QString &message) {
    QMessageBox msgBox;
    msgBox.setIcon(QMessageBox::Critical); // Устанавливаем иконку ошибки
    msgBox.setText("Ошибка ввода"); // Заголовок окна
    msgBox.setInformativeText(message); // Сообщение об ошибке
    msgBox.setStandardButtons(QMessageBox::Ok); // Кнопка "ОК"
    msgBox.exec(); // Показываем окно
}

