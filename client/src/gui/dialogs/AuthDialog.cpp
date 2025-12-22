#include "AuthDialog.h"
#include "RegistrationDialog.h"
#include "../../network/NetworkClient.h"
#include "../../utils/SettingsManager.h"

#include <QJsonObject>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QLabel>
#include <QDebug>

AuthDialog::AuthDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Вход в систему");
    setFixedSize(320, 300);

    auto layout = new QVBoxLayout(this);
    
    QLabel* title = new QLabel("<h2>PD Regulator</h2>", this);
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);
    
    layout->addWidget(new QLabel("Логин:", this));
    m_loginEdit = new QLineEdit(this);
    m_loginEdit->setPlaceholderText("Введите логин");
    layout->addWidget(m_loginEdit);

    layout->addWidget(new QLabel("Пароль:", this));
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    layout->addWidget(m_passwordEdit);

    m_loginButton = new QPushButton("Войти", this);
    m_loginButton->setStyleSheet("background-color: #007AFF; color: white; font-weight: bold; padding: 5px;");
    layout->addWidget(m_loginButton);

    m_registerButton = new QPushButton("Нет аккаунта? Зарегистрироваться", this);
    m_registerButton->setFlat(true);
    m_registerButton->setStyleSheet("color: blue; text-decoration: underline;");
    layout->addWidget(m_registerButton);

    m_statusLabel = new QLabel("Подключение к серверу...", this);
    m_statusLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_statusLabel);

    // Подключение к серверу при создании окна
    QString ip = SettingsManager::getServerIp();
    int port = SettingsManager::getServerPort();
    NetworkClient::instance().connectToServer(ip, port);

    // Привязка кнопок
    connect(m_loginButton, &QPushButton::clicked, this, &AuthDialog::onLoginClicked);
    connect(m_registerButton, &QPushButton::clicked, this, &AuthDialog::onRegisterClicked);

    // Реакция на сетевые события
    connect(&NetworkClient::instance(), &NetworkClient::connected, [this](){
        m_statusLabel->setText("Сервер доступен");
        m_statusLabel->setStyleSheet("color: green;");
    });
    
    connect(&NetworkClient::instance(), &NetworkClient::errorOccurred, [this](QString msg){
        m_statusLabel->setText("Нет связи с сервером");
        m_statusLabel->setStyleSheet("color: red;");
    });

    connect(&NetworkClient::instance(), &NetworkClient::responseReceived, this, &AuthDialog::onServerResponse);
}

void AuthDialog::onLoginClicked() {
    QString login = m_loginEdit->text();
    QString pass = m_passwordEdit->text();

    if(login.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Поля не могут быть пустыми");
        return;
    }

    m_loginButton->setEnabled(false);
    m_statusLabel->setText("Проверка данных...");

    QJsonObject req;
    req["type"] = "AUTH_REQUEST";
    req["login"] = login;
    req["password"] = pass; // Здесь пароль будет захеширован на сервере или перед отправкой
    NetworkClient::instance().sendRequest(req);
}

void AuthDialog::onRegisterClicked() {
    RegistrationDialog regDlg(this);
    regDlg.exec();
}

void AuthDialog::onServerResponse(const QJsonObject& json) {
    m_loginButton->setEnabled(true);

    if (json["type"].toString() == "AUTH_REQUEST") {
        if (json["status"].toString() == "OK") {
            // ВАЖНО: Сохраняем логин и роль для передачи в MainWindow
            m_login = m_loginEdit->text(); 
            m_role = json["role"].toString();
            
            accept(); // Закрываем диалог с успехом
        } else {
            m_statusLabel->setText(json["message"].toString());
            m_statusLabel->setStyleSheet("color: red;");
        }
    }
}