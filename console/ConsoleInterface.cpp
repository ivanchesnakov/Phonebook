
#include "ConsoleInterface.h"

#include "../validators/ContactValidator.h"

#include <iostream>
#include <limits>
#include <string>
#include <iomanip>
#include <sstream>

ConsoleInterface::ConsoleInterface(ContactService& service)
    : service(service)
{
}

std::string ConsoleInterface::readLine(const std::string& prompt)
{
    std::string value;

    std::cout << prompt;
    std::getline(std::cin, value);

    return value;
}

int ConsoleInterface::readInt(const std::string& prompt)
{
    while (true)
    {
        std::string value = readLine(prompt);
        std::stringstream stream(value);

        int result;
        char extra;

        if (stream >> result && !(stream >> extra))
            return result;

        std::cout << "Ошибка: введите целое число.\n";
    }
}

void ConsoleInterface::showMenu() const
{
    std::cout << "\n====================================\n";
    std::cout << "       ТЕЛЕФОННЫЙ СПРАВОЧНИК\n";
    std::cout << "====================================\n";
    std::cout << "1. Добавить контакт\n";
    std::cout << "2. Удалить контакт\n";
    std::cout << "3. Редактировать контакт\n";
    std::cout << "4. Показать все контакты\n";
    std::cout << "5. Поиск контактов\n";
    std::cout << "6. Сортировка контактов\n";
    std::cout << "0. Выход\n";
    std::cout << "====================================\n";
}

void ConsoleInterface::displayContact(const Contact& contact) const
{
    std::cout << "\n------------------------------------\n";
    std::cout << "ID: " << contact.getId() << '\n';
    std::cout << "Фамилия: " << contact.getLastName() << '\n';
    std::cout << "Имя: " << contact.getFirstName() << '\n';
    std::cout << "Отчество: " << contact.getMiddleName() << '\n';
    std::cout << "Адрес: " << contact.getAddress() << '\n';
    std::cout << "Email: " << contact.getEmail() << '\n';

    if (contact.getBirthDate().has_value())
    {
        const Date& date = contact.getBirthDate().value();

        std::cout << "Дата рождения: "
                  << date.getDay() << "."
                  << date.getMonth() << "."
                  << date.getYear() << '\n';
    }
    else
    {
        std::cout << "Дата рождения: не указана\n";
    }

    std::cout << "Телефоны:\n";

    for (const PhoneNumber& phone : contact.getPhones())
    {
        std::cout << "  "
                  << PhoneNumber::typeToString(phone.getType())
                  << ": "
                  << phone.getNumber() << '\n';
    }

    std::cout << "------------------------------------\n";
}

void ConsoleInterface::addContact()
{
    std::cout << "\n--- ДОБАВЛЕНИЕ КОНТАКТА ---\n";

    Contact contact;

    contact.setLastName(readLine("Фамилия: "));
    contact.setFirstName(readLine("Имя: "));
    contact.setMiddleName(readLine("Отчество (можно пропустить): "));
    contact.setAddress(readLine("Адрес (можно пропустить): "));
    contact.setEmail(readLine("Email: "));

    std::string dateAnswer = readLine(
        "Указать дату рождения? (д/н): "
    );

    if (dateAnswer == "д" || dateAnswer == "Д")
    {
        int day = readInt("День: ");
        int month = readInt("Месяц: ");
        int year = readInt("Год: ");

        contact.setBirthDate(Date(day, month, year));
    }

    bool addMore = true;

    while (addMore)
    {
        std::cout << "\nТип телефона:\n";
        std::cout << "1. Рабочий\n";
        std::cout << "2. Домашний\n";
        std::cout << "3. Служебный\n";

        int type = readInt("Выберите тип: ");

        if (type < 1 || type > 3)
        {
            std::cout << "Некорректный тип телефона.\n";
            continue;
        }

        std::string number = readLine("Номер телефона: ");

        PhoneType phoneType = PhoneType::Work;

        if (type == 2)
            phoneType = PhoneType::Home;
        else if (type == 3)
            phoneType = PhoneType::Official;

        contact.addPhone(PhoneNumber(number, phoneType));

        std::string answer = readLine(
            "Добавить еще один номер? (д/н): "
        );

        addMore = (answer == "д" || answer == "Д");
    }

    std::string errorMessage;

    if (service.addContact(contact, errorMessage))
        std::cout << "Контакт успешно добавлен!\n";
    else
        std::cout << "Ошибка: " << errorMessage << '\n';
}

