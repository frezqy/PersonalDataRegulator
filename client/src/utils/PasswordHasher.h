#ifndef PASSWORDHASHER_H
#define PASSWORDHASHER_H

#include <QString>

class PasswordHasher {
public:

    static QString hashPassword(const QString& password, const QString& salt = "ABs-427-Secret-Salt-2025");


    static bool verify(const QString& password, const QString& storedHash, const QString& salt = "ABs-427-Secret-Salt-2025");
};

#endif // PASSWORDHASHER_H