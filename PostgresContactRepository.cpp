#include "PostgresContactRepository.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDate>
#include <QDebug>
#include "../models/Date.h"
#include "../models/PhoneNumber.h"

PostgresContactRepository::PostgresContactRepository(const QString& name)
    : connectionName(name)
{
    if (QSqlDatabase::contains(connectionName))
        db = QSqlDatabase::database(connectionName);
    else {
        db = QSqlDatabase::addDatabase("QPSQL", connectionName);
    }
}

PostgresContactRepository::~PostgresContactRepository()
{
    if (db.isValid()) db.close();
}

bool PostgresContactRepository::connectToDatabase(
    const QString& host, int port, const QString& database,
    const QString& user, const QString& password, QString& error)
{
    db.setHostName(host);
    db.setPort(port);
    db.setDatabaseName(database);
    db.setUserName(user);
    db.setPassword(password);
    if (!db.open()) {
        error = db.lastError().text();
        return false;
    }
    error.clear();
    return true;
}

bool PostgresContactRepository::initializeSchema(QString& error)
{
    QSqlQuery q(db);
    if (!q.exec(
        "CREATE TABLE IF NOT EXISTS contacts ("
        "id BIGINT PRIMARY KEY, first_name TEXT NOT NULL, last_name TEXT NOT NULL,"
        "middle_name TEXT, address TEXT, birth_date DATE, email TEXT NOT NULL)")) {
        error = q.lastError().text(); return false;
    }
    if (!q.exec(
        "CREATE TABLE IF NOT EXISTS contact_phones ("
        "id BIGSERIAL PRIMARY KEY, contact_id BIGINT NOT NULL REFERENCES contacts(id) ON DELETE CASCADE,"
        "phone_number TEXT NOT NULL, phone_type INTEGER NOT NULL)")) {
        error = q.lastError().text(); return false;
    }
    error.clear(); return true;
}

bool PostgresContactRepository::savePhones(const Contact& c) const
{
    QSqlQuery del(db);
    del.prepare("DELETE FROM contact_phones WHERE contact_id = :id");
    del.bindValue(":id", QVariant::fromValue<qlonglong>(static_cast<qlonglong>(c.getId())));
    if (!del.exec()) return false;

    for (const PhoneNumber& p : c.getPhones()) {
        QSqlQuery ins(db);
        ins.prepare("INSERT INTO contact_phones(contact_id, phone_number, phone_type) "
                    "VALUES(:id, :number, :type)");
        ins.bindValue(":id", QVariant::fromValue<qlonglong>(static_cast<qlonglong>(c.getId())));
        ins.bindValue(":number", QString::fromStdString(p.getNumber()));
        ins.bindValue(":type", static_cast<int>(p.getType()));
        if (!ins.exec()) return false;
    }
    return true;
}

bool PostgresContactRepository::loadPhones(Contact& c) const
{
    QSqlQuery q(db);
    q.prepare("SELECT phone_number, phone_type FROM contact_phones WHERE contact_id=:id ORDER BY id");
    q.bindValue(":id", QVariant::fromValue<qlonglong>(static_cast<qlonglong>(c.getId())));
    if (!q.exec()) return false;
    std::vector<PhoneNumber> phones;
    while (q.next()) {
        PhoneType type = static_cast<PhoneType>(q.value(1).toInt());
        phones.emplace_back(q.value(0).toString().toStdString(), type);
    }
    c.setPhones(phones);
    return true;
}

