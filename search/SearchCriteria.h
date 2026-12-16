
#ifndef SEARCHCRITERIA_H
#define SEARCHCRITERIA_H

#include <string>

struct SearchCriteria
{
    std::string firstName;
    std::string lastName;
    std::string middleName;
    std::string address;
    std::string email;
    std::string phone;

    bool isEmpty() const
    {
        return firstName.empty() &&
               lastName.empty() &&
               middleName.empty() &&
               address.empty() &&
               email.empty() &&
               phone.empty();
    }
};

#endif // SEARCHCRITERIA_H

