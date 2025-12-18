#ifndef QUERYLOADER_H
#define QUERYLOADER_H

#include <QString>
#include <QMap>

/**
 * @brief Класс QueryLoader (Singleton)
 * Отвечает за загрузку SQL-запросов из внешних файлов.
 * Это позволяет менять логику БД без перекомпиляции сервера.
 */
class QueryLoader
{
public:
    static QueryLoader& instance();

    // Загрузить все запросы из папки
    void init(const QString& sqlFolderPath);

    // Получить текст запроса по имени файла (без расширения)
    QString getQuery(const QString& queryName) const;

private:
    QueryLoader() = default;
    QMap<QString, QString> m_queries; // Кэш запросов: "имя" -> "SQL текст"
};

#endif // QUERYLOADER_H