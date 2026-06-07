#include "functionswindow.h"
#include "ui_functionswindow.h"

functionsWindow::functionsWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::functionsWindow)
{
    ui->setupUi(this);
}

functionsWindow::~functionsWindow()
{
    delete ui;
}
