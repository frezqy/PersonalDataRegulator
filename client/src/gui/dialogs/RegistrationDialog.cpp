#include "RegistrationDialog.h"
#include "../../network/NetworkClient.h"
#include <QVBoxLayout>
#include <QMessageBox>

RegistrationDialog::RegistrationDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Регистрация нового пользователя");
    setFixedSize(350, 400);

    QVBoxLayout* layout = new QVBoxLayout(this);

    // Логин
    layout->addWidget(new QLabel("Логин (для входа):"));
    m_loginEdit = new QLineEdit(this);
    layout->addWidget(m_loginEdit);

    // ФИО
    layout->addWidget(new QLabel("ФИО (отображаемое имя):"));
    m_nameEdit = new QLineEdit(this);
    layout->addWidget(m_nameEdit);

    // Пароль
    layout->addWidget(new QLabel("Пароль:"));
    m_passEdit = new QLineEdit(this);
    m_passEdit->setEchoMode(QLineEdit::Password);
    layout->addWidget(m_passEdit);

    // Повтор пароля
    layout->addWidget(new QLabel("Повторите пароль:"));
    m_confirmPassEdit = new QLineEdit(this);
    m_confirmPassEdit->setEchoMode(QLineEdit::Password);
    layout->addWidget(m_confirmPassEdit);

    // Статус
    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet("color: red");
    layout->addWidget(m_statusLabel);

    layout->addStretch();

    // Кнопки
    m_btnRegister = new QPushButton("Зарегистрироваться", this);
    m_btnRegister->setStyleSheet("font-weight: bold; height: 30px;");
    layout->addWidget(m_btnRegister);

    m_btnCancel = new QPushButton("Отмена", this);
    layout->addWidget(m_btnCancel);

    // Сигналы
    connect(m_btnRegister, &QPushButton::clicked, this, &RegistrationDialog::onRegisterClicked);
    connect(m_btnCancel, &QPushButton::clicked, this, &QDialog::reject);
    
    connect(&NetworkClient::instance(), &NetworkClient::responseReceived, 
            this, &RegistrationDialog::onServerResponse);
}

void RegistrationDialog::onRegisterClicked()
{
    // Валидация
    if (m_loginEdit->text().isEmpty() || m_passEdit->text().isEmpty()) {
        m_statusLabel->setText("Заполните логин и пароль!");
        return;
    }
    if (m_passEdit->text() != m_confirmPassEdit->text()) {
        m_statusLabel->setText("Пароли не совпадают!");
        return;
    }

    m_btnRegister->setEnabled(false);
    m_statusLabel->setText("Отправка данных...");

    // Отправка запроса
    QJsonObject req;
    req["type"] = "REGISTER_REQUEST";
    req["login"] = m_loginEdit->text();
    req["password"] = m_passEdit->text();
    req["full_name"] = m_nameEdit->text();

    NetworkClient::instance().sendRequest(req);
}

void RegistrationDialog::onServerResponse(const QJsonObject& json)
{
    if (json["type"].toString() == "REGISTER_REQUEST") {
        m_btnRegister->setEnabled(true);

        if (json["status"].toString() == "OK") {
            QMessageBox::information(this, "Успех", "Регистрация прошла успешно!\nТеперь вы можете войти.");
            accept(); // Закрываем окно
        } else {
            m_statusLabel->setText(json["message"].toString());
        }
    }
}