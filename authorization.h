#ifndef AUTHORIZATION_H
#define AUTHORIZATION_H

#include <QFile>
#include <QTextStream>
#include <QMap>
#include "user.h"

//функция для парсинга роли
Role parseRole(const QString& roleStr);

//класс для управления списком пользователей
class UserManager
{
private:
    //имя файла с пользователями
    QString fileName;
    //таблица пользователей (заполняется при чтении файла)
    QMap<QString, User> users;
public:
    //конструктор, принимающий имя файла
    UserManager(const QString& fN);
    //метод возврата таблицы пользователей
    QMap<QString, User> getUsers() {
        return users;
    };
    //метод добавления пользователя
    bool addUser(const User& user);
    //метод редактирования пользователя
    bool editUser(const QString& log, const User& updatedUser);
    //метод удаления пользователя
    bool removeUser(const QString& log);
    //метод загрузки пользователей из файла в таблицу
    bool loadUsers();
    //метод сохранения пользователей (перезапись)
    bool saveUsers();
    //метод вывода ошибки
    void showError(const QString &message);
};

#endif // AUTHORIZATION_H