void ConsoleInterface::removeContact()
{
    std::cout << "\n--- УДАЛЕНИЕ КОНТАКТА ---\n";

    std::uint64_t id = static_cast<std::uint64_t>(
        readInt("Введите ID контакта: ")
    );

    if (service.removeContact(id))
        std::cout << "Контакт удален.\n";
    else
        std::cout << "Контакт не найден.\n";
}

void ConsoleInterface::editContact()
{
    std::cout << "\n--- РЕДАКТИРОВАНИЕ КОНТАКТА ---\n";

    std::uint64_t id = static_cast<std::uint64_t>(
        readInt("Введите ID контакта: ")
    );

    Contact contact;

    if (!service.getContactById(id, contact))
    {
        std::cout << "Контакт не найден.\n";
        return;
    }

    displayContact(contact);

    std::cout << "Введите новые значения.\n";
    std::cout << "Чтобы оставить поле без изменений, нажмите Enter.\n";

    std::string value;

    value = readLine("Фамилия [" + contact.getLastName() + "]: ");
    if (!value.empty())
        contact.setLastName(value);

    value = readLine("Имя [" + contact.getFirstName() + "]: ");
    if (!value.empty())
        contact.setFirstName(value);

    value = readLine("Отчество [" + contact.getMiddleName() + "]: ");
    if (!value.empty())
        contact.setMiddleName(value);

    value = readLine("Адрес [" + contact.getAddress() + "]: ");
    if (!value.empty())
        contact.setAddress(value);

    value = readLine("Email [" + contact.getEmail() + "]: ");
    if (!value.empty())
        contact.setEmail(value);

    std::string errorMessage;

    if (service.updateContact(contact, errorMessage))
        std::cout << "Контакт успешно обновлен.\n";
    else
        std::cout << "Ошибка: " << errorMessage << '\n';
}

void ConsoleInterface::displayContacts() const
{
    std::vector<Contact> contacts = service.getAllContacts();

    if (contacts.empty())
    {
        std::cout << "Справочник пуст.\n";
        return;
    }

    for (const Contact& contact : contacts)
        displayContact(contact);
}

void ConsoleInterface::searchContacts() const
{
    std::cout << "\n--- ПОИСК КОНТАКТОВ ---\n";
    std::cout << "Оставьте поле пустым, если не хотите его учитывать.\n";

    SearchCriteria criteria;

    criteria.lastName = readLine("Фамилия: ");
    criteria.firstName = readLine("Имя: ");
    criteria.middleName = readLine("Отчество: ");
    criteria.address = readLine("Адрес: ");
    criteria.email = readLine("Email: ");
    criteria.phone = readLine("Телефон: ");

    std::vector<Contact> result =
        service.searchContacts(criteria);

    if (result.empty())
    {
        std::cout << "Контакты не найдены.\n";
        return;
    }

    std::cout << "Найдено контактов: " << result.size() << '\n';

    for (const Contact& contact : result)
        displayContact(contact);
}

void ConsoleInterface::sortContacts() const
{
    std::cout << "\n--- СОРТИРОВКА ---\n";
    std::cout << "1. Имя\n";
    std::cout << "2. Фамилия\n";
    std::cout << "3. Отчество\n";
    std::cout << "4. Адрес\n";
    std::cout << "5. Дата рождения\n";
    std::cout << "6. Email\n";

    int choice = readInt("Выберите поле: ");

    if (choice < 1 || choice > 6)
    {
        std::cout << "Неверный выбор.\n";
        return;
    }

    bool ascending =
        readInt("Порядок (1 - по возрастанию, 2 - по убыванию): ") == 1;

    SortField field;

    switch (choice)
    {
        case 1: field = SortField::FirstName; break;
        case 2: field = SortField::LastName; break;
        case 3: field = SortField::MiddleName; break;
        case 4: field = SortField::Address; break;
        case 5: field = SortField::BirthDate; break;
        default: field = SortField::Email; break;
    }

    std::vector<Contact> contacts =
        service.sortContacts(field, ascending);

    for (const Contact& contact : contacts)
        displayContact(contact);
}

void ConsoleInterface::run()
{
    bool running = true;

    while (running)
    {
        showMenu();

        int choice = readInt("Выберите действие: ");

        switch (choice)
        {
            case 1: addContact(); break;
            case 2: removeContact(); break;
            case 3: editContact(); break;
            case 4: displayContacts(); break;
            case 5: searchContacts(); break;
            case 6: sortContacts(); break;

            case 0:
                running = false;
                std::cout << "Работа программы завершена.\n";
                break;

            default:
                std::cout << "Неизвестная команда.\n";
        }
    }
}
