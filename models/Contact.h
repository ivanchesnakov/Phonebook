
#ifndef CONTACT_H
#define CONTACT_H

#include <string>
#include <vector>
#include <cstdint>
#include <optional>

#include "PhoneNumber.h"
#include "Date.h"

class Contact
{
private:
    std::uint64_t id;
    std::string firstName;
    std::string lastName;
    std::string middleName;
    std::string address;
    std::optional<Date> birthDate;
    std::string email;
    std::vector<PhoneNumber> phones;

public:
    Contact();

    Contact(std::uint64_t id,
            const std::string& firstName,
            const std::string& lastName,
            const std::string& email);

    std::uint64_t getId() const;
    void setId(std::uint64_t id);

    std::string getFirstName() const;
    void setFirstName(const std::string& firstName);

    std::string getLastName() const;
    void setLastName(const std::string& lastName);

    std::string getMiddleName() const;
    void setMiddleName(const std::string& middleName);

    std::string getAddress() const;
    void setAddress(const std::string& address);

    std::optional<Date> getBirthDate() const;
    void setBirthDate(const Date& birthDate);
    void clearBirthDate();

    std::string getEmail() const;
    void setEmail(const std::string& email);

    std::vector<PhoneNumber> getPhones() const;
    void setPhones(const std::vector<PhoneNumber>& phones);

    void addPhone(const PhoneNumber& phone);
    bool removePhone(std::size_t index);
};

#endif // CONTACT_H

