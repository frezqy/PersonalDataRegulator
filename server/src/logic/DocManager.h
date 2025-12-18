#ifndef DOCMANAGER_H
#define DOCMANAGER_H

#include <QObject>
#include <QJsonArray>
#include <QJsonObject>

class DocManager : public QObject
{
    Q_OBJECT
public:
    static DocManager& instance();

    // Получить список (уже было)
    QJsonArray getAllDocuments();
    
    // --- НОВЫЙ МЕТОД: Добавить документ ---
    // Возвращает true, если успешно
    bool addDocument(const QJsonObject& docData);
    bool deleteDocument(int id);
    bool updateDocument(const QJsonObject& docData);

    QJsonArray searchDocuments(const QString& text);

private:
    DocManager(QObject* parent = nullptr);
    ~DocManager() = default;
    DocManager(const DocManager&) = delete;
    DocManager& operator=(const DocManager&) = delete;
};

#endif // DOCMANAGER_H