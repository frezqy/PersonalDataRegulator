#include "PasswordHasher.h"
#include <QCryptographicHash>

// Метод для хеширования пароля с использованием соли
QString PasswordHasher::hashPassword(const QString& password, const QString& salt) {
    // Склеиваем пароль и секретную соль для защиты от перебора по словарям
    QByteArray data = (password + salt).toUtf8();
    
    // Применяем стандарт индустрии SHA-256
    QByteArray hashed = QCryptographicHash::hash(data, QCryptographicHash::Sha256);
    
    // Возвращаем результат в виде шестнадцатеричной строки
    return QString(hashed.toHex());
}

// Метод для верификации введенного пароля с тем, что хранится в базе
bool PasswordHasher::verify(const QString& password, const QString& storedHash, const QString& salt) {
    // Генерируем хеш для введенного пароля и сравниваем с эталоном из БД
    return hashPassword(password, salt) == storedHash;
}