bool PostgresContactRepository::add(const Contact& c)
{
    if (!db.isOpen()) return false;
    if (!db.transaction()) return false;
    QSqlQuery q(db);
    q.prepare("INSERT INTO contacts(id,first_name,last_name,middle_name,address,birth_date,email) "
              "VALUES(:id,:first,:last,:middle,:address,:birth,:email)");
    q.bindValue(":id", QVariant::fromValue<qlonglong>(static_cast<qlonglong>(c.getId())));
    q.bindValue(":first", QString::fromStdString(c.getFirstName()));
    q.bindValue(":last", QString::fromStdString(c.getLastName()));
    q.bindValue(":middle", QString::fromStdString(c.getMiddleName()));
    q.bindValue(":address", QString::fromStdString(c.getAddress()));
    if (c.getBirthDate()) {
        const Date d = *c.getBirthDate();
        q.bindValue(":birth", QDate(d.getYear(), d.getMonth(), d.getDay()));
    } else q.bindValue(":birth", QVariant());
    q.bindValue(":email", QString::fromStdString(c.getEmail()));
    if (!q.exec() || !savePhones(c)) { db.rollback(); return false; }
    return db.commit();
}

bool PostgresContactRepository::remove(std::uint64_t id)
{
    QSqlQuery q(db);
    q.prepare("DELETE FROM contacts WHERE id=:id");
    q.bindValue(":id", QVariant::fromValue<qlonglong>(static_cast<qlonglong>(id)));
    return q.exec() && q.numRowsAffected() > 0;
}

bool PostgresContactRepository::update(const Contact& c)
{
    if (!db.transaction()) return false;
    QSqlQuery q(db);
    q.prepare("UPDATE contacts SET first_name=:first,last_name=:last,middle_name=:middle,"
              "address=:address,birth_date=:birth,email=:email WHERE id=:id");
    q.bindValue(":id", QVariant::fromValue<qlonglong>(static_cast<qlonglong>(c.getId())));
    q.bindValue(":first", QString::fromStdString(c.getFirstName()));
    q.bindValue(":last", QString::fromStdString(c.getLastName()));
    q.bindValue(":middle", QString::fromStdString(c.getMiddleName()));
    q.bindValue(":address", QString::fromStdString(c.getAddress()));
    if (c.getBirthDate()) {
        const Date d = *c.getBirthDate();
        q.bindValue(":birth", QDate(d.getYear(), d.getMonth(), d.getDay()));
    } else q.bindValue(":birth", QVariant());
    q.bindValue(":email", QString::fromStdString(c.getEmail()));
    if (!q.exec() || q.numRowsAffected() == 0 || !savePhones(c)) {
        db.rollback(); return false;
    }
    return db.commit();
}

std::vector<Contact> PostgresContactRepository::getAll() const
{
    std::vector<Contact> result;
    QSqlQuery q(db);
    if (!q.exec("SELECT id,first_name,last_name,middle_name,address,birth_date,email "
                "FROM contacts ORDER BY id")) return result;
    while (q.next()) {
        Contact c(static_cast<std::uint64_t>(q.value(0).toLongLong()),
                  q.value(1).toString().toStdString(),
                  q.value(2).toString().toStdString(),
                  q.value(6).toString().toStdString());
        c.setMiddleName(q.value(3).toString().toStdString());
        c.setAddress(q.value(4).toString().toStdString());
        if (!q.value(5).isNull()) {
            QDate d = q.value(5).toDate();
            c.setBirthDate(Date(d.day(), d.month(), d.year()));
        }
        if (loadPhones(c)) result.push_back(c);
    }
    return result;
}

bool PostgresContactRepository::findById(std::uint64_t id, Contact& result) const
{
    QSqlQuery q(db);
    q.prepare("SELECT id,first_name,last_name,middle_name,address,birth_date,email "
              "FROM contacts WHERE id=:id");
    q.bindValue(":id", QVariant::fromValue<qlonglong>(static_cast<qlonglong>(id)));
    if (!q.exec() || !q.next()) return false;
    result = Contact(static_cast<std::uint64_t>(q.value(0).toLongLong()),
                     q.value(1).toString().toStdString(),
                     q.value(2).toString().toStdString(),
                     q.value(6).toString().toStdString());
    result.setMiddleName(q.value(3).toString().toStdString());
    result.setAddress(q.value(4).toString().toStdString());
    if (!q.value(5).isNull()) {
        QDate d = q.value(5).toDate();
        result.setBirthDate(Date(d.day(), d.month(), d.year()));
    }
    return loadPhones(result);
}
