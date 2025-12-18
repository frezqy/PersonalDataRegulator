#include "PasswordHasher.h"

QString PasswordHasher::hashPassword(const QString& password)
{
    // Используем алгоритм SHA-256 (стандарт индустрии)
    QByteArray bytes = password.toUtf8();
    QByteArray hashedBytes = QCryptographicHash::hash(bytes, QCryptographicHash::Sha256);
    
    // Возвращаем в виде HEX-строки (читаемый вид)
    return QString(hashedBytes.toHex());
}

bool PasswordHasher::verify(const QString& password, const QString& hash)
{
    // Хешируем введенный пароль и сравниваем с тем, что в БД
    QString newHash = hashPassword(password);
    return newHash == hash;
}