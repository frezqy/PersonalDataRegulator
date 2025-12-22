#include "QueryLoader.h"
#include "../utils/Logger.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QFileInfo>

QueryLoader& QueryLoader::instance() {
    static QueryLoader instance;
    return instance;
}

void QueryLoader::init(const QString& resourcePath) {
    // Важно: для ресурсов путь должен начинаться с ":/"
    QDir dir(resourcePath); 
    
    if (!dir.exists()) {
        Logger::error("QueryLoader: Ресурсы SQL не найдены! Путь: " + resourcePath);
        return;
    }

    // Загружаем все файлы из указанного пути ресурсов
    // Мы убираем фильтр *.sql, так как в алиасах .sql может не быть
    QStringList files = dir.entryList(QDir::Files);

    m_queries.clear(); // Очищаем старые запросы перед загрузкой

    for (const QString& filename : files) {
        // Формируем полный путь к ресурсу, например ":/auth_user"
        QString fullPath = resourcePath + (resourcePath.endsWith("/") ? "" : "/") + filename;
        QFile file(fullPath);
        
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            QString sql = in.readAll().trimmed();
            
            // Ключом будет имя алиаса (например, "auth_user")
            // Если в алиасе есть .sql, baseName() его уберет
            QString queryName = QFileInfo(filename).baseName();
            
            m_queries.insert(queryName, sql);
            Logger::info("Загружен SQL запрос из ресурсов: " + queryName);
        } else {
            Logger::warning("Не удалось прочитать ресурс: " + fullPath);
        }
    }

    // Выводим итоговое количество для контроля в логах
    Logger::info("Загрузчик SQL-запросов инициализирован. Всего загружено: " + 
                 QString::number(m_queries.size()) + " запросов.");
}

QString QueryLoader::getQuery(const QString& queryName) const {
    if (!m_queries.contains(queryName)) {
        Logger::error("CRITICAL: Запрос не найден в ресурсах: " + queryName);
        return QString();
    }
    return m_queries.value(queryName);
}