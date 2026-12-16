
#ifndef CONTACTVALIDATOR_H
#define CONTACTVALIDATOR_H

#include <string>

#include "../models/Contact.h"

class ContactValidator
{
public:
    static std::string trim(const std::string& value);

    static bool validateName(const std::string& value);
    static bool validatePhone(const std::string& value);
    static bool validateEmail(const std::string& value);
    static bool validateAddress(const std::string& value);
    static bool validateBirthDate(const Date& date);

    static bool validateContact(
        const Contact& contact,
        std::string& errorMessage
    );
};

#endif // CONTACTVALIDATOR_H
