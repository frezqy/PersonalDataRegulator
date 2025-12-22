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
    explicit EditDocDialog(const QJsonObject& doc, QWidget *parent = nullptr);
    
    
    QJsonObject getDocData() const;

private slots:
    void onSaveClicked();

private:
    int m_docId;
    QLineEdit *m_numberEdit;
    QLineEdit *m_titleEdit;
    QComboBox *m_categoryCombo;
    QDateEdit *m_dateEdit;
    QComboBox *m_statusCombo;
    QPushButton *m_saveBtn;
    QPushButton *m_cancelBtn;
};

#endif