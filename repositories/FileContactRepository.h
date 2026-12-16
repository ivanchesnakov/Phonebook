
#ifndef FILECONTACTREPOSITORY_H
#define FILECONTACTREPOSITORY_H

#include "IContactRepository.h"

#include <string>
#include <vector>
#include <cstdint>

class FileContactRepository : public IContactRepository
{
private:
    std::string filePath;

    bool saveAll(const std::vector<Contact>& contacts) const;

public:
    explicit FileContactRepository(
        const std::string& filePath
    );

    bool add(const Contact& contact) override;

    bool remove(std::uint64_t id) override;

    bool update(const Contact& contact) override;

    std::vector<Contact> getAll() const override;

    bool findById(
        std::uint64_t id,
        Contact& result
    ) const override;
};

#endif // FILECONTACTREPOSITORY_H

