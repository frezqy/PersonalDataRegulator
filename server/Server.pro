# Настройки проекта Сервера
TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
QT += core sql network

# Имя итогового файла (бинарника)
TARGET = PdRegulatorServer

# Куда складывать готовый файл (в папку bin внутри server)
DESTDIR = $$PWD/bin

# Включаем папки с заголовками, чтобы C++ их видел
INCLUDEPATH += $$PWD/src \
               $$PWD/../common/include

# Список всех исходных файлов (.cpp)
SOURCES += \
    src/main.cpp \
    src/database/DbManager.cpp \
    src/database/QueryLoader.cpp \
    src/network/TcpServer.cpp \
    src/network/ClientConnection.cpp \
    src/logic/DocManager.cpp \
    src/utils/Logger.cpp \
    src/utils/PasswordHasher.cpp
    # AuthManager и ServerApp удалены, если их нет в папках

HEADERS += \
    src/database/DbManager.h \
    src/database/QueryLoader.h \
    src/network/TcpServer.h \
    src/network/ClientConnection.h \
    src/logic/DocManager.h \
    src/utils/Logger.h \
    src/utils/PasswordHasher.h