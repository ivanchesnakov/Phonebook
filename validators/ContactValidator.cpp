#include <codecvt>
#include <locale>
#include <iostream>
#include "ContactValidator.h"
#include <string>
#include <regex>
#include <algorithm>
#include <cctype>

std::string ContactValidator::trim(const std::string& value)
{
    const std::string whitespace = " \t\n\r";

    std::size_t start = value.find_first_not_of(whitespace);

    if (start == std::string::npos)
        return "";

    std::size_t end = value.find_last_not_of(whitespace);

    return value.substr(start, end - start + 1);
}




bool ContactValidator::validateName(const std::string& value)
{
    std::string text = trim(value);

    if (text.empty())
        return false;

    try
    {
        std::wstring_convert<
            std::codecvt_utf8<wchar_t>
        > converter;

        std::wstring wideText = converter.from_bytes(text);

        static const std::wregex pattern(
            LR"(^[A-Za-zА-Яа-яЁё][A-Za-zА-Яа-яЁё0-9 -]*[A-Za-zА-Яа-яЁё0-9]?$)"
        );

        return std::regex_match(wideText, pattern);
    }
    catch (...)
    {
        return false;
    }
}


bool ContactValidator::validatePhone(const std::string& value)
{
    std::string text = trim(value);

    static const std::regex pattern(
        R"(^(?:\+7|8)(?:\(\d{3}\)\d{7}|\(\d{3}\)\d{3}-\d{2}-\d{2}|\d{10})$)"
    );

    return std::regex_match(text, pattern);
}

bool ContactValidator::validateEmail(const std::string& value)
{
    std::string text = trim(value);

    text.erase(
        std::remove_if(text.begin(), text.end(),
            [](unsigned char c)
            {
                return std::isspace(c);
            }),
        text.end()
    );

    static const std::regex pattern(
        R"(^[A-Za-z0-9]+@[A-Za-z0-9]+(?:\.[A-Za-z0-9]+)*$)"
    );

    return std::regex_match(text, pattern);
}

bool ContactValidator::validateAddress(const std::string& value)
{
    return !trim(value).empty();
}

bool ContactValidator::validateBirthDate(const Date& date)
{
    return date.isValid() && date.isBeforeCurrentDate();
}

bool ContactValidator::validateContact(
    const Contact& contact,
    std::string& errorMessage)
{
    std::cout << "Проверка фамилии: "
              << validateName(contact.getLastName()) << std::endl;

    std::cout << "Проверка имени: "
              << validateName(contact.getFirstName()) << std::endl;

    if (!contact.getMiddleName().empty() &&
        !validateName(contact.getMiddleName()))
    {
        errorMessage = "Некорректное отчество.";
        return false;
    }

    if (!validateEmail(contact.getEmail()))
    {
        errorMessage = "Некорректный адрес электронной почты.";
        return false;
    }

    if (contact.getPhones().empty())
    {
        errorMessage = "Необходимо добавить хотя бы один телефон.";
        return false;
    }

    for (const PhoneNumber& phone : contact.getPhones())
    {
        if (!validatePhone(phone.getNumber()))
        {
            errorMessage = "Некорректный номер телефона: "
                           + phone.getNumber();
            return false;
        }
    }

    if (contact.getBirthDate().has_value() &&
        !validateBirthDate(contact.getBirthDate().value()))
    {
        errorMessage = "Некорректная дата рождения.";
        return false;
    }

    errorMessage.clear();
    return true;
}

