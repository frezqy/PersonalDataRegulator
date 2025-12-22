#include "DocManager.h"
#include "../database/DbManager.h"
#include "../database/QueryLoader.h"
#include "../utils/Logger.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDate>
#include <QDateTime>

DocManager& DocManager::instance()
{
    static DocManager instance;
    return instance;
}

DocManager::DocManager(QObject* parent) : QObject(parent) {}

// --- ПОЛУЧЕНИЕ ВСЕХ ДОКУМЕНТОВ ---
QJsonArray DocManager::getAllDocuments()
{
    QJsonArray docList;
    QSqlDatabase db = DbManager::instance().getDb();
    
    if (!db.isOpen()) {
        Logger::error("DocManager: БД недоступна");
        return docList;
    }

    QString sql = QueryLoader::instance().getQuery("get_all_docs");
    if (sql.isEmpty()) return docList;

    QSqlQuery query(db);
    if (!query.exec(sql)) {
        Logger::error("SQL Error (get_all_docs): " + query.lastError().text());
        return docList;
    }

    while (query.next()) {
        QJsonObject doc;
        doc["id"] = query.value("id").toInt();
        doc["number"] = query.value("doc_number").toString();
        doc["title"] = query.value("title").toString();
        doc["category"] = query.value("category").toString();
        doc["date"] = query.value("publication_date").toString();
        doc["status"] = query.value("status").toString();
        docList.append(doc);
    }
    return docList;
}

// --- ДОБАВЛЕНИЕ ДОКУМЕНТА (ИСПРАВЛЕНО) ---
bool DocManager::addDocument(const QJsonObject& request)
{
    QSqlDatabase db = DbManager::instance().getDb();
    if (!db.isOpen()) return false;

    // Извлекаем данные из вложенного объекта "doc"
    QJsonObject data = request["doc"].toObject();
    QString user = request["user"].toString();

    QString sql = QueryLoader::instance().getQuery("insert_doc");
    if (sql.isEmpty()) return false;

    QSqlQuery query(db);
    query.prepare(sql);

    // Привязываем данные (Binding) - ключи должны совпадать с вашим SQL файлом
    query.bindValue(":num",    data["number"].toString());
    query.bindValue(":title",  data["title"].toString());
    query.bindValue(":cat",    data["category"].toString());
    query.bindValue(":date",   data["date"].toString());
    query.bindValue(":status", data["status"].toString());

    if (!query.exec()) {
        Logger::error("Ошибка добавления (SQL): " + query.lastError().text());
        return false;
    }

    // Автоматическая запись в аудит
    logAction(user, "ДОБАВЛЕНИЕ", "Добавлен акт №" + data["number"].toString());
    
    Logger::info("Документ успешно добавлен: " + data["number"].toString());
    return true;
}

// --- ОБНОВЛЕНИЕ ДОКУМЕНТА (ИСПРАВЛЕНО) ---
bool DocManager::updateDocument(const QJsonObject& request)
{
    QSqlDatabase db = DbManager::instance().getDb();
    if (!db.isOpen()) return false;

    QJsonObject data = request["doc"].toObject();
    QString user = request["user"].toString();

    QString sql = QueryLoader::instance().getQuery("update_doc");
    if (sql.isEmpty()) return false;

    QSqlQuery query(db);
    query.prepare(sql);

    query.bindValue(":id",     data["id"].toInt());
    query.bindValue(":num",    data["number"].toString());
    query.bindValue(":title",  data["title"].toString());
    query.bindValue(":cat",    data["category"].toString());
    query.bindValue(":date",   data["date"].toString());
    query.bindValue(":status", data["status"].toString());

    if (!query.exec()) {
        Logger::error("Ошибка обновления (SQL): " + query.lastError().text());
        return false;
    }

    logAction(user, "ИЗМЕНЕНИЕ", "Обновлены данные акта ID=" + QString::number(data["id"].toInt()));
    return true;
}

// --- УДАЛЕНИЕ ДОКУМЕНТА ---
bool DocManager::deleteDocument(int id, const QString& user)
{
    QSqlDatabase db = DbManager::instance().getDb();
    if (!db.isOpen()) return false;

    QString sql = QueryLoader::instance().getQuery("delete_doc");
    QSqlQuery query(db);
    query.prepare(sql);
    query.bindValue(":id", id);

if (!query.exec()) {
        Logger::error("Ошибка удаления ID=" + QString::number(id) + ": " + query.lastError().text());
        return false;
    }

    logAction(user, "УДАЛЕНИЕ", "Удален акт ID=" + QString::number(id));
    return true;
}

// --- ПОИСК ДОКУМЕНТОВ ---
QJsonArray DocManager::searchDocuments(const QString& text)
{
    QJsonArray docList;
    QSqlDatabase db = DbManager::instance().getDb();
    
    QString sql = QueryLoader::instance().getQuery("search_docs");
    QSqlQuery query(db);
    query.prepare(sql);
    query.bindValue(":query", "%" + text + "%"); // Добавляем маски для поиска

    if (query.exec()) {
        while (query.next()) {
            QJsonObject doc;
            doc["id"] = query.value("id").toInt();
            doc["number"] = query.value("doc_number").toString();
            doc["title"] = query.value("title").toString();
            doc["category"] = query.value("category").toString();
            doc["date"] = query.value("publication_date").toString();
            doc["status"] = query.value("status").toString();
            docList.append(doc);
        }
    }
    return docList;
}

// --- ЖУРНАЛ АУДИТА ---
QJsonArray DocManager::getAuditLog()
{
    QJsonArray logList;
    QSqlDatabase db = DbManager::instance().getDb();
    QString sql = QueryLoader::instance().getQuery("get_audit_log");
    
    QSqlQuery query(db);
    if (query.exec(sql)) {
        while (query.next()) {
            QJsonObject entry;
            entry["timestamp"] = query.value("created_at").toDateTime().toString("dd.MM.yyyy HH:mm:ss");
            entry["user"] = query.value("user_login").toString();
            entry["action"] = query.value("action").toString();
            entry["details"] = query.value("details").toString();
            logList.append(entry);
        }
    }
    return logList;
}

// --- ЗАПИСЬ В АУДИТ ---
void DocManager::logAction(const QString& user, const QString& action, const QString& details)
{
    QSqlDatabase db = DbManager::instance().getDb();
    QString sql = QueryLoader::instance().getQuery("add_audit");
    
    QSqlQuery query(db);
    query.prepare(sql);
    query.bindValue(":user", user.isEmpty() ? "system" : user);
    query.bindValue(":action", action);
    query.bindValue(":details", details);
    
    if (!query.exec()) {
        Logger::error("Audit Log Error: " + query.lastError().text());
    }
}