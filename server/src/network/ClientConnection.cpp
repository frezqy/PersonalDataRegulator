#include "ClientConnection.h"
#include "../utils/Logger.h"
#include "../database/DbManager.h"
#include "../logic/DocManager.h" 
#include "../utils/PasswordHasher.h"
#include "../database/QueryLoader.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QSqlQuery>
#include <QSqlError>
#include <QHostAddress>
#include <QDateTime>

ClientConnection::ClientConnection(qintptr socketDescriptor, QObject *parent) 
    : QObject(parent) 
    , m_socket(new QTcpSocket(this)) 
{
    if (!m_socket->setSocketDescriptor(socketDescriptor)) {
        Logger::error("[ClientConnection] Ошибка привязки сокета: " + QString::number(socketDescriptor));
        return; 
    }

    connect(m_socket, &QTcpSocket::readyRead, this, &ClientConnection::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientConnection::onDisconnected);
    
    connect(m_socket, &QTcpSocket::errorOccurred, this, [this](QAbstractSocket::SocketError){
        Logger::error("[ClientConnection] Ошибка сокета: " + m_socket->errorString());
    });
}

void ClientConnection::onDisconnected() {
    Logger::info("[ClientConnection] Клиент отключился.");
    emit finished(); 
}

void ClientConnection::onReadyRead() {
    QByteArray data = m_socket->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isObject()) processRequest(doc.object());
}

void ClientConnection::sendJson(const QJsonObject &json) {
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->write(QJsonDocument(json).toJson(QJsonDocument::Compact));
        m_socket->flush();
    }
}

void ClientConnection::processRequest(const QJsonObject &request) {
    QString type = request["type"].toString();
    QString userLogin = request["user"].toString();
    
    QJsonObject response;
    response["type"] = type; 
    QSqlDatabase db = DbManager::instance().getDb();

    // 1. АВТОРИЗАЦИЯ
    if (type == "AUTH_REQUEST") {
        QSqlQuery query(db);
        query.prepare(QueryLoader::instance().getQuery("auth_user"));
        query.bindValue(":login", request["login"].toString());

        if (query.exec() && query.next()) {
            if (PasswordHasher::verify(request["password"].toString(), query.value("password_hash").toString())) {
                response["status"] = "OK";
                response["role"] = query.value("role_id").toString();
                DocManager::instance().logAction(request["login"].toString(), "ВХОД", "Успешно");
            } else {
                response["status"] = "FAIL";
                response["message"] = "Неверный пароль";
            }
        } else {
            response["status"] = "FAIL";
            response["message"] = "Пользователь не найден";
        }
    }
    // 2. СПИСОК ДОКУМЕНТОВ
    else if (type == "GET_DOCS_LIST") {
        response["status"] = "OK";
        response["data"] = DocManager::instance().getAllDocuments();
    }
    // 3. ЖУРНАЛ АУДИТА
    else if (type == "GET_AUDIT_LOG") {
        response["status"] = "OK";
        response["data"] = DocManager::instance().getAuditLog(); 
    }
    // 4. ДОБАВЛЕНИЕ
    else if (type == "ADD_DOCUMENT") {
        if (DocManager::instance().addDocument(request)) {
            response["status"] = "OK";
        } else {
            response["status"] = "FAIL";
            response["message"] = "Ошибка при добавлении в БД";
        }
    }
    // 5. УДАЛЕНИЕ
    else if (type == "DELETE_DOCUMENT") {
        if (DocManager::instance().deleteDocument(request["id"].toInt(), userLogin)) { 
            response["status"] = "OK";
        } else {
            response["status"] = "FAIL";
        }
    }
    // 6. ИЗМЕНЕНИЕ (ОБНОВЛЕНИЕ)
    else if (type == "UPDATE_DOCUMENT") {
        if (DocManager::instance().updateDocument(request)) { // Вызываем метод изменения
            response["status"] = "OK";
        } else {
            response["status"] = "FAIL";
            response["message"] = "Не удалось изменить документ";
        }
    }
    // 7. ПОИСК
    else if (type == "SEARCH_DOCS") {
        response["status"] = "OK";
        response["data"] = DocManager::instance().searchDocuments(request["query"].toString());
    }
    // 8. РЕГИСТРАЦИЯ (ИСПРАВЛЕННАЯ ЛОГИКА)
    else if (type == "REGISTER_REQUEST") {
        QString login = request["login"].toString();
        QSqlQuery checkQuery(db);
        // Сначала проверяем, есть ли такой логин
        checkQuery.prepare("SELECT login FROM users WHERE login = :login");
        checkQuery.bindValue(":login", login);
        
        if (checkQuery.exec() && checkQuery.next()) {
            response["status"] = "FAIL";
            response["message"] = "Логин уже занят"; // Теперь вернет нормальную ошибку
        } else {
            QString hash = PasswordHasher::hashPassword(request["password"].toString());
            QSqlQuery insertQuery(db);
            insertQuery.prepare(QueryLoader::instance().getQuery("insert_user"));
            insertQuery.bindValue(":login", login);
            insertQuery.bindValue(":pass_hash", hash);
            insertQuery.bindValue(":name", request["full_name"].toString());

            if (insertQuery.exec()) {
                response["status"] = "OK";
                DocManager::instance().logAction(login, "РЕГИСТРАЦИЯ", "Новый пользователь");
            } else {
                response["status"] = "FAIL";
                response["message"] = "Ошибка базы данных";
            }
        }
    }
    // 9. НЕИЗВЕСТНЫЙ ЗАПРОС
    else {
        Logger::warning("[ClientConnection] Неизвестный тип запроса: " + type);
        response["status"] = "ERROR";
        response["message"] = "Unknown command";
    }

    sendJson(response);
}