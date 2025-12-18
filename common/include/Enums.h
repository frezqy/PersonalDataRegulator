#ifndef ENUMS_H
#define ENUMS_H

// Типы запросов между Клиентом и Сервером
enum class CommandType {
    AUTH_REQUEST,       // Запрос на вход
    AUTH_RESPONSE,      // Ответ на вход
    GET_DOCS_LIST,      // Получить список документов
    ADD_DOCUMENT,       // Добавить документ
    UPDATE_DOCUMENT,    // Обновить документ
    DELETE_DOCUMENT     // Удалить документ
};

// Роли пользователей (совпадают с БД)
enum class UserRole {
    ADMIN = 1,
    INSPECTOR = 2,
    VIEWER = 3
};

#endif // ENUMS_H