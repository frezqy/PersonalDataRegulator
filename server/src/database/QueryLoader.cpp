#include "QueryLoader.h"
#include "../utils/Logger.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QDebug>

QueryLoader& QueryLoader::instance()
{
    static QueryLoader instance;
    return instance;
}

void QueryLoader::init(const QString& sqlFolderPath)
{
    QDir dir(sqlFolderPath);
    if (!dir.exists()) {
        Logger::error("QueryLoader: Папка с SQL не найдена! Путь: " + sqlFolderPath);
        return;
    }

    // Ищем все файлы .sql в папке
    QStringList filters;
    filters << "*.sql";
    QStringList files = dir.entryList(filters, QDir::Files);

    for (const QString& filename : files) {
        QFile file(dir.filePath(filename));
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            QString sql = in.readAll();
            
            // Имя запроса = имя файла без .sql (например, "select_all_docs")
            QString queryName = QFileInfo(filename).baseName();
            
            // Сохраняем в карту
            m_queries.insert(queryName, sql.trimmed());
            Logger::info("Загружен SQL запрос: " + queryName);
        } else {
            Logger::warning("Не удалось прочитать файл: " + filename);
        }
    }
}

QString QueryLoader::getQuery(const QString& queryName) const
{
    if (!m_queries.contains(queryName)) {
        Logger::error("CRITICAL: Запрос не найден: " + queryName);
        return QString();
    }
    return m_queries.value(queryName);
}