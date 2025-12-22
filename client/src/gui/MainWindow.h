#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QJsonObject>
#include "models/DocsTableModel.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(const QString& userLogin, const QString& userRole, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void refreshData();
    void refreshAudit();
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onSearch();
    void onServerResponse(const QJsonObject& json);

private:
    void adjustTableHeaders(); 
    
    QString m_currentUser;
    QTableView *m_tableView;
    DocsTableModel *m_model;
    
    QPushButton *m_btnAdd, *m_btnEdit, *m_btnDelete, *m_btnRefresh, *m_btnSearch;
    QLineEdit *m_searchEdit;
    QTextEdit *m_auditLog;
};

#endif