#include "authorization.h"

Role parseRole(const QString &roleStr)
{
    //игнорируем регистр
    QString roleLower = roleStr.trimmed().toLower();

    //определение роли
    if (roleLower == "guest"){
        return Role::Guest;
    } else if (roleLower == "regularuser") {
        return Role::RegularUser;
    } else if (roleLower == "moderator") {
        return Role::Moderator;
    } else if (roleLower == "editor") {
        return Role::Editor;
    } else if (roleLower == "manager") {
        return Role::Manager;
    } else if (roleLower == "superuser") {
        return Role::SuperUser;
    } else if (roleLower == "admin") {
        return Role::Admin;
    } else {
        return Role::Guest; //если роль не распознана => гость
    }
}

//конструктор UserManager (вызывает loadUsers() для заполнения map users)
UserManager::UserManager(const QString& fN) : fileName(fN)
{
    loadUsers();
}

//добавление пользователя
bool UserManager::addUser(const User &user)
{
    if (users.contains(user.getLogin())) {
        qWarning() << "Пользователь с таким логином уже существует:" << user.getLogin();
        showError("Пользователь с таким логином уже существует!");
        return false;
    }

    users.insert(user.getLogin(), user);
    if (!saveUsers()) {
        qWarning() << "Не удалось сохранить данные после добавления пользователя";
        showError("Не удалось сохранить данные после добавления пользователя!");
        return false;
    }
    return true;
}

//редактирование пользователя
bool UserManager::editUser(const QString &log, const User &updatedUser)
{
    if (!users.contains(log)) {
        qWarning() << "Пользователь не найден:" << log;
        showError("Пользователь не найден!");
        return false;
    }

    //если изменился логин => проверить отсутствие конфликта
    if (log != updatedUser.getLogin() && users.contains(updatedUser.getLogin())) {
        qWarning() << "Новый логин уже существует:" << updatedUser.getLogin();
        showError("Новый логин уже существует!");
        return false;
    }

    //если логин изменился => удаляем старый ключ и вставляем новый
    if (log != updatedUser.getLogin()) {
        users.remove(log);
        users.insert(updatedUser.getLogin(), updatedUser);
    } else {
        users[log] = updatedUser;
    }

    //сохранение пользователей
    if (!saveUsers()) {
        qWarning() << "Не удалось сохранить данные после редактирования пользователя";
        showError("Не удалось сохранить данные после редактирования пользователя!");
        return false;
    }
    return true;
}

//удаления пользователя
bool UserManager::removeUser(const QString &log)
{
    if (users.find(log) == users.end()) {
        qWarning() << "Пользователь не найден:" << log;
        showError("Пользователь не найден!");
        return false;
    }

    users.remove(log);
    if (!saveUsers()) {
        qWarning() << "Не удалось сохранить данные после удаления пользователя";
        showError("Не удалось сохранить данные после удаления пользователя!");
        return false;
    }
    return true;
}

//чтение файла -> заполнение таблицы users
bool UserManager::loadUsers()
{
    users.clear();
    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning("Не удалось открыть файл с пользователями: %s", qPrintable(file.errorString()));
        showError("Не удалось открыть файл с пользователями!");
        return false;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        //построчно
        QString line = in.readLine();
        if (line.trimmed().isEmpty()) continue;
        //читаем через запятую
        QStringList tokens = line.split(",");
        if (tokens.size() != 3) {
            qWarning("Неправильный формат строки: %s", qPrintable(line));
            showError("Неправильный формат строки!");
            continue;
        }
        QString login = tokens.at(0).trimmed();
        QString passwordHash = tokens.at(1).trimmed();
        QString roleStr = tokens.at(2).trimmed();
        Role role = parseRole(roleStr);

        //создаем user с хешированным паролем
        User user(login, passwordHash, role, true);
        users.insert(login, user);
    }
    file.close();
    return true;
}

//сохранение пользователей в файл
bool UserManager::saveUsers()
{
    QFile file(fileName);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning("Не удалось открыть файл с пользователями: %s", qPrintable(file.errorString()));
        showError("Не удалось открыть файл с пользователями!");
        return false;
    }

    QTextStream out(&file);
    //каждая строка: login, passwordHash, role
    QMapIterator<QString, User> it(users);
    while (it.hasNext()) {
        it.next();
        const User &user = it.value();
        out << user.getLogin() << ", " << user.getHash() << ", " << user.roleString() << "\n";
    }
    file.close();
    return true;
}

//ошибка (messageBox) при работе с пользователями
void UserManager::showError(const QString &message) {
    QMessageBox msgBox;
    msgBox.setIcon(QMessageBox::Critical); // Устанавливаем иконку ошибки
    msgBox.setText("Ошибка"); // Заголовок окна
    msgBox.setInformativeText(message); // Сообщение об ошибке
    msgBox.setStandardButtons(QMessageBox::Ok); // Кнопка "ОК"
    msgBox.exec(); // Показываем окно
}
