#ifndef NETWORKCLIENT_H
#define NETWORKCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>

/**
 * @brief Класс NetworkClient
 * Отвечает за общение с Сервером.
 * Реализован как Singleton (Одиночка), чтобы быть доступным из любого окна.
 */
class NetworkClient : public QObject
{
    Q_OBJECT
public:
    static NetworkClient& instance();

    // Подключение к серверу
    void connectToServer(const QString& host, quint16 port);
    
    // Отправка запроса
    void sendRequest(const QJsonObject& json);

    // Проверка состояния
    bool isConnected() const;

signals:
    // Сигналы для интерфейса
    void connected();
    void disconnected();
    void errorOccurred(const QString& errorMsg);
    void responseReceived(const QJsonObject& json); // Ответ от сервера

private slots:
    void onReadyRead(); // Пришли данные

private:
    NetworkClient();
    QTcpSocket* m_socket;
};

#endif // NETWORKCLIENT_H