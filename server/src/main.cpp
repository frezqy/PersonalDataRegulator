#include <QCoreApplication>
#include <QDir> // <-- Добавили для работы с путями
#include "network/TcpServer.h"
#include "database/DbManager.h"
#include "database/QueryLoader.h"
#include "utils/Logger.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    Logger::info("=== Запуск сервера 'Нормативная База ПДн' ===");

    // 1. Подключаемся к базе данных
    if (!DbManager::instance().connectToDb()) {
        Logger::error("Не удалось подключиться к БД. Завершение работы.");
        return -1;
    }

    // 2. Инициализируем загрузчик SQL запросов
    // УМНЫЙ ПОИСК ПУТИ:
    // Берем папку, где лежит наш бинарник (server/bin)
    QDir dir(QCoreApplication::applicationDirPath());
    
    // Поднимаемся на уровень выше (server)
    dir.cdUp(); 
    // Поднимаемся еще выше (корень проекта PersonalDataRegulator)
    dir.cdUp();
    
    // Заходим в папку database/sql
    if (dir.cd("database") && dir.cd("sql")) {
        QString sqlPath = dir.absolutePath();
        Logger::info("Путь к SQL скриптам найден: " + sqlPath);
        QueryLoader::instance().init(sqlPath);
    } else {
        // Если папка не найдена, выводим ошибку, но пробуем дефолтный путь
        Logger::error("CRITICAL: Не удалось найти папку database/sql! Проверьте структуру проекта.");
    }

    // 3. Запускаем TCP сервер на порту 3333
    TcpServer server;
    if (!server.start(3333)) {
        Logger::error("Не удалось запустить сервер!");
        return -1;
    }

    return a.exec();
}