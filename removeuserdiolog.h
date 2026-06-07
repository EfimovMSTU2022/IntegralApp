#ifndef REMOVEUSERDIOLOG_H
#define REMOVEUSERDIOLOG_H

#include <QDialog>

namespace Ui {
class RemoveUserDiolog;
}

class RemoveUserDiolog : public QDialog
{
    Q_OBJECT

public:
    explicit RemoveUserDiolog(QWidget *parent = nullptr);
    ~RemoveUserDiolog();

    //метод get для получения логина пользователя
    QString getLogin() {
        return login;
    }

private slots:
    //слот кнопки принятия диалогового окна
    void on_buttonBox_accepted();

private:
    Ui::RemoveUserDiolog *ui;
    QString login;
};

#endif // REMOVEUSERDIOLOG_H
