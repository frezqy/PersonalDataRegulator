#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QSqlDatabase>

class DbManager {
public:
    static DbManager& instance();
    bool connectToDb();
    QSqlDatabase getDb();

private:
    DbManager() = default;
    ~DbManager() = default;

    QSqlDatabase m_db;

    void ensureAdminExists(); 
};

#endif 