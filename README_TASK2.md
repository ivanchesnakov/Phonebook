# PhoneDirectory — задача 2

## Что добавлено
- Графический интерфейс Qt Widgets.
- Таблица контактов.
- Добавление, редактирование и удаление контактов.
- Поиск по полям контакта и сортировка.
- Реализация `PostgresContactRepository` на Qt SQL.
- Сохранён `FileContactRepository` из задачи 1.
- Выбор хранилища через константу `USE_POSTGRESQL` в `main.cpp`.

## Сборка в Qt Creator 5.14.2
1. Откройте `PhoneDirectory.pro`.
2. Выберите комплект Qt 5.14.2 MinGW 64-bit.
3. Выполните qmake, затем сборку.
4. Для файлового режима оставьте `USE_POSTGRESQL = false`.
5. Для PostgreSQL установите `USE_POSTGRESQL = true`, заполните параметры `DB_HOST`, `DB_PORT`, `DB_NAME`, `DB_USER`, `DB_PASSWORD`.

## Подготовка PostgreSQL
1. Установите PostgreSQL и создайте базу данных `phonebook`.
2. Убедитесь, что для выбранного Qt-комплекта доступен драйвер Qt SQL `QPSQL`.
3. При запуске приложение автоматически создаст таблицы `contacts` и `contact_phones`.
4. Для соединения с сервером должны быть доступны PostgreSQL client libraries (в частности `libpq.dll`) и плагин Qt `qsqlpsql.dll`, собранные для совместимой версии Qt/MinGW.

## Структура БД
`contacts` хранит основные поля контакта. `contact_phones` хранит произвольное число телефонных номеров и связан с `contacts` внешним ключом `ON DELETE CASCADE`.

## Важное замечание
В проекте оставлен исходный файловый репозиторий. При выборе PostgreSQL он не удаляется, а используется альтернативная реализация общего интерфейса `IContactRepository`.
