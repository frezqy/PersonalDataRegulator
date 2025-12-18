#ifndef AUTHDIALOG_H
#define AUTHDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QJsonObject> // <-- Добавлено, чтобы избежать ошибки компиляции

class AuthDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AuthDialog(QWidget *parent = nullptr);
    QString getRole() const { return m_role; }
    QPushButton* m_registerButton;

private slots:
    void onLoginClicked();
    void onServerResponse(const QJsonObject& json);
    void onRegisterClicked();

private:
    QLineEdit* m_loginEdit;
    QLineEdit* m_passwordEdit;
    QPushButton* m_loginButton;
    QLabel* m_statusLabel;
    QString m_role;
};

#endif // AUTHDIALOG_H