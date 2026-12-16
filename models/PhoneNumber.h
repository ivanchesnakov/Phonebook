
#ifndef PHONENUMBER_H
#define PHONENUMBER_H

#include <string>

enum class PhoneType
{
    Work,
    Home,
    Official
};

class PhoneNumber
{
private:
    std::string number;
    PhoneType type;

public:
    PhoneNumber();
    PhoneNumber(const std::string& number, PhoneType type);

    std::string getNumber() const;
    void setNumber(const std::string& number);

    PhoneType getType() const;
    void setType(PhoneType type);

    static std::string typeToString(PhoneType type);
    static PhoneType stringToType(const std::string& type);
};

#endif // PHONENUMBER_H
