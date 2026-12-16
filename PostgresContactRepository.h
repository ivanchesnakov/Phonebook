#ifndef POSTGRESCONTACTREPOSITORY_H
#define POSTGRESCONTACTREPOSITORY_H

#include "IContactRepository.h"
#include <QSqlDatabase>
#include <QString>

class PostgresContactRepository : public IContactRepository
{
public:
    explicit PostgresContactRepository(const QString& connectionName = "phonebook_connection");
    ~PostgresContactRepository() override;

    bool connectToDatabase(const QString& host, int port,
                           const QString& database, const QString& user,
                           const QString& password, QString& error);
    bool initializeSchema(QString& error);

    bool add(const Contact& contact) override;
    bool remove(std::uint64_t id) override;
    bool update(const Contact& contact) override;
    std::vector<Contact> getAll() const override;
    bool findById(std::uint64_t id, Contact& result) const override;

private:
    QSqlDatabase db;
    QString connectionName;
    bool loadPhones(Contact& contact) const;
    bool savePhones(const Contact& contact) const;
};

#endif
