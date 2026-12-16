#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <memory>
#include "../services/ContactService.h"
class QTableWidget;
class QLineEdit;
class QComboBox;
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(std::shared_ptr<IContactRepository> repository, QWidget* parent=nullptr);
private:
    std::shared_ptr<IContactRepository> repository;
    std::unique_ptr<ContactService> service;
    QTableWidget* table;
    QLineEdit* search;
    QComboBox* sortField;
    void refresh();
    void addContact();
    void editContact();
    void deleteContact();
    void searchContacts();
    void sortContacts();
    std::uint64_t selectedId() const;
};
#endif
