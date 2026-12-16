#include <direct.h>
#include "FileContactRepository.h"
#include <algorithm>
#include <fstream>
#include <limits>
#include <cstdint>
#include <utility>

namespace
{
    template<typename T>
    bool writeValue(std::ofstream& file, const T& value)
    {
        file.write(
            reinterpret_cast<const char*>(&value),
            sizeof(T)
        );

        return file.good();
    }

    template<typename T>
    bool readValue(std::ifstream& file, T& value)
    {
        file.read(
            reinterpret_cast<char*>(&value),
            sizeof(T)
        );

        return file.good();
    }

    bool writeString(std::ofstream& file, const std::string& value)
    {
        std::uint64_t size = value.size();

        return writeValue(file, size) &&
               (size == 0 ||
                (file.write(value.data(), size), file.good()));
    }

    bool readString(std::ifstream& file, std::string& value)
    {
        std::uint64_t size = 0;

        if (!readValue(file, size) || size > 1000000)
            return false;

        value.resize(static_cast<std::size_t>(size));

        if (size > 0)
            file.read(&value[0], static_cast<std::streamsize>(size));

        return file.good();
    }

    bool writeContact(std::ofstream& file, const Contact& contact)
    {
        if (!writeValue(file, contact.getId()))
            return false;

        if (!writeString(file, contact.getFirstName()) ||
            !writeString(file, contact.getLastName()) ||
            !writeString(file, contact.getMiddleName()) ||
            !writeString(file, contact.getAddress()) ||
            !writeString(file, contact.getEmail()))
            return false;

        bool hasDate = contact.getBirthDate().has_value();

        if (!writeValue(file, hasDate))
            return false;

        if (hasDate)
        {
            Date date = contact.getBirthDate().value();

            if (!writeValue(file, date.getDay()) ||
                !writeValue(file, date.getMonth()) ||
                !writeValue(file, date.getYear()))
                return false;
        }

        auto phones = contact.getPhones();

        std::uint64_t phoneCount = phones.size();

        if (!writeValue(file, phoneCount))
            return false;

        for (const PhoneNumber& phone : phones)
        {
            int type = static_cast<int>(phone.getType());

            if (!writeString(file, phone.getNumber()) ||
                !writeValue(file, type))
                return false;
        }

        return true;
    }

    bool readContact(std::ifstream& file, Contact& contact)
    {
        std::uint64_t id = 0;

        std::string firstName;
        std::string lastName;
        std::string middleName;
        std::string address;
        std::string email;

        if (!readValue(file, id) ||
            !readString(file, firstName) ||
            !readString(file, lastName) ||
            !readString(file, middleName) ||
            !readString(file, address) ||
            !readString(file, email))
            return false;

        contact = Contact(id, firstName, lastName, email);

        contact.setMiddleName(middleName);
        contact.setAddress(address);

        bool hasDate = false;

        if (!readValue(file, hasDate))
            return false;

        if (hasDate)
        {
            int day, month, year;

            if (!readValue(file, day) ||
                !readValue(file, month) ||
                !readValue(file, year))
                return false;

            contact.setBirthDate(Date(day, month, year));
        }

        std::uint64_t phoneCount = 0;

        if (!readValue(file, phoneCount) || phoneCount > 10000)
            return false;

        for (std::uint64_t i = 0; i < phoneCount; ++i)
        {
            std::string number;
            int type = 0;

            if (!readString(file, number) ||
                !readValue(file, type) ||
                type < 0 || type > 2)
                return false;

            contact.addPhone(
                PhoneNumber(number, static_cast<PhoneType>(type))
            );
        }

        return true;
    }
}

FileContactRepository::FileContactRepository(
    const std::string& filePath
)
    : filePath(filePath)
{
    // Создаём папку data, если её ещё нет.
    _mkdir("data");
}


std::vector<Contact> FileContactRepository::getAll() const
{
    std::vector<Contact> contacts;

    std::ifstream file(filePath, std::ios::binary);

    if (!file.is_open())
        return contacts;

    const char expectedMagic[4] = {'P', 'D', 'B', '1'};
    char magic[4];

    file.read(magic, 4);

    if (!file.good() ||
        !std::equal(magic, magic + 4, expectedMagic))
        return contacts;

    std::uint64_t count = 0;

    if (!readValue(file, count) || count > 1000000)
        return {};

    for (std::uint64_t i = 0; i < count; ++i)
    {
        Contact contact;

        if (!readContact(file, contact))
            return {};

        contacts.push_back(std::move(contact));
    }

    return contacts;
}

bool FileContactRepository::saveAll(
    const std::vector<Contact>& contacts
) const
{
    std::ofstream file(
        filePath,
        std::ios::binary | std::ios::trunc
    );

    if (!file.is_open())
        return false;

    const char magic[4] = {'P', 'D', 'B', '1'};

    file.write(magic, 4);

    std::uint64_t count = contacts.size();

    if (!file.good() || !writeValue(file, count))
        return false;

    for (const Contact& contact : contacts)
    {
        if (!writeContact(file, contact))
            return false;
    }

    return file.good();
}

bool FileContactRepository::add(const Contact& contact)
{
    auto contacts = getAll();

    for (const Contact& existing : contacts)
    {
        if (existing.getId() == contact.getId())
            return false;
    }

    contacts.push_back(contact);

    return saveAll(contacts);
}

bool FileContactRepository::remove(std::uint64_t id)
{
    auto contacts = getAll();

    auto it = std::find_if(
        contacts.begin(),
        contacts.end(),
        [id](const Contact& contact)
        {
            return contact.getId() == id;
        }
    );

    if (it == contacts.end())
        return false;

    contacts.erase(it);

    return saveAll(contacts);
}

bool FileContactRepository::update(const Contact& contact)
{
    auto contacts = getAll();

    for (Contact& existing : contacts)
    {
        if (existing.getId() == contact.getId())
        {
            existing = contact;
            return saveAll(contacts);
        }
    }

    return false;
}

bool FileContactRepository::findById(
    std::uint64_t id,
    Contact& result
) const
{
    auto contacts = getAll();

    for (const Contact& contact : contacts)
    {
        if (contact.getId() == id)
        {
            result = contact;
            return true;
        }
    }

    return false;
}
