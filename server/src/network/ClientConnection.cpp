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
    // Пытаемся привязать сокет к дескриптору
    if (!m_socket->setSocketDescriptor(socketDescriptor)) {
        Logger::error("[ClientConnection] Ошибка привязки сокета: " + QString::number(socketDescriptor));
        return; 
    }

    QString clientIp = m_socket->peerAddress().toString();
    Logger::info("[ClientConnection] Подключение: " + clientIp);

    // Подключаем сигналы
    connect(m_socket, &QTcpSocket::readyRead, this, &ClientConnection::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientConnection::onDisconnected);
    
    // Обработка ошибок сокета (через лямбду)
    connect(m_socket, &QTcpSocket::errorOccurred, this, [](QAbstractSocket::SocketError err){
        Logger::error("[ClientConnection] Ошибка сокета: " + QString::number(err));
    });
}

void ClientConnection::onDisconnected() {
    Logger::info("[ClientConnection] Клиент отключился.");
    emit finished(); // Сигнал серверу удалить этот объект
}

void ClientConnection::onReadyRead() {
    if (!m_socket->isValid()) return;

    QByteArray data = m_socket->readAll();
    if (data.isEmpty()) return;

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    
    if (error.error != QJsonParseError::NoError) {
        Logger::warning("[ClientConnection] JSON Error: " + error.errorString());
        return;
    }

    if (doc.isObject()) {
        processRequest(doc.object());
    }
}

void ClientConnection::sendJson(const QJsonObject &json) {
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        QJsonDocument doc(json);
        m_socket->write(doc.toJson(QJsonDocument::Compact));
        m_socket->flush();
    }
}

// --- ГЛАВНЫЙ МЕТОД ОБРАБОТКИ ЗАПРОСОВ ---

void ClientConnection::processRequest(const QJsonObject &request) {
    QString type = request["type"].toString();
    
    QJsonObject response;
    response["type"] = type; 
    response["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);


    // 1. АВТОРИЗАЦИЯ (AUTH_REQUEST)

    if (type == "AUTH_REQUEST") {
        QString login = request["login"].toString();
        QString password = request["password"].toString(); 
        
        QSqlDatabase db = DbManager::instance().getDb();
        if (!db.isOpen()) {
            Logger::error("[Auth] БД недоступна!");
            response["status"] = "ERROR";
            sendJson(response);
            return;
        }

        QSqlQuery query(db);
        // Используем login и role_id согласно твоей новой структуре БД
        query.prepare("SELECT id, password_hash, role_id, full_name FROM users WHERE login = :login");
        query.bindValue(":login", login);

if (query.exec() && query.next()) {
            QString storedHash = query.value("password_hash").toString();
            QString role = query.value("role_id").toString();
            QString fullName = query.value("full_name").toString();
            
            // Проверка хеша
            if (PasswordHasher::verify(password, storedHash)) {
                response["status"] = "OK";
                response["role"] = role; 
                response["username"] = fullName.isEmpty() ? login : fullName;
                Logger::info("[Auth] Вход выполнен: " + login);
            } else {
                response["status"] = "FAIL";
                response["message"] = "Неверный пароль";
                Logger::warning("[Auth] Неверный пароль: " + login);
            }
        } else {
            response["status"] = "FAIL";
            response["message"] = "Пользователь не найден";
            Logger::warning("[Auth] Не найден: " + login);
        }
    } 

    // 2. СПИСОК ДОКУМЕНТОВ (GET_DOCS_LIST)

    else if (type == "GET_DOCS_LIST") {
        QJsonArray docs = DocManager::instance().getAllDocuments();
        response["status"] = "OK";
        response["data"] = docs;
    }

    // 3. ДОБАВЛЕНИЕ (ADD_DOCUMENT)

    else if (type == "ADD_DOCUMENT") {
        Logger::info("[ClientConnection] Запрос добавления документа");
        QJsonObject docData = request["doc"].toObject();
        
        if (DocManager::instance().addDocument(docData)) {
            response["status"] = "OK";
            response["message"] = "Document added";
        } else {
            response["status"] = "FAIL";
            response["message"] = "Insert failed";
        }
    }

    // 4. УДАЛЕНИЕ (DELETE_DOCUMENT)

    else if (type == "DELETE_DOCUMENT") {
        int id = request["id"].toInt();
        Logger::info("[ClientConnection] Запрос удаления ID: " + QString::number(id));
        
        if (DocManager::instance().deleteDocument(id)) {
            response["status"] = "OK";
            response["message"] = "Document deleted";
        } else {
            response["status"] = "FAIL";
            response["message"] = "Delete failed";
        }
    }

    // 5. РЕДАКТИРОВАНИЕ (UPDATE_DOCUMENT)

    else if (type == "UPDATE_DOCUMENT") {
        Logger::info("[ClientConnection] Запрос обновления документа");
        QJsonObject docData = request["doc"].toObject();
        
        if (DocManager::instance().updateDocument(docData)) {
            response["status"] = "OK";
            response["message"] = "Document updated";
        } else {
            response["status"] = "FAIL";
            response["message"] = "Update failed";
        }
    }

    // 6. ПОИСК 

    else if (type == "SEARCH_DOCS") {
        QString text = request["query"].toString();
        QJsonArray docs = DocManager::instance().searchDocuments(text);
        
        response["status"] = "OK";
        response["data"] = docs; // Возвращаем найденные документы
    }

    // 7. РЕГИСТРАЦИЯ 

    else if (type == "REGISTER_REQUEST") {
        QString login = request["login"].toString();
        QString pass = request["password"].toString();
        QString fullName = request["full_name"].toString();

        if (login.isEmpty() || pass.isEmpty()) {
            response["status"] = "FAIL";
            response["message"] = "Login and password required";
            sendJson(response);
            return;
        }

        QSqlDatabase db = DbManager::instance().getDb();
        // 1. Проверяем, существует ли пользователь (чтобы не было дублей)
        QSqlQuery checkQuery(db);
        checkQuery.prepare("SELECT id FROM users WHERE login = :login");
        checkQuery.bindValue(":login", login);
        if (checkQuery.exec() && checkQuery.next()) {
            response["status"] = "FAIL";
            response["message"] = "Пользователь с таким логином уже существует!";
            sendJson(response);
            return;
        }

        // 2. Хешируем пароль
        QString hash = PasswordHasher::hashPassword(pass);

        // 3. Выполняем вставку (берем SQL из файла)
        QString sql = QueryLoader::instance().getQuery("insert_user");
        if (sql.isEmpty()) {
            // Если файла нет, используем хардкод как запасной вариант
            sql = "INSERT INTO users (login, password_hash, full_name, role_id) VALUES (:login, :pass_hash, :name, 1)";
        }

        QSqlQuery insertQuery(db);
        insertQuery.prepare(sql);
        insertQuery.bindValue(":login", login);
        insertQuery.bindValue(":pass_hash", hash);
        insertQuery.bindValue(":name", fullName);

        if (insertQuery.exec()) {
            response["status"] = "OK";
            response["message"] = "Registration successful";
            Logger::info("Зарегистрирован новый пользователь: " + login);
        } else {
            response["status"] = "FAIL";
            response["message"] = "Database error: " + insertQuery.lastError().text();
            Logger::error("Ошибка регистрации: " + insertQuery.lastError().text());
        }
    }

    else {
        Logger::warning("[ClientConnection] Неизвестная команда: " + type);
        response["status"] = "ERROR";
        response["message"] = "Unknown command";
    }

    sendJson(response);
}