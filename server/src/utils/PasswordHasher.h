#ifndef PASSWORDHASHER_H
#define PASSWORDHASHER_H

#include <QString>
#include <QCryptographicHash>

/**
 * @brief Класс PasswordHasher
 * Отвечает за безопасное хеширование паролей (SHA-256).
 * Используется статический метод, чтобы не создавать экземпляры класса.
 */
class PasswordHasher
{
public:
    // Генерирует хеш для строки пароля
    static QString hashPassword(const QString& password);

    // Проверяет, совпадает ли введенный пароль с сохраненным хешем
    static bool verify(const QString& password, const QString& hash);
};

#endif // PASSWORDHASHER_H