#include "Logger.h"
#include <QDebug>
#include <QDateTime>
#include <iostream>

void Logger::info(const QString& message) {
    QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString logMsg = QString("%1 [INFO] %2").arg(time, message);
    
    // Вывод в консоль Qt
    qInfo().noquote() << logMsg;
    
    // Дублируем в стандартный вывод (для Docker логов)
    std::cout << logMsg.toStdString() << std::endl;
}

void Logger::warning(const QString& message) {
    QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString logMsg = QString("%1 [WARN] %2").arg(time, message);
    qWarning().noquote() << logMsg;
    std::cout << logMsg.toStdString() << std::endl;
}

void Logger::error(const QString& message) {
    QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString logMsg = QString("%1 [ERROR] %2").arg(time, message);
    qCritical().noquote() << logMsg;
    std::cerr << logMsg.toStdString() << std::endl;
}