
#ifndef CONTACTSERVICE_H
#define CONTACTSERVICE_H

#include "../models/Contact.h"
#include "../repositories/IContactRepository.h"
#include "../search/SearchCriteria.h"
#include "../search/SortField.h"

#include <memory>
#include <vector>
#include <string>
#include <cstdint>

class ContactService
{
private:
    std::shared_ptr<IContactRepository> repository;
    std::uint64_t nextId;

    void updateNextId();

public:
    explicit ContactService(
        std::shared_ptr<IContactRepository> repository
    );

    bool addContact(Contact contact, std::string& errorMessage);

    bool removeContact(std::uint64_t id);

    bool updateContact(
        const Contact& contact,
        std::string& errorMessage
    );

    std::vector<Contact> getAllContacts() const;

    bool getContactById(std::uint64_t id, Contact& result) const;

    std::vector<Contact> searchContacts(
        const SearchCriteria& criteria
    ) const;

    std::vector<Contact> sortContacts(
        SortField field,
        bool ascending = true
    ) const;
};

#endif // CONTACTSERVICE_H

