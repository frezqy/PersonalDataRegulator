#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QString>
#include <QSettings>

class SettingsManager {
public:
    static QString getServerIp() {
        // Читаем из файла config.ini, если нет - берем дефолт
        QSettings settings("config.ini", QSettings::IniFormat);
        return settings.value("Network/ServerIp", "127.0.0.1").toString();
    }

    static int getServerPort() {
        QSettings settings("config.ini", QSettings::IniFormat);
        return settings.value("Network/ServerPort", 3333).toInt();
    }
};

#endif