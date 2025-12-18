#ifndef ADDDOCDIALOG_H
#define ADDDOCDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>
#include <QJsonObject>

class AddDocDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AddDocDialog(QWidget *parent = nullptr);

private slots:
    void onSaveClicked();
    void onServerResponse(const QJsonObject& json);

private:
    QLineEdit* m_numberEdit;
    QLineEdit* m_titleEdit;
    QComboBox* m_categoryCombo;
    QDateEdit* m_dateEdit;
    QComboBox* m_statusCombo;
    
    QPushButton* m_saveBtn;
    QPushButton* m_cancelBtn;
};

#endif // ADDDOCDIALOG_H