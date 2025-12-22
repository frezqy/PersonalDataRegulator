SELECT id, user_login, action, details, created_at 
FROM audit_log 
ORDER BY created_at DESC 
LIMIT 100; -- Показываем последние 100 действий