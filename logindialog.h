#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();

    //метод get для получения логина
    QString getLogin() {
        return login;
    }

    //метод get для получения пароля
    QString getPswd() {
        return pswd;
    }

private slots:
    //слот кнопки для принятия диалогового окна
    void on_buttonBox_accepted();

private:
    Ui::LoginDialog *ui;
    QString login;
    QString pswd;
};

#endif // LOGINDIALOG_H
