#include "methods.h"
#include "parser.h"
#include <QDebug>
#include "AdminWindow.h"
#include "./ui_AdminWindow.h"

AdminWindow::AdminWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::AdminWindow)
{
    ui->setupUi(this);
    //попробовать через методы менять свойства (цвет и др.)
    //ui->pushButton_2->setBackgroundRole();

    //шаг для построения графика
    h = 0.01;

}

AdminWindow::~AdminWindow()
{
    delete ui;
}

void AdminWindow::on_btn_equal_clicked()
{
    std::string funk = ui->line_funk->text().toStdString();
    std::string xDown = ui->line_xDown->text().toStdString();
    std::string xUp = ui->line_xUp->text().toStdString();
    std::string intervals = ui->line_intervals->text().toStdString();

    if (funk != "" && xDown != "" && xUp != "" && xDown != "" && intervals != "") {
        Parser leftLimParser(xDown);
        Parser rightLimParser(xUp);

        double xD = leftLimParser.evaluate(1);
        double xU = rightLimParser.evaluate(1);
        size_t interval = stod(intervals);
        double result = 1;

        //если пределы указаны в обратном порядке (не ошибка для интеграла)
        if (xD > xU) {
            double temp = xD;
            xD = xU;
            xU = temp;
            result = -1;
        }

        //определение выборанного метода, запись результата
        if (ui->radio_LRect->isChecked()) {
            result *= methodLeftRectangle(funk, xU, xD, interval);
        } else {
            result = 0;
        }

        QString res = QString::number(result, 'f', 3);
        ui->line_result->setText(res);
    }
}


void AdminWindow::on_btn_clear_clicked()
{
    ui->line_funk->clear();
    ui->line_xUp->clear();
    ui->line_xDown->clear();
    ui->line_intervals->clear();
    ui->line_result->clear();
}


void AdminWindow::on_btn_operators_clicked()
{
    operators = new operatorsWindow(this);
    operators->show();
}


void AdminWindow::on_btn_functions_clicked()
{
    functions = new functionsWindow(this);
    functions->show();
}


void AdminWindow::on_btn_methods_clicked()
{
    methods = new methodsWindow(this);
    methods->show();
}

