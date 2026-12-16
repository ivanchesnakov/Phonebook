
#ifndef ICONTACTREPOSITORY_H
#define ICONTACTREPOSITORY_H

#include <vector>
#include <cstdint>
#include "../models/Contact.h"

class IContactRepository
{
public:
    virtual ~IContactRepository() = default;

    virtual bool add(const Contact& contact) = 0;

    virtual bool remove(std::uint64_t id) = 0;

    virtual bool update(const Contact& contact) = 0;

    virtual std::vector<Contact> getAll() const = 0;

    virtual bool findById(
        std::uint64_t id,
        Contact& result
    ) const = 0;
};

#endif // ICONTACTREPOSITORY_H

