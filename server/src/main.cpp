#include <QCoreApplication>
#include <QDir>
#include "network/TcpServer.h"
#include "database/DbManager.h"
#include "database/QueryLoader.h"
#include "utils/Logger.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // Установка метаданных для QSettings и ресурсов
    QCoreApplication::setApplicationName("PersonalDataRegulator");
    QCoreApplication::setOrganizationName("NGTU_ZI");

    Logger::info("===============================================");
    Logger::info("   Запуск сервера: АИС 'Реестр НПА ПДн'        ");
    Logger::info("===============================================");

    // 1. Инициализация базы данных
    if (!DbManager::instance().connectToDb()) {
        Logger::error("КРИТИЧЕСКАЯ ОШИБКА: Не удалось инициализировать БД.");
        return -1;
    }

    // 2. Инициализация загрузчика SQL-запросов
    // Мы вызываем метод init и передаем ":/", чтобы читать из ресурсов
    
    QueryLoader::instance().init(":/"); 
    
    // Проверка: если после инициализации запросов 0, значит ресурсы не собрались
    // (Этот лог будет внутри QueryLoader, если ты обновил его по моему совету выше)

    // 3. Запуск сетевого интерфейса (TCP Сервер)
    TcpServer server;
    const int serverPort = 3333; 
    
    if (!server.start(serverPort)) { 
        Logger::error("КРИТИЧЕСКАЯ ОШИБКА: Не удалось запустить сервер на порту " + QString::number(serverPort));
        return -1;
    }

    Logger::info("Сервер успешно запущен на порту " + QString::number(serverPort));
    
    return a.exec();
}