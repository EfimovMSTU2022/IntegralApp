#ifndef USER_H
#define USER_H

#include <QString>
#include <QCryptographicHash>

//перечисление ролей
enum class Role {Guest, RegularUser, Moderator, Editor, Manager, SuperUser, Admin};

class User
{
private:
    QString login;
    QString passwordHash;
    Role role;
public:
    //конструктор с паролем в "открытом" виде (хешируется внутри)
    User(const QString& log, const QString& pswd, Role r);
    //доп. конструктор с хешированным паролем (флаг хеширования)
    User(const QString& log, const QString& pswdHash, Role r, bool alreadyHashed);
    //конструктор копирования
    User(const User &other);
    //оператор присваивания
    User& operator=(const User &other);
    //конструктор по умолчанию
    User();

    //метод get для получения логина пользователя
    QString getLogin() const;
    //метод get для полчения хеша пароля пользователя
    QString getHash() const;
    //метод get для получения роли пользователя
    Role getRole();
    //метод парсинга роли пользователя (Role -> string)
    QString roleString() const;
    //метод проверки пароля
    bool checkPswd(const QString& password);
};

#endif // USER_H
