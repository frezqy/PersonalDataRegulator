#include "NetworkClient.h"
#include <QJsonDocument>
#include <QDataStream>

NetworkClient& NetworkClient::instance() {
    static NetworkClient instance;
    return instance;
}

NetworkClient::NetworkClient() {
    m_socket = new QTcpSocket(this);

    // Подключаем сигналы сокета к нашим слотам
    connect(m_socket, &QTcpSocket::connected, this, &NetworkClient::connected);
    connect(m_socket, &QTcpSocket::disconnected, this, &NetworkClient::disconnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &NetworkClient::onReadyRead);
    
    // Обработка ошибок (в Qt5 синтаксис немного отличается от Qt6, используем старый надежный)
    connect(m_socket, static_cast<void(QAbstractSocket::*)(QAbstractSocket::SocketError)>(&QAbstractSocket::error),
            [this](QAbstractSocket::SocketError socketError){
                emit errorOccurred(m_socket->errorString());
            });
}

void NetworkClient::connectToServer(const QString& host, quint16 port) {
    // Если уже подключены, ничего не делаем
    if (m_socket->state() == QAbstractSocket::ConnectedState) return;
    
    m_socket->connectToHost(host, port);
}

void NetworkClient::sendRequest(const QJsonObject& json) {
    if (m_socket->state() != QAbstractSocket::ConnectedState) {
        emit errorOccurred("Нет подключения к серверу!");
        return;
    }

    // Преобразуем JSON в байты и отправляем
    QJsonDocument doc(json);
    QByteArray data = doc.toJson(QJsonDocument::Compact);
    m_socket->write(data);
    m_socket->flush();
}

bool NetworkClient::isConnected() const {
    return m_socket->state() == QAbstractSocket::ConnectedState;
}

void NetworkClient::onReadyRead() {
    // Читаем всё, что пришло
    QByteArray data = m_socket->readAll();
    
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    
    if (error.error != QJsonParseError::NoError) {
        // Если пришел мусор, игнорируем (или можно логировать)
        return;
    }

    if (doc.isObject()) {
        emit responseReceived(doc.object());
    }
}