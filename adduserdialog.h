#ifndef ADDUSERDIALOG_H
#define ADDUSERDIALOG_H

#include <QDialog>

namespace Ui {
class AddUserDialog;
}

class AddUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddUserDialog(QWidget *parent = nullptr);
    ~AddUserDialog();

    //метод get для логина пользователя
    QString getLogin() {
        return login;
    }

    //метод get для пароля пользователя
    QString getPswd() {
        return pswd;
    }

    //метод get для роли пользователя
    QString getRole() {
        return role;
    }

private slots:
    //слот кнопки принятия диалогового окна
    void on_buttonBox_accepted();

private:
    Ui::AddUserDialog *ui;
    QString login;
    QString pswd;
    QString role;
};

#endif // ADDUSERDIALOG_H
