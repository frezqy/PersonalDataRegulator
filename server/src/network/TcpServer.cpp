#include "TcpServer.h"
#include "../utils/Logger.h"

TcpServer::TcpServer(QObject *parent) : QTcpServer(parent) {}

bool TcpServer::start(quint16 port) {
    if (!this->listen(QHostAddress::Any, port)) {
        Logger::error("TcpServer: Ошибка запуска на порту " + QString::number(port));
        return false;
    }
    Logger::info("TcpServer: Сервер слушает порт " + QString::number(port));
    return true;
}

void TcpServer::incomingConnection(qintptr socketDescriptor) {
    Logger::info("TcpServer: Новое входящее подключение! ID сокета: " + QString::number(socketDescriptor));
    
    // Создаем "менеджера" для этого конкретного клиента
    ClientConnection *client = new ClientConnection(socketDescriptor, this);
    
    // Если клиент отключится, удаляем его из списка и памяти
    connect(client, &ClientConnection::finished, this, [this, client]() {
        m_clients.removeOne(client);
        client->deleteLater();
        Logger::info("TcpServer: Клиент отключился.");
    });

    m_clients.append(client);
}