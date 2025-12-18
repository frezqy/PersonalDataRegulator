-- Очистка старых таблиц, если есть
DROP TABLE IF EXISTS regulatory_acts;
DROP TABLE IF EXISTS users;

-- 1. Таблица Пользователей
CREATE TABLE users (
    id SERIAL PRIMARY KEY,
    login VARCHAR(50) UNIQUE NOT NULL,    -- Важно: login, а не username
    password_hash VARCHAR(255) NOT NULL,
    full_name VARCHAR(100),
    role_id INTEGER DEFAULT 1,            -- 1 = user, 2 = admin
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 2. Таблица Нормативных Актов (Строго под C++ код)
CREATE TABLE regulatory_acts (
    id SERIAL PRIMARY KEY,                -- Числовой ID
    doc_number VARCHAR(50) NOT NULL,      -- Соответствует :num
    title TEXT NOT NULL,                  -- Соответствует :title
    category VARCHAR(100),                -- Соответствует :cat
    publication_date DATE,                -- Соответствует :date
    status VARCHAR(50),                   -- Соответствует :status
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 3. Данные по умолчанию (Админ)
-- Сразу вставляем хеш пароля (admin123), чтобы не мучиться с консолью потом
INSERT INTO users (login, password_hash, full_name, role_id) 
VALUES ('admin', '240be518fabd2724ddb6f04eeb1da5967448d7e831c08c8fa822809f74c720a9', 'Администратор Системы', 2);

-- 4. Тестовый документ (чтобы таблица не была пустой сразу)
INSERT INTO regulatory_acts (doc_number, title, category, publication_date, status)
VALUES ('ФЗ-152', 'О персональных данных', 'Федеральный закон', '2006-07-27', 'Действует');