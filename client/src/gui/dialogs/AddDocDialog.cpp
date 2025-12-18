#include "AddDocDialog.h"
#include "../../network/NetworkClient.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QDate>

AddDocDialog::AddDocDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Новый документ");
    setFixedSize(400, 350);

    QVBoxLayout* layout = new QVBoxLayout(this);

    // --- Поля ввода ---
    
    // Номер документа
    layout->addWidget(new QLabel("Номер документа (например, ФЗ-152):"));
    m_numberEdit = new QLineEdit(this);
    layout->addWidget(m_numberEdit);

    // Название
    layout->addWidget(new QLabel("Название:"));
    m_titleEdit = new QLineEdit(this);
    layout->addWidget(m_titleEdit);

    // Категория (выпадающий список)
    layout->addWidget(new QLabel("Категория:"));
    m_categoryCombo = new QComboBox(this);
    m_categoryCombo->addItems({"Федеральный закон", "Постановление Правительства", "Приказ ФСТЭК", "Приказ ФСБ", "Указ Президента"});
    layout->addWidget(m_categoryCombo);

    // Дата принятия
    layout->addWidget(new QLabel("Дата принятия:"));
    m_dateEdit = new QDateEdit(QDate::currentDate(), this);
    m_dateEdit->setCalendarPopup(true); // Красивый календарик
    m_dateEdit->setDisplayFormat("dd.MM.yyyy");
    layout->addWidget(m_dateEdit);

    // Статус
    layout->addWidget(new QLabel("Статус:"));
    m_statusCombo = new QComboBox(this);
    m_statusCombo->addItems({"Действует", "Утратил силу", "Проект"});
    layout->addWidget(m_statusCombo);

    layout->addStretch(); // Пружинка, чтобы кнопки были внизу

    // --- Кнопки ---
    QHBoxLayout* btnLayout = new QHBoxLayout();
    m_saveBtn = new QPushButton("Сохранить", this);
    m_cancelBtn = new QPushButton("Отмена", this);
    
    btnLayout->addWidget(m_saveBtn);
    btnLayout->addWidget(m_cancelBtn);
    layout->addLayout(btnLayout);

    // --- Сигналы ---
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_saveBtn, &QPushButton::clicked, this, &AddDocDialog::onSaveClicked);
    
    // Слушаем ответ сервера
    connect(&NetworkClient::instance(), &NetworkClient::responseReceived, 
            this, &AddDocDialog::onServerResponse);
}

void AddDocDialog::onSaveClicked()
{
    // Валидация
    if (m_numberEdit->text().isEmpty() || m_titleEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните обязательные поля (Номер и Название)!");
        return;
    }

    m_saveBtn->setEnabled(false);
    m_saveBtn->setText("Сохранение...");

    // Сборка JSON объекта документа
    QJsonObject doc;
    doc["number"] = m_numberEdit->text();
    doc["title"] = m_titleEdit->text();
    doc["category"] = m_categoryCombo->currentText();
    doc["date"] = m_dateEdit->date().toString("yyyy-MM-dd"); // Формат для БД
    doc["status"] = m_statusCombo->currentText();

    // Сборка запроса
    QJsonObject req;
    req["type"] = "ADD_DOCUMENT";
    req["doc"] = doc; // Вкладываем документ внутрь запроса

    NetworkClient::instance().sendRequest(req);
}

void AddDocDialog::onServerResponse(const QJsonObject& json)
{
    // Если это ответ на нашу команду добавления
    if (json["type"].toString() == "ADD_DOCUMENT") {
        m_saveBtn->setEnabled(true);
        m_saveBtn->setText("Сохранить");

        if (json["status"].toString() == "OK") {
            QMessageBox::information(this, "Успех", "Документ успешно добавлен в базу!");
            accept(); // Закрываем окно с результатом Success
        } else {
            QString msg = json["message"].toString();
            QMessageBox::critical(this, "Ошибка сохранения", msg);
        }
    }
}