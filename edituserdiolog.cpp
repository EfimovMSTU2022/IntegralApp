#include "edituserdiolog.h"
#include "ui_edituserdiolog.h"

EditUserDiolog::EditUserDiolog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::EditUserDiolog)
{
    ui->setupUi(this);
}

EditUserDiolog::~EditUserDiolog()
{
    delete ui;
}

void EditUserDiolog::on_buttonBox_accepted()
{
    oldLogin = ui->line_oldLogin->text();
    login = ui->line_editLogin->text();
    pswd = ui->line_editPswd->text();
    role = ui->line_editRole->text();
}

