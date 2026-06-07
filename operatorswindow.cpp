#include "operatorswindow.h"
#include "ui_operatorswindow.h"

operatorsWindow::operatorsWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::operatorsWindow)
{
    ui->setupUi(this);
}

operatorsWindow::~operatorsWindow()
{
    delete ui;
}
