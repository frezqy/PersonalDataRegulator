#include <QApplication>
#include "gui/MainWindow.h"
#include "gui/dialogs/AuthDialog.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    AuthDialog auth;
    if (auth.exec() == QDialog::Accepted) {
        
        // Получаем роль и передаем в главное окно
        QString role = auth.getRole();
        
        // Создаем окно с учетом прав доступа
        MainWindow w(role);
        w.show();

        return a.exec();
    }

    return 0;
}