#ifndef PASSWORDHASHER_H
#define PASSWORDHASHER_H

#include <QString>

class PasswordHasher {
public:
    // Хеширование пароля с использованием соли
    static QString hashPassword(const QString& password, const QString& salt = "ABs-427-Secret-Salt-2025");

    // Проверка соответствия пароля и хеша
    static bool verify(const QString& password, const QString& storedHash, const QString& salt = "ABs-427-Secret-Salt-2025");
};

#endif // PASSWORDHASHER_H