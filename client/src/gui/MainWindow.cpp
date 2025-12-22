#include "MainWindow.h"
#include "dialogs/AddDocDialog.h"
#include "dialogs/EditDocDialog.h"
#include "../network/NetworkClient.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QStatusBar>
#include <QJsonArray>
#include <QDebug>
#include <QLineEdit>
#include <QTabWidget>
#include <QLabel>
#include <QTextEdit>
#include <QDateTime>
#include <QSortFilterProxyModel>
#include <QStyledItemDelegate>
#include <QPainter>

// --- ДЕЛЕГАТ ДЛЯ ПОДСВЕТКИ СТРОК В ТАБЛИЦЕ ---
class StatusDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        QStyleOptionViewItem opt = option;
        initStyleOption(&opt, index);

        // Получаем статус из 5-й колонки (Status) текущей строки
        QString status = index.model()->data(index.model()->index(index.row(), 5)).toString();

        // Цвета для разных статусов
        if (status == "Утратил силу") {
            opt.backgroundBrush = QBrush(QColor(255, 235, 235)); // Светло-красный
        } else if (status == "В разработке") {
            opt.backgroundBrush = QBrush(QColor(255, 250, 205)); // Светло-желтый
        } else if (status == "Действует") {
            // Оставляем стандартный или можно чуть подсветить зеленым
        }

        QStyledItemDelegate::paint(painter, opt, index);
    }
};

MainWindow::MainWindow(const QString& userLogin, const QString& userRole, QWidget *parent)
    : QMainWindow(parent), m_currentUser(userLogin)
{
    // Стиль интерфейса
    this->setStyleSheet(
        "QMainWindow { background-color: #f5f6fa; }"
        "QTabWidget::pane { border: 1px solid #dcdde1; background: white; border-radius: 5px; }"
        "QTableView { border: 1px solid #dcdde1; background-color: white; selection-background-color: #3498db; gridline-color: #dcdde1; font-size: 13px; }"
        "QHeaderView::section { background-color: #f8f9fa; padding: 8px; border: 1px solid #dee2e6; font-weight: bold; }"
        "QPushButton { min-width: 120px; min-height: 30px; border-radius: 4px; font-weight: bold; color: white; background-color: #2f3640; }"
        "QPushButton#btnAdd { background-color: #27ae60; }"
        "QPushButton#btnDelete { background-color: #c0392b; }"
        "QLineEdit { border: 1px solid #dcdde1; border-radius: 4px; padding: 6px; }"
    );

    resize(1200, 750);
    QTabWidget* tabs = new QTabWidget(this);
    setCentralWidget(tabs);

    // --- СТРАНИЦА РЕЕСТРА ---
    QWidget* regPage = new QWidget();
    QVBoxLayout* regLayout = new QVBoxLayout(regPage);
    QHBoxLayout* toolLayout = new QHBoxLayout();

    m_btnRefresh = new QPushButton("🔄 Обновить", this);
    m_btnAdd = new QPushButton("➕ Добавить акт", this);
    m_btnAdd->setObjectName("btnAdd");
    m_btnEdit = new QPushButton("📝 Изменить", this);
    m_btnDelete = new QPushButton("🗑 Удалить", this);
    m_btnDelete->setObjectName("btnDelete");

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("🔍 Быстрый поиск...");
    m_btnSearch = new QPushButton("Найти", this);

    toolLayout->addWidget(m_btnRefresh);
    if (userRole == "2") {
        setWindowTitle("АИС Реестр ПДн (Администратор: " + m_currentUser + ")");
        toolLayout->addWidget(m_btnAdd); toolLayout->addWidget(m_btnEdit); toolLayout->addWidget(m_btnDelete);
    } else {
        setWindowTitle("АИС Реестр ПДн (Пользователь: " + m_currentUser + ")");
        m_btnAdd->hide(); m_btnEdit->hide(); m_btnDelete->hide();
    }
    toolLayout->addStretch();
    toolLayout->addWidget(m_searchEdit); toolLayout->addWidget(m_btnSearch);
    regLayout->addLayout(toolLayout);

    m_tableView = new QTableView(this);
    m_model = new DocsTableModel(this);
    QSortFilterProxyModel* proxy = new QSortFilterProxyModel(this);
    proxy->setSourceModel(m_model);
    m_tableView->setModel(proxy);
    
    // УСТАНОВКА ЦВЕТОВОГО ДЕЛЕГАТА
    m_tableView->setItemDelegate(new StatusDelegate(m_tableView));
    
    m_tableView->setSortingEnabled(true);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->verticalHeader()->hide();
    regLayout->addWidget(m_tableView);
    tabs->addTab(regPage, "📑 Главный реестр");

    // --- СТРАНИЦА АУДИТА ---
    if (userRole == "2") {
        QWidget* adminPage = new QWidget();
        QVBoxLayout* adminLayout = new QVBoxLayout(adminPage);
        m_auditLog = new QTextEdit();
        m_auditLog->setReadOnly(true);
        m_auditLog->setStyleSheet("background: #1e2124; color: #ffffff; font-family: 'Consolas', monospace; font-size: 13px;");
        adminLayout->addWidget(new QLabel("🛡 Журнал мониторинга безопасности"));
        adminLayout->addWidget(m_auditLog);
        tabs->addTab(adminPage, "🔒 Безопасность");
    }

    // Соединения
    connect(m_btnRefresh, &QPushButton::clicked, this, &MainWindow::refreshData);
    connect(m_btnAdd, &QPushButton::clicked, this, &MainWindow::onAddClicked);
    connect(m_btnEdit, &QPushButton::clicked, this, &MainWindow::onEditClicked);
    connect(m_btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);
    connect(m_btnSearch, &QPushButton::clicked, this, &MainWindow::onSearch);
    connect(&NetworkClient::instance(), &NetworkClient::responseReceived, this, &MainWindow::onServerResponse);
    connect(tabs, &QTabWidget::currentChanged, [this](int index){ if (index == 1) refreshAudit(); });

    refreshData();
}

MainWindow::~MainWindow() {}

void MainWindow::adjustTableHeaders() {
    m_tableView->setColumnHidden(0, true); // Скрываем ID
    m_tableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_tableView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch); // Название тянется
}

void MainWindow::refreshData() {
    QJsonObject req;
    req["type"] = "GET_DOCS_LIST";
    req["user"] = m_currentUser;
    NetworkClient::instance().sendRequest(req);
}

void MainWindow::refreshAudit() {
    if (!m_auditLog) return;
    QJsonObject req;
    req["type"] = "GET_AUDIT_LOG";
    req["user"] = m_currentUser;
    NetworkClient::instance().sendRequest(req);
}

void MainWindow::onAddClicked() {
    AddDocDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QJsonObject req;
        req["type"] = "ADD_DOCUMENT";
        req["user"] = m_currentUser;
        req["doc"] = dialog.getDocData();
        NetworkClient::instance().sendRequest(req);
    }
}

void MainWindow::onEditClicked() {
    QModelIndex proxyIndex = m_tableView->selectionModel()->currentIndex();
    if (!proxyIndex.isValid()) return;
    int row = static_cast<QSortFilterProxyModel*>(m_tableView->model())->mapToSource(proxyIndex).row();

    QJsonObject doc;
    doc["id"] = m_model->index(row, 0).data().toInt();
    doc["number"] = m_model->index(row, 1).data().toString();
    doc["title"] = m_model->index(row, 2).data().toString();
    doc["category"] = m_model->index(row, 3).data().toString();
    doc["date"] = m_model->index(row, 4).data().toString();
    doc["status"] = m_model->index(row, 5).data().toString();

    EditDocDialog dialog(doc, this);
    if (dialog.exec() == QDialog::Accepted) {
        QJsonObject updated = dialog.getDocData();
        updated["id"] = doc["id"];
        QJsonObject req;
        req["type"] = "UPDATE_DOCUMENT";
        req["user"] = m_currentUser;
        req["doc"] = updated;
        NetworkClient::instance().sendRequest(req);
    }
}

void MainWindow::onDeleteClicked() {
    QModelIndex proxyIndex = m_tableView->selectionModel()->currentIndex();
    if (!proxyIndex.isValid()) return;
    int row = static_cast<QSortFilterProxyModel*>(m_tableView->model())->mapToSource(proxyIndex).row();
    int id = m_model->index(row, 0).data().toInt();
    
    if (QMessageBox::question(this, "Удаление", "Удалить выбранную запись?") == QMessageBox::Yes) {
        QJsonObject req;
        req["type"] = "DELETE_DOCUMENT";
        req["id"] = id;
        req["user"] = m_currentUser;
        NetworkClient::instance().sendRequest(req);
    }
}

void MainWindow::onSearch() {
    QJsonObject req;
    req["type"] = "SEARCH_DOCS";
    req["query"] = m_searchEdit->text().trimmed();
    req["user"] = m_currentUser;
    NetworkClient::instance().sendRequest(req);
}

void MainWindow::onServerResponse(const QJsonObject& json) {
    QString type = json["type"].toString();
    QString status = json["status"].toString();

    if (status == "OK") {
        if (type == "ADD_DOCUMENT" || type == "DELETE_DOCUMENT" || type == "UPDATE_DOCUMENT") {
            refreshData();
            return;
        }

        if (type == "GET_DOCS_LIST" || type == "SEARCH_DOCS") {
            m_model->setData(json["data"].toArray());
            adjustTableHeaders();
        } 
        else if (type == "GET_AUDIT_LOG") {
            QJsonArray logs = json["data"].toArray();
            m_auditLog->clear();
            for (const QJsonValue& v : logs) {
                QJsonObject l = v.toObject();
                QString action = l["action"].toString();
                QString user = l["user"].toString();
                
                // РАСКРАШИВАЕМ АУДИТ
                QString color = "#ffffff"; // По умолчанию белый
                if (action == "УДАЛЕНИЕ") color = "#ff4d4d";     // Ярко-красный
                else if (action == "ДОБАВЛЕНИЕ") color = "#2ecc71"; // Зеленый
                else if (action == "ИЗМЕНЕНИЕ") color = "#f1c40f";  // Желтый
                else if (action == "ВХОД") color = "#3498db";      // Синий
                else if (action == "РЕГИСТРАЦИЯ") color = "#9b59b6"; // Фиолетовый

                m_auditLog->append(QString("<span style='color: #7f8c8d;'>[%1]</span> <b style='color: #3498db;'>%2</b>: "
                                           "<span style='color: %3; font-weight: bold;'>%4</span> | %5")
                                   .arg(l["timestamp"].toString(), user, color, action, l["details"].toString()));
            }
        }
    } else {
        QMessageBox::critical(this, "Ошибка", json["message"].toString());
    }
}