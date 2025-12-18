#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QJsonObject>
#include "../models/DocsTableModel.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // Обновленный конструктор
    explicit MainWindow(const QString& userRole, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void refreshData();
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onSearch();
    void onServerResponse(const QJsonObject& json);

private:
    QTableView* m_tableView;
    DocsTableModel* m_model;
    
    QPushButton* m_btnRefresh;
    QPushButton* m_btnAdd;
    QPushButton* m_btnEdit;
    QPushButton* m_btnDelete;
    
    QLineEdit* m_searchEdit;
    QPushButton* m_btnSearch;
};

#endif // MAINWINDOW_H