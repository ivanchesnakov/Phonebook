#include <QApplication>
#include <QMessageBox>
#include <QDir>
#include <memory>
#include <string>
#include "repositories/FileContactRepository.h"
#include "repositories/PostgresContactRepository.h"
#include "services/ContactService.h"
#include "gui/MainWindow.h"

// Выберите хранилище здесь:
// true  — PostgreSQL
// false — файл data/contacts.dat
static const bool USE_POSTGRESQL = false;

// Параметры подключения к PostgreSQL.
// Для учебной работы измените значения на свои.
static const QString DB_HOST = "localhost";
static const int DB_PORT = 5432;
static const QString DB_NAME = "phonebook";
static const QString DB_USER = "postgres";
static const QString DB_PASSWORD = "postgres";

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Телефонный справочник");

    try {
        std::shared_ptr<IContactRepository> repository;

        if (USE_POSTGRESQL) {
            auto postgres = std::make_shared<PostgresContactRepository>();
            QString error;
            if (!postgres->connectToDatabase(DB_HOST, DB_PORT, DB_NAME,
                                              DB_USER, DB_PASSWORD, error)) {
                QMessageBox::critical(nullptr, "Ошибка PostgreSQL",
                    "Не удалось подключиться к базе данных:\n" + error +
                    "\n\nПроверьте параметры подключения и наличие драйвера QPSQL.");
                return 1;
            }
            if (!postgres->initializeSchema(error)) {
                QMessageBox::critical(nullptr, "Ошибка базы данных",
                    "Не удалось создать таблицы:\n" + error);
                return 1;
            }
            repository = postgres;
        } else {
            QDir().mkpath("data");
            repository = std::make_shared<FileContactRepository>("data/contacts.dat");
        }

        MainWindow window(repository);
        window.show();
        return app.exec();
    } catch (const std::exception& e) {
        QMessageBox::critical(nullptr, "Критическая ошибка", e.what());
        return 1;
    }
}
