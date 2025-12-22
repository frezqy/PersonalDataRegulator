#include "PasswordHasher.h"
#include <QCryptographicHash>

QString PasswordHasher::hashPassword(const QString& password, const QString& salt) {
    // Склеиваем пароль с солью. 
    // Даже если пароль простой, хеш будет уникальным для твоего проекта.
    QByteArray data = (password + salt).toUtf8();
    
    // Вычисляем SHA-256 хеш [cite: 302-305]
    QByteArray hashed = QCryptographicHash::hash(data, QCryptographicHash::Sha256);
    
    // Возвращаем в виде строки из 64 символов (hex)
    return QString(hashed.toHex());
}


bool PasswordHasher::verify(const QString& password, const QString& storedHash, const QString& salt) {
    // Хешируем введенный пароль с той же солью и сравниваем с эталоном
    return hashPassword(password, salt) == storedHash;
}