#ifndef CLIENTCONNECTION_H
#define CLIENTCONNECTION_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>

class ClientConnection : public QObject {
    Q_OBJECT
public:
    explicit ClientConnection(qintptr socketDescriptor, QObject *parent = nullptr);

signals:
    void finished();

private slots:
    void onReadyRead(); // Пришли данные
    void onDisconnected(); // Разрыв связи

private:
    QTcpSocket *m_socket;
    
    // Метод отправки ответа (JSON)
    void sendJson(const QJsonObject &json);
    
    // Главный метод обработки запросов
    void processRequest(const QJsonObject &request);
};

#endif // CLIENTCONNECTION_H