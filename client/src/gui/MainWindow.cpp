#include "MainWindow.h"
#include "dialogs/AddDocDialog.h"
#include "dialogs/EditDocDialog.h"
#include "../network/NetworkClient.h"

#include <QVBoxLayout>
#include <QHeaderView>
#include <QToolBar>
#include <QMessageBox>
#include <QStatusBar>
#include <QJsonArray>
#include <QDebug>
#include <QLineEdit>
#include <QSortFilterProxyModel> // Важно для сортировки

// Конструктор принимает роль пользователя (для скрытия кнопок)
MainWindow::MainWindow(const QString& userRole, QWidget *parent)
    : QMainWindow(parent)
{
    // 1. Настройка окна
    resize(1100, 650);

    // 2. Центральный виджет
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QVBoxLayout* layout = new QVBoxLayout(centralWidget);

    // --- TOOLBAR ---
    QToolBar* toolbar = addToolBar("Main Toolbar");
    toolbar->setMovable(false);

    m_btnRefresh = new QPushButton("Обновить", this);
    toolbar->addWidget(m_btnRefresh);

    toolbar->addSeparator();

    // Создаем кнопки, но пока не добавляем на панель (проверим роль)
    m_btnAdd = new QPushButton("Добавить", this);
    m_btnAdd->setStyleSheet("font-weight: bold; color: green;");
    
    m_btnEdit = new QPushButton("Редактировать", this);
    
    m_btnDelete = new QPushButton("Удалить", this);
    m_btnDelete->setStyleSheet("font-weight: bold; color: darkred;");

    // ЛОГИКА ПРАВ ДОСТУПА:
    // Если роль "2" (Админ) — показываем кнопки и пишем заголовок Админа
    if (userRole == "2") {
        setWindowTitle("Реестр нормативных актов (Администратор)");
        toolbar->addWidget(m_btnAdd);
        toolbar->addWidget(m_btnEdit);
        toolbar->addWidget(m_btnDelete);
    } else {
        // Если обычный юзер — скрываем кнопки
        setWindowTitle("Реестр нормативных актов (Режим просмотра)");
        m_btnAdd->setVisible(false);
        m_btnEdit->setVisible(false);
        m_btnDelete->setVisible(false);
        // Не добавляем их на тулбар, чтобы не занимали место
    }

    toolbar->addSeparator();

    // Поиск
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Поиск...");
    m_searchEdit->setFixedWidth(250);
    toolbar->addWidget(m_searchEdit);

    m_btnSearch = new QPushButton("Найти", this);
    toolbar->addWidget(m_btnSearch);

    // --- ТАБЛИЦА С СОРТИРОВКОЙ ---
    m_tableView = new QTableView(this);
    m_model = new DocsTableModel(this);

    // Включаем прокси-модель для сортировки
    QSortFilterProxyModel* proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setSourceModel(m_model);
    m_tableView->setModel(proxyModel);
    m_tableView->setSortingEnabled(true); // Разрешаем кликать по заголовкам

    // Настройки вида
    m_tableView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->verticalHeader()->setVisible(false);

    layout->addWidget(m_tableView);

    // --- СИГНАЛЫ ---
    connect(m_btnRefresh, &QPushButton::clicked, this, &MainWindow::refreshData);
    connect(m_btnAdd, &QPushButton::clicked, this, &MainWindow::onAddClicked);
    connect(m_btnEdit, &QPushButton::clicked, this, &MainWindow::onEditClicked);
    connect(m_btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);
    
    connect(m_btnSearch, &QPushButton::clicked, this, &MainWindow::onSearch);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &MainWindow::onSearch);

    connect(&NetworkClient::instance(), &NetworkClient::responseReceived, 
            this, &MainWindow::onServerResponse);

    refreshData();
}

MainWindow::~MainWindow() {}

void MainWindow::refreshData()
{
    m_searchEdit->clear();
    QJsonObject req;
    req["type"] = "GET_DOCS_LIST";
    NetworkClient::instance().sendRequest(req);
    statusBar()->showMessage("Загрузка...");
}

void MainWindow::onAddClicked()
{
    AddDocDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        refreshData();
    }
}

// --- ИСПРАВЛЕННЫЙ МЕТОД РЕДАКТИРОВАНИЯ ---
void MainWindow::onEditClicked()
{
    // 1. Берем индекс из ТАБЛИЦЫ (это индекс Прокси-модели, отсортированный)
    QModelIndex proxyIndex = m_tableView->selectionModel()->currentIndex();
    if (!proxyIndex.isValid()) {
        QMessageBox::warning(this, "Внимание", "Выберите документ.");
        return;
    }

    // 2. Преобразуем его в индекс ИСХОДНОЙ модели (реальные данные)
    // Получаем указатель на прокси-модель
    QSortFilterProxyModel* proxy = static_cast<QSortFilterProxyModel*>(m_tableView->model());
    // Конвертируем индекс
    QModelIndex sourceIndex = proxy->mapToSource(proxyIndex);

    // 3. Теперь берем данные из sourceIndex.row()
    int row = sourceIndex.row();

    QJsonObject doc;
    doc["id"]       = m_model->index(row, 0).data().toInt();
    doc["number"]   = m_model->index(row, 1).data().toString();
    doc["title"]    = m_model->index(row, 2).data().toString();
    doc["category"] = m_model->index(row, 3).data().toString();
    doc["date"]     = m_model->index(row, 4).data().toString();
    doc["status"]   = m_model->index(row, 5).data().toString();

    EditDocDialog dialog(doc, this);
    if (dialog.exec() == QDialog::Accepted) {
        refreshData();
    }
}

// --- ИСПРАВЛЕННЫЙ МЕТОД УДАЛЕНИЯ ---
void MainWindow::onDeleteClicked()
{
    QModelIndex proxyIndex = m_tableView->selectionModel()->currentIndex();
    if (!proxyIndex.isValid()) {
        QMessageBox::warning(this, "Внимание", "Выберите документ.");
        return;
    }

    // Конвертируем индекс (Proxy -> Source)
    QSortFilterProxyModel* proxy = static_cast<QSortFilterProxyModel*>(m_tableView->model());
    QModelIndex sourceIndex = proxy->mapToSource(proxyIndex);
    
    int row = sourceIndex.row();

    int id = m_model->index(row, 0).data().toInt();
    QString docNum = m_model->index(row, 1).data().toString();

    auto reply = QMessageBox::question(this, "Подтверждение", 
                                       "Удалить документ " + docNum + "?",
                                       QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        QJsonObject req;
        req["type"] = "DELETE_DOCUMENT";
        req["id"] = id;
        NetworkClient::instance().sendRequest(req);
    }
}

void MainWindow::onSearch()
{
    QString text = m_searchEdit->text().trimmed();
    if (text.isEmpty()) {
        refreshData();
        return;
    }
    QJsonObject req;
    req["type"] = "SEARCH_DOCS";
    req["query"] = text;
    NetworkClient::instance().sendRequest(req);
}

void MainWindow::onServerResponse(const QJsonObject& json)
{
    QString type = json["type"].toString();

    if (type == "GET_DOCS_LIST" || type == "SEARCH_DOCS") {
        if (json["status"].toString() == "OK") {
            QJsonArray data = json["data"].toArray();
            m_model->setData(data);
            statusBar()->showMessage("Записей: " + QString::number(data.size()));
        }
    }
    else if (type == "DELETE_DOCUMENT") {
        if (json["status"].toString() == "OK") {
            QMessageBox::information(this, "Успех", "Удалено.");
            refreshData();
        } else {
            QMessageBox::critical(this, "Ошибка", json["message"].toString());
        }
    }
}

