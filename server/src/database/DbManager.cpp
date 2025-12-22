#include "DbManager.h"
#include "../utils/Logger.h"
#include "../utils/PasswordHasher.h"
#include "QueryLoader.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QSettings>
#include <QCoreApplication>
#include <QDir>

// Реализация паттерна Одиночка (Singleton)
DbManager& DbManager::instance() {
    static DbManager inst;
    return inst;
}

bool DbManager::connectToDb() {
    // 1. Инициализируем настройки из config.ini
    // Путь берется относительно папки запуска сервера
    QString configPath = QCoreApplication::applicationDirPath() + "/config.ini";
    QSettings settings(configPath, QSettings::IniFormat);

    // 2. Настраиваем драйвер PostgreSQL
    m_db = QSqlDatabase::addDatabase("QPSQL");

    // 3. Считываем параметры из раздела [Database]
    // Если параметров нет в файле, используем твои текущие значения как "запасные"
    m_db.setHostName(settings.value("Database/Host", "localhost").toString());
    m_db.setPort(settings.value("Database/Port", 5432).toInt());
    m_db.setDatabaseName(settings.value("Database/DbName", "pd_reg_db").toString());
    m_db.setUserName(settings.value("Database/User", "pd_admin").toString());
    m_db.setPassword(settings.value("Database/Pass", "SecureMasterPassword2025!").toString());

    // 4. Попытка открытия соединения
    if (!m_db.open()) {
        Logger::error("Ошибка подключения к БД: " + m_db.lastError().text());
        return false;
    }

    Logger::info("Успешное подключение к базе данных PostgreSQL (через config.ini)!");

    // 5. АВТО-СОЗДАНИЕ АДМИНА (если база пустая)
    ensureAdminExists();

    return true;
}

void DbManager::ensureAdminExists() {
    // 1. Генерируем правильный хеш прямо сейчас через наш PasswordHasher
    QString adminPassword = "admin";
    QString hashedPwd = PasswordHasher::hashPassword(adminPassword);

    // 2. Проверяем, есть ли админ
    QSqlQuery check;
    check.prepare("SELECT id FROM users WHERE login = 'admin'");
    check.exec();

    if (check.next()) {
        // Если админ есть - обновляем ему хеш, чтобы он совпал с текущей солью
        QSqlQuery update;
        update.prepare("UPDATE users SET password_hash = :hash WHERE login = 'admin'");
        update.bindValue(":hash", hashedPwd);
        if (update.exec()) {
            Logger::info("Пароль администратора принудительно обновлен для синхронизации с солью.");
        }
    } else {
        // Если админа нет - создаем с нуля
        QSqlQuery insert;
        insert.prepare("INSERT INTO users (login, password_hash, full_name, role_id) "
                       "VALUES ('admin', :hash, 'Администратор', 2)");
        insert.bindValue(":hash", hashedPwd);
        if (insert.exec()) {
            Logger::info("Учетная запись администратора успешно создана (логин: admin / пароль: admin)");
        }
    }
}

QSqlDatabase DbManager::getDb() { 
    return m_db; 
}