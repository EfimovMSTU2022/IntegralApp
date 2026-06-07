#include "logindialog.h"
#include "mainwindow.h"
#include "authorization.h"
#include "user.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    LoginDialog loginDialog;
    UserManager manager("users.txt");
    User currentUser;

    while (true) {
        //открываем диалог авторизации
        if (loginDialog.exec() != QDialog::Accepted) {
            //если диалог закрыт, выходим из цикла
            return 0;
        }

        QString login = loginDialog.getLogin();
        QString pswd = loginDialog.getPswd();
        auto users = manager.getUsers();
        auto it = users.find(login);

        if (it != users.end()) {
            currentUser = it.value();
            if (currentUser.checkPswd(pswd)) {
                // Успешная авторизация
                MainWindow w(nullptr, currentUser);
                if (currentUser.getRole() == Role::Admin) {
                    w.setFixedSize(1394, 415);
                } else if (currentUser.getRole() == Role::SuperUser) {
                    w.setFixedSize(1086, 415);
                } else {
                    w.setFixedSize(615, 415);
                }
                w.show();
                return a.exec(); //запускаем главный цикл приложения
            }
        }

        //если авторизация не удалась, можно показать сообщение об ошибке
        QMessageBox::warning(&loginDialog, "Ошибка авторизации", "Неверный логин или пароль. Пожалуйста, попробуйте снова.");
    }

    return 0;
}
