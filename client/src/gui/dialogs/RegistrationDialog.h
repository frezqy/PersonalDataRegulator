#ifndef REGISTRATIONDIALOG_H
#define REGISTRATIONDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QJsonObject>

class RegistrationDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RegistrationDialog(QWidget *parent = nullptr);

private slots:
    void onRegisterClicked();
    void onServerResponse(const QJsonObject& json);

private:
    QLineEdit* m_loginEdit;
    QLineEdit* m_nameEdit;
    QLineEdit* m_passEdit;
    QLineEdit* m_confirmPassEdit;
    
    QPushButton* m_btnRegister;
    QPushButton* m_btnCancel;
    QLabel* m_statusLabel;
};

#endif // REGISTRATIONDIALOG_H