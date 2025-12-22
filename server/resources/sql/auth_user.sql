SELECT id, password_hash, role_id 
FROM users 
WHERE login = :login;