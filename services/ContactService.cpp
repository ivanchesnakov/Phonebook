
#include "ContactService.h"
#include "../validators/ContactValidator.h"
#include <utility>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <optional>

namespace
{
    std::string normalize(const std::string& value)
    {
        std::string result = ContactValidator::trim(value);

        std::transform(
            result.begin(),
            result.end(),
            result.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(std::tolower(c));
            }
        );

        return result;
    }

    bool containsText(
        const std::string& source,
        const std::string& search
    )
    {
        if (search.empty())
            return true;

        return normalize(source).find(normalize(search))
               != std::string::npos;
    }
}

ContactService::ContactService(
    std::shared_ptr<IContactRepository> repository
)
    : repository(std::move(repository)),
      nextId(1)
{
    if (!this->repository)
        throw std::invalid_argument("Хранилище не задано.");

    updateNextId();
}

void ContactService::updateNextId()
{
    nextId = 1;

    for (const Contact& contact : repository->getAll())
    {
        if (contact.getId() >= nextId)
            nextId = contact.getId() + 1;
    }
}

bool ContactService::addContact(
    Contact contact,
    std::string& errorMessage
)
{
    contact.setFirstName(ContactValidator::trim(contact.getFirstName()));
    contact.setLastName(ContactValidator::trim(contact.getLastName()));
    contact.setMiddleName(ContactValidator::trim(contact.getMiddleName()));
    contact.setAddress(ContactValidator::trim(contact.getAddress()));
    contact.setEmail(ContactValidator::trim(contact.getEmail()));

    if (!ContactValidator::validateContact(contact, errorMessage))
        return false;


    contact.setId(nextId);

    if (!repository->add(contact))
    {
        errorMessage = "Не удалось сохранить контакт.";
        return false;
    }

    ++nextId;
    errorMessage.clear();

    return true;
}

bool ContactService::removeContact(std::uint64_t id)
{
    return repository->remove(id);
}

bool ContactService::updateContact(
    const Contact& contact,
    std::string& errorMessage
)
{
    Contact updated = contact;

    updated.setFirstName(ContactValidator::trim(updated.getFirstName()));
    updated.setLastName(ContactValidator::trim(updated.getLastName()));
    updated.setMiddleName(ContactValidator::trim(updated.getMiddleName()));
    updated.setAddress(ContactValidator::trim(updated.getAddress()));
    updated.setEmail(ContactValidator::trim(updated.getEmail()));

    if (!ContactValidator::validateContact(updated, errorMessage))
        return false;

    Contact existing;

    if (!repository->findById(updated.getId(), existing))
    {
        errorMessage = "Контакт не найден.";
        return false;
    }

    if (!repository->update(updated))
    {
        errorMessage = "Не удалось обновить контакт.";
        return false;
    }

    errorMessage.clear();
    return true;
}

std::vector<Contact> ContactService::getAllContacts() const
{
    return repository->getAll();
}

bool ContactService::getContactById(
    std::uint64_t id,
    Contact& result
) const
{
    return repository->findById(id, result);
}

std::vector<Contact> ContactService::searchContacts(
    const SearchCriteria& criteria
) const
{
    std::vector<Contact> result;

    for (const Contact& contact : repository->getAll())
    {
        bool matches =
            containsText(contact.getFirstName(), criteria.firstName) &&
            containsText(contact.getLastName(), criteria.lastName) &&
            containsText(contact.getMiddleName(), criteria.middleName) &&
            containsText(contact.getAddress(), criteria.address) &&
            containsText(contact.getEmail(), criteria.email);

        if (!matches)
            continue;

        if (!criteria.phone.empty())
        {
            bool phoneMatches = false;

            for (const PhoneNumber& phone : contact.getPhones())
            {
                if (containsText(phone.getNumber(), criteria.phone))
                {
                    phoneMatches = true;
                    break;
                }
            }

            if (!phoneMatches)
                continue;
        }

        result.push_back(contact);
    }

    return result;
}

std::vector<Contact> ContactService::sortContacts(
    SortField field,
    bool ascending
) const
{
    std::vector<Contact> contacts = repository->getAll();

    auto compare = [field, ascending](
        const Contact& a,
        const Contact& b)
    {
        bool result = false;

        switch (field)
        {
            case SortField::FirstName:
                result = normalize(a.getFirstName()) <
                         normalize(b.getFirstName());
                break;

            case SortField::LastName:
                result = normalize(a.getLastName()) <
                         normalize(b.getLastName());
                break;

            case SortField::MiddleName:
                result = normalize(a.getMiddleName()) <
                         normalize(b.getMiddleName());
                break;

            case SortField::Address:
                result = normalize(a.getAddress()) <
                         normalize(b.getAddress());
                break;

            case SortField::Email:
                result = normalize(a.getEmail()) <
                         normalize(b.getEmail());
                break;

            case SortField::BirthDate:
            {
                auto dateA = a.getBirthDate();
                auto dateB = b.getBirthDate();

                if (!dateA || !dateB)
                    return ascending ? !dateA && dateB
                                     : dateA && !dateB;

                const Date& x = *dateA;
                const Date& y = *dateB;

                result = x.getYear() != y.getYear()
                    ? x.getYear() < y.getYear()
                    : (x.getMonth() != y.getMonth()
                        ? x.getMonth() < y.getMonth()
                        : x.getDay() < y.getDay());

                break;
            }
        }

        return ascending ? result :
            (field == SortField::BirthDate
                ? !result
                : false);
    };

    std::stable_sort(contacts.begin(), contacts.end(),
        [field, ascending, &compare](const Contact& a, const Contact& b)
        {
            if (field == SortField::BirthDate)
            {
                auto da = a.getBirthDate();
                auto db = b.getBirthDate();

                if (!da || !db)
                {
                    if (!da && !db)
                        return false;

                    return ascending ? !da && db : da && !db;
                }

                return compare(a, b);
            }

            if (compare(a, b))
                return true;

            auto reverse = [field](const Contact& x, const Contact& y)
            {
                switch (field)
                {
                    case SortField::FirstName:
                        return normalize(y.getFirstName()) <
                               normalize(x.getFirstName());
                    case SortField::LastName:
                        return normalize(y.getLastName()) <
                               normalize(x.getLastName());
                    case SortField::MiddleName:
                        return normalize(y.getMiddleName()) <
                               normalize(x.getMiddleName());
                    case SortField::Address:
                        return normalize(y.getAddress()) <
                               normalize(x.getAddress());
                    case SortField::Email:
                        return normalize(y.getEmail()) <
                               normalize(x.getEmail());
                    default:
                        return false;
                }
            };

            return !ascending && reverse(a, b);
        });

    return contacts;
}

