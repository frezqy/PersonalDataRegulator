#include "DbManager.h"
#include "../utils/Logger.h"

DbManager& DbManager::instance() {
    static DbManager instance;
    return instance;
}

bool DbManager::connectToDb() {
    m_db = QSqlDatabase::addDatabase("QPSQL");
    
    // Настройки подключения (совпадают с docker-compose и .env)
    m_db.setHostName("localhost");
    m_db.setPort(5432);
    m_db.setDatabaseName("pd_reg_db");
    m_db.setUserName("pd_admin");
    m_db.setPassword("SecureMasterPassword2025!");

    if (!m_db.open()) {
        Logger::error("Ошибка подключения к БД: " + m_db.lastError().text());
        return false;
    }

    Logger::info("Успешное подключение к базе данных PostgreSQL!");
    return true;
}

QSqlDatabase DbManager::getDb() {
    return m_db;
}