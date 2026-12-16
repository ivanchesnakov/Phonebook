
#include "PhoneNumber.h"

PhoneNumber::PhoneNumber()
    : number(""), type(PhoneType::Home)
{
}

PhoneNumber::PhoneNumber(const std::string& number, PhoneType type)
    : number(number), type(type)
{
}

std::string PhoneNumber::getNumber() const
{
    return number;
}

void PhoneNumber::setNumber(const std::string& number)
{
    this->number = number;
}

PhoneType PhoneNumber::getType() const
{
    return type;
}

void PhoneNumber::setType(PhoneType type)
{
    this->type = type;
}

std::string PhoneNumber::typeToString(PhoneType type)
{
    switch (type)
    {
        case PhoneType::Work:
            return "Рабочий";

        case PhoneType::Home:
            return "Домашний";

        case PhoneType::Official:
            return "Служебный";
    }

    return "Неизвестный";
}

PhoneType PhoneNumber::stringToType(const std::string& type)
{
    if (type == "Рабочий")
        return PhoneType::Work;

    if (type == "Домашний")
        return PhoneType::Home;

    return PhoneType::Official;
}
