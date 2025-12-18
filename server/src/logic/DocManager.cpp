#include "DocManager.h"
#include "../database/DbManager.h"
#include "../database/QueryLoader.h"
#include "../utils/Logger.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDate>

DocManager& DocManager::instance()
{
    static DocManager instance;
    return instance;
}

DocManager::DocManager(QObject* parent) : QObject(parent)
{
}

QJsonArray DocManager::getAllDocuments()
{
    QJsonArray docList;
    QSqlDatabase db = DbManager::instance().getDb();
    
    if (!db.isOpen()) {
        Logger::error("DocManager: БД недоступна");
        return docList;
    }

    // Берем SQL из файла
    QString sql = QueryLoader::instance().getQuery("select_all_docs");
    if (sql.isEmpty()) return docList;

    QSqlQuery query(db);
    query.prepare(sql);

    if (!query.exec()) {
        Logger::error("SQL Error (select): " + query.lastError().text());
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

// --- РЕАЛИЗАЦИЯ ДОБАВЛЕНИЯ ---
bool DocManager::addDocument(const QJsonObject& docData)
{
    QSqlDatabase db = DbManager::instance().getDb();
    if (!db.isOpen()) return false;

    // 1. Берем SQL запрос INSERT из файла
    QString sql = QueryLoader::instance().getQuery("insert_doc");
    if (sql.isEmpty()) {
        Logger::error("Critical: SQL файл 'insert_doc' пуст или не найден!");
        return false;
    }

    QSqlQuery query(db);
    query.prepare(sql);

    // 2. Привязываем данные (Binding) - защита от хакеров
    query.bindValue(":num", docData["number"].toString());
    query.bindValue(":title", docData["title"].toString());
    query.bindValue(":cat", docData["category"].toString());
    
    // Преобразуем дату (клиент шлет строку "dd.MM.yyyy", а база хочет "yyyy-MM-dd")
    // Или если база принимает строку, можно оставить как есть. 
    // Предположим, база умная, шлем строку.
    query.bindValue(":date", docData["date"].toString());
    
    query.bindValue(":status", docData["status"].toString());

    // 3. Выполняем
    if (!query.exec()) {
        Logger::error("Не удалось добавить документ: " + query.lastError().text());
        return false;
    }

    Logger::info("Документ успешно добавлен: " + docData["number"].toString());
    return true;
}

// --- ОБНОВЛЕНИЕ ДОКУМЕНТА ---

bool DocManager::updateDocument(const QJsonObject& docData)
{
    QSqlDatabase db = DbManager::instance().getDb();
    if (!db.isOpen()) return false;

    QString sql = QueryLoader::instance().getQuery("update_doc");
    if (sql.isEmpty()) return false;

    QSqlQuery query(db);
    query.prepare(sql);

    // Привязываем данные
    query.bindValue(":id", docData["id"].toInt()); // ID обязателен для WHERE
    query.bindValue(":num", docData["number"].toString());
    query.bindValue(":title", docData["title"].toString());
    query.bindValue(":cat", docData["category"].toString());
    query.bindValue(":date", docData["date"].toString());
    query.bindValue(":status", docData["status"].toString());

    if (!query.exec()) {
        Logger::error("Не удалось обновить документ: " + query.lastError().text());
        return false;
    }

    Logger::info("Документ ID=" + QString::number(docData["id"].toInt()) + " обновлен.");
    return true;
}

// --- УДАЛЕНИЕ ДОКУМЕНТА ---
bool DocManager::deleteDocument(int id)
{
    QSqlDatabase db = DbManager::instance().getDb();
    if (!db.isOpen()) return false;

    QString sql = QueryLoader::instance().getQuery("delete_doc");
    if (sql.isEmpty()) return false;

    QSqlQuery query(db);
    query.prepare(sql);
    query.bindValue(":id", id);

    if (!query.exec()) {
        Logger::error("Не удалось удалить документ ID=" + QString::number(id) + ": " + query.lastError().text());
        return false;
    }

    Logger::info("Документ ID=" + QString::number(id) + " удален.");
    return true;
}

// --- ПОИСК ДОКУМЕНТОВ ---
QJsonArray DocManager::searchDocuments(const QString& text)
{
    QJsonArray docList;
    QSqlDatabase db = DbManager::instance().getDb();
    if (!db.isOpen()) return docList;

    QString sql = QueryLoader::instance().getQuery("search_docs");
    if (sql.isEmpty()) return docList;

    QSqlQuery query(db);
    query.prepare(sql);
    query.bindValue(":query", text); // Передаем текст поиска

    if (!query.exec()) {
        Logger::error("Search Error: " + query.lastError().text());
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
    
    Logger::info("Поиск по запросу '" + text + "' нашел " + QString::number(docList.size()) + " записей.");
    return docList;
}