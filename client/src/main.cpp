#include <QApplication>
#include "MainWindow.h"
#include "AuthDialog.h"
#include "NetworkClient.h"
#include "SettingsManager.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // Просто вызываем подключение
    NetworkClient::instance().connectToServer(SettingsManager::getServerIp(), SettingsManager::getServerPort());

    AuthDialog auth;
    if (auth.exec() == QDialog::Accepted) {
        // Передаем логин и роль
        MainWindow w(auth.getUserLogin(), auth.getUserRole());
        w.show();
        return a.exec();
    }
    return 0;
}