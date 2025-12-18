#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

class DbManager {
public:
    static DbManager& instance();
    
    // Подключение к БД
    bool connectToDb();
    
    // Получение объекта БД для запросов
    QSqlDatabase getDb();

private:
    DbManager() = default;
    QSqlDatabase m_db;
};

#endif // DBMANAGER_H