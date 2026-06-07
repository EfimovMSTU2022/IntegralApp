#include "user.h"

User::User(const QString &log, const QString &pswd, Role r) : login(log), role(r)
{
    passwordHash = QString(QCryptographicHash::hash(pswd.toUtf8(), QCryptographicHash::Sha256).toHex());
}

User::User(const QString &log, const QString &pswdHash, Role r, bool alreadyHashed)
    : login(log), passwordHash(pswdHash), role(r)
{
    Q_UNUSED(alreadyHashed);
}

User::User(const User &other)
    : login(other.login), passwordHash(other.passwordHash), role(other.role) {}

User &User::operator=(const User &other)
{
    if (this != &other) { //самоприсваивание
        login = other.login;
        passwordHash = other.passwordHash;
        role = other.role;
    }
    return *this;
}

User::User() : login(""), passwordHash(""), role(Role::Guest) {}

QString User::getLogin() const
{
    return login;
}

QString User::getHash() const
{
    return passwordHash;
}

Role User::getRole()
{
    return role;
}

QString User::roleString() const
{
    switch (role) {
    case Role::Guest:       return "Guest";
    case Role::RegularUser: return "RegularUser";
    case Role::Moderator:   return "Moderator";
    case Role::Editor:      return "Editor";
    case Role::Manager:     return "Manager";
    case Role::SuperUser:   return "SuperUser";
    case Role::Admin:       return "Admin";
    default:                return "Guest";
    }
}

bool User::checkPswd(const QString& password)
{
    QString hash = QString(QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex());
    return hash == passwordHash;
}



