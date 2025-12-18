#!/bin/bash

# 1. Убиваем старый сервер, если он висит
killall -9 PdRegulatorServer 2>/dev/null

echo "--- Запуск Системы Регулирования ПДн ---"

# 2. Переходим в папку сервера и запускаем его в фоне (&)
cd server
./bin/PdRegulatorServer &
SERVER_PID=$! # Запоминаем ID процесса сервера
cd ..

echo "Сервер запущен (PID: $SERVER_PID). Ждем 2 секунды..."
sleep 2

# 3. Запускаем клиент
cd client
./bin/PdRegulatorClient

# 4. Когда клиент закроется, убиваем сервер автоматически
echo "Клиент закрыт. Останавливаем сервер..."
kill $SERVER_PID