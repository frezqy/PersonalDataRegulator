# Файл конфигурации проекта Клиента (GUI)
# Тип: Оконное приложение (не консоль)
TEMPLATE = app
CONFIG += c++17
QT += core gui widgets network

# Имя итогового файла
TARGET = PdRegulatorClient

# Куда класть готовый бинарник
DESTDIR = $$PWD/bin

# Добавляем все папки, где лежат наши заголовки (.h)
INCLUDEPATH += $$PWD/src \
               $$PWD/src/gui \
               $$PWD/src/gui/dialogs \
               $$PWD/src/network \
               $$PWD/src/models \
               $$PWD/src/utils \
               $$PWD/../common/include

# Исходные файлы (.cpp)
SOURCES += \
    src/main.cpp \
    src/gui/MainWindow.cpp \
    src/gui/dialogs/AuthDialog.cpp \
    src/network/NetworkClient.cpp \
    src/models/DocsTableModel.cpp \
    src/gui/dialogs/AddDocDialog.cpp \
    src/gui/dialogs/EditDocDialog.cpp \
    src/gui/dialogs/RegistrationDialog.cpp

# Заголовки (.h)
HEADERS += \
    src/gui/MainWindow.h \
    src/gui/dialogs/AuthDialog.h \
    src/network/NetworkClient.h \
    src/models/DocsTableModel.h \
    src/gui/dialogs/AddDocDialog.h \
    src/gui/dialogs/EditDocDialog.h \
    src/gui/dialogs/RegistrationDialog.h \
    src/utils/SettingsManager.h

# Формы интерфейса (.ui) - мы их будем создавать кодом или через дизайнер, 
# но для курсовой лучше прописать, даже если пустые пока
# FORMS += src/gui/MainWindow.ui

