#ifndef ADDDOCDIALOG_H
#define ADDDOCDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>
#include <QJsonObject>

class AddDocDialog : public QDialog {
    Q_OBJECT
public:
    explicit AddDocDialog(QWidget *parent = nullptr);
    QJsonObject getDocData() const; // Только объявление!

private:
    QLineEdit *m_numberEdit, *m_titleEdit;
    QComboBox *m_categoryCombo, *m_statusCombo;
    QDateEdit *m_dateEdit;
    QPushButton *m_saveBtn, *m_cancelBtn;
};
#endif