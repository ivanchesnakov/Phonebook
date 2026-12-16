
#ifndef CONSOLEINTERFACE_H
#define CONSOLEINTERFACE_H

#include "../services/ContactService.h"

class ConsoleInterface
{
private:
    ContactService& service;

    void showMenu() const;
    void addContact();
    void removeContact();
    void editContact();
    void displayContacts() const;
    void searchContacts() const;
    void sortContacts() const;

    void displayContact(const Contact& contact) const;

    static std::string readLine(const std::string& prompt);
    static int readInt(const std::string& prompt);

public:
    explicit ConsoleInterface(ContactService& service);

    void run();
};

#endif // CONSOLEINTERFACE_H
