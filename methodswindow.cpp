#include "methodswindow.h"
#include "ui_methodswindow.h"

methodsWindow::methodsWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::methodsWindow)
{
    ui->setupUi(this);
}

methodsWindow::~methodsWindow()
{
    delete ui;
}
