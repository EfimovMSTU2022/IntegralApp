#ifndef EDITUSERDIOLOG_H
#define EDITUSERDIOLOG_H

#include <QDialog>

namespace Ui {
class EditUserDiolog;
}

class EditUserDiolog : public QDialog
{
    Q_OBJECT

public:
    explicit EditUserDiolog(QWidget *parent = nullptr);
    ~EditUserDiolog();

    //метод гет для старого логина
    QString getOldLogin() {
        return oldLogin;
    }

    //метод гет для нового логина
    QString getLogin() {
        return login;
    }

    //метод гет для нового пароля
    QString getPswd() {
        return pswd;
    }

    //метод гет для новой роли
    QString getRole() {
        return role;
    }

private slots:
    //слот кнопки принятия диалогового окна
    void on_buttonBox_accepted();

private:
    Ui::EditUserDiolog *ui;
    QString oldLogin;
    QString login;
    QString pswd;
    QString role;
};

#endif // EDITUSERDIOLOG_H
