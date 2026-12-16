
#include "Contact.h"

Contact::Contact()
    : id(0),
      firstName(""),
      lastName(""),
      middleName(""),
      address(""),
      birthDate(std::nullopt),
      email("")
{
}

Contact::Contact(std::uint64_t id,
                 const std::string& firstName,
                 const std::string& lastName,
                 const std::string& email)
    : id(id),
      firstName(firstName),
      lastName(lastName),
      middleName(""),
      address(""),
      birthDate(std::nullopt),
      email(email)
{
}

std::uint64_t Contact::getId() const
{
    return id;
}

void Contact::setId(std::uint64_t id)
{
    this->id = id;
}

std::string Contact::getFirstName() const
{
    return firstName;
}

void Contact::setFirstName(const std::string& firstName)
{
    this->firstName = firstName;
}

std::string Contact::getLastName() const
{
    return lastName;
}

void Contact::setLastName(const std::string& lastName)
{
    this->lastName = lastName;
}

std::string Contact::getMiddleName() const
{
    return middleName;
}

void Contact::setMiddleName(const std::string& middleName)
{
    this->middleName = middleName;
}

std::string Contact::getAddress() const
{
    return address;
}

void Contact::setAddress(const std::string& address)
{
    this->address = address;
}

std::optional<Date> Contact::getBirthDate() const
{
    return birthDate;
}

void Contact::setBirthDate(const Date& birthDate)
{
    this->birthDate = birthDate;
}

void Contact::clearBirthDate()
{
    birthDate.reset();
}

std::string Contact::getEmail() const
{
    return email;
}

void Contact::setEmail(const std::string& email)
{
    this->email = email;
}

std::vector<PhoneNumber> Contact::getPhones() const
{
    return phones;
}

void Contact::setPhones(const std::vector<PhoneNumber>& phones)
{
    this->phones = phones;
}

void Contact::addPhone(const PhoneNumber& phone)
{
    phones.push_back(phone);
}

bool Contact::removePhone(std::size_t index)
{
    if (index >= phones.size())
        return false;

    phones.erase(phones.begin() + index);
    return true;
}
