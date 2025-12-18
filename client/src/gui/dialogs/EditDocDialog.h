#ifndef EDITDOCDIALOG_H
#define EDITDOCDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>
#include <QJsonObject>

class EditDocDialog : public QDialog
{
    Q_OBJECT
public:
    explicit EditDocDialog(const QJsonObject& docData, QWidget *parent = nullptr);

private slots:
    void onSaveClicked();
    void onServerResponse(const QJsonObject& json);

private:
    int m_docId; // ID документа, который правим
    QLineEdit* m_numberEdit;
    QLineEdit* m_titleEdit;
    QComboBox* m_categoryCombo;
    QDateEdit* m_dateEdit;
    QComboBox* m_statusCombo;
    
    QPushButton* m_saveBtn;
    QPushButton* m_cancelBtn;
};

#endif // EDITDOCDIALOG_H