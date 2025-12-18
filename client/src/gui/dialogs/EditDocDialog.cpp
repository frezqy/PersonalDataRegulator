#include "EditDocDialog.h"
#include "../../network/NetworkClient.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QDate>

EditDocDialog::EditDocDialog(const QJsonObject& doc, QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Редактирование документа");
    setFixedSize(400, 350);

    m_docId = doc["id"].toInt(); // Запоминаем ID

    QVBoxLayout* layout = new QVBoxLayout(this);

    layout->addWidget(new QLabel("Номер документа:"));
    m_numberEdit = new QLineEdit(doc["number"].toString(), this);
    layout->addWidget(m_numberEdit);

    layout->addWidget(new QLabel("Название:"));
    m_titleEdit = new QLineEdit(doc["title"].toString(), this);
    layout->addWidget(m_titleEdit);

    layout->addWidget(new QLabel("Категория:"));
    m_categoryCombo = new QComboBox(this);
    m_categoryCombo->addItems({"Федеральный закон", "Постановление Правительства", "Приказ ФСТЭК", "Приказ ФСБ", "Указ Президента"});
    m_categoryCombo->setCurrentText(doc["category"].toString()); // Выбираем текущую
    layout->addWidget(m_categoryCombo);

    layout->addWidget(new QLabel("Дата принятия:"));
    // Парсим дату из строки (yyyy-MM-dd)
    QDate date = QDate::fromString(doc["date"].toString(), "yyyy-MM-dd");
    if (!date.isValid()) date = QDate::currentDate(); // Защита
    m_dateEdit = new QDateEdit(date, this);
    m_dateEdit->setCalendarPopup(true);
    m_dateEdit->setDisplayFormat("dd.MM.yyyy");
    layout->addWidget(m_dateEdit);

    layout->addWidget(new QLabel("Статус:"));
    m_statusCombo = new QComboBox(this);
    m_statusCombo->addItems({"Действует", "Утратил силу", "Проект"});
    m_statusCombo->setCurrentText(doc["status"].toString());
    layout->addWidget(m_statusCombo);

    layout->addStretch();

    QHBoxLayout* btnLayout = new QHBoxLayout();
    m_saveBtn = new QPushButton("Сохранить изменения", this);
    m_cancelBtn = new QPushButton("Отмена", this);
    btnLayout->addWidget(m_saveBtn);
    btnLayout->addWidget(m_cancelBtn);
    layout->addLayout(btnLayout);

    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_saveBtn, &QPushButton::clicked, this, &EditDocDialog::onSaveClicked);
    
    // Подключаемся к сети
    connect(&NetworkClient::instance(), &NetworkClient::responseReceived, 
            this, &EditDocDialog::onServerResponse);
}

void EditDocDialog::onSaveClicked()
{
    m_saveBtn->setEnabled(false);

    QJsonObject doc;
    doc["id"] = m_docId; // ВАЖНО: Передаем ID, чтобы сервер знал, кого обновлять
    doc["number"] = m_numberEdit->text();
    doc["title"] = m_titleEdit->text();
    doc["category"] = m_categoryCombo->currentText();
    doc["date"] = m_dateEdit->date().toString("yyyy-MM-dd");
    doc["status"] = m_statusCombo->currentText();

    QJsonObject req;
    req["type"] = "UPDATE_DOCUMENT";
    req["doc"] = doc;

    NetworkClient::instance().sendRequest(req);
}

void EditDocDialog::onServerResponse(const QJsonObject& json)
{
    if (json["type"].toString() == "UPDATE_DOCUMENT") {
        m_saveBtn->setEnabled(true);
        if (json["status"].toString() == "OK") {
            QMessageBox::information(this, "Успех", "Документ обновлен!");
            accept();
        } else {
            QMessageBox::critical(this, "Ошибка", json["message"].toString());
        }
    }
}