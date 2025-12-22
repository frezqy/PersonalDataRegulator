#include "AddDocDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

AddDocDialog::AddDocDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Добавление документа");
    auto layout = new QVBoxLayout(this);

    m_numberEdit = new QLineEdit(this);
    m_titleEdit = new QLineEdit(this);
    m_categoryCombo = new QComboBox(this);
    m_categoryCombo->addItems({"Федеральный закон", "Постановление Правительства", "Приказ ФСТЭК"});
    m_dateEdit = new QDateEdit(QDate::currentDate(), this);
    m_statusCombo = new QComboBox(this);
    m_statusCombo->addItems({"Действует", "Утратил силу", "Проект"});

    layout->addWidget(new QLabel("Номер:"));
    layout->addWidget(m_numberEdit);
    layout->addWidget(new QLabel("Название:"));
    layout->addWidget(m_titleEdit);
    layout->addWidget(new QLabel("Категория:"));
    layout->addWidget(m_categoryCombo);
    layout->addWidget(new QLabel("Дата:"));
    layout->addWidget(m_dateEdit);
    layout->addWidget(new QLabel("Статус:"));
    layout->addWidget(m_statusCombo);

    auto btnLayout = new QHBoxLayout();
    m_saveBtn = new QPushButton("Добавить", this);
    m_cancelBtn = new QPushButton("Отмена", this);
    btnLayout->addWidget(m_saveBtn);
    btnLayout->addWidget(m_cancelBtn);
    layout->addLayout(btnLayout);

    connect(m_saveBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

// Теперь функция одна и использует m_ вместо ui->
QJsonObject AddDocDialog::getDocData() const {
    QJsonObject doc;
    doc["number"] = m_numberEdit->text();
    doc["title"] = m_titleEdit->text();
    doc["category"] = m_categoryCombo->currentText();
    doc["date"] = m_dateEdit->date().toString("yyyy-MM-dd");
    doc["status"] = m_statusCombo->currentText();
    return doc;
}