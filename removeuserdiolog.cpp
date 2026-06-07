#include "removeuserdiolog.h"
#include "ui_removeuserdiolog.h"

RemoveUserDiolog::RemoveUserDiolog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RemoveUserDiolog)
{
    ui->setupUi(this);
}

RemoveUserDiolog::~RemoveUserDiolog()
{
    delete ui;
}

void RemoveUserDiolog::on_buttonBox_accepted()
{
    login = ui->line_removeLogin->text();
}

