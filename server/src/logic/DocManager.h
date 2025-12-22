#ifndef DOCMANAGER_H
#define DOCMANAGER_H

#include <QObject>
#include <QJsonArray>
#include <QJsonObject>
#include <QString>

class DocManager : public QObject
{
    Q_OBJECT
public:
    static DocManager& instance();

    QJsonArray getAllDocuments();
    QJsonArray getAuditLog();
    QJsonArray searchDocuments(const QString& text);

    // ВНИМАНИЕ: Здесь теперь передаем объекты запросов или добавляем user
    bool addDocument(const QJsonObject& request);
    bool updateDocument(const QJsonObject& request);
    bool deleteDocument(int id, const QString& user); // Добавили QString& user

    void logAction(const QString& user, const QString& action, const QString& details);

private:
    explicit DocManager(QObject* parent = nullptr);
    DocManager(const DocManager&) = delete;
    DocManager& operator=(const DocManager&) = delete;
};

#endif