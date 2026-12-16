#include "MainWindow.h"
#include "ContactDialog.h"
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QToolBar>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QAbstractItemView>
#include <QStringList>
#include <QWidget>
#include <QLabel>
#include <QInputDialog>
#include <QDate>
#include "../search/SearchCriteria.h"
#include "../search/SortField.h"

MainWindow::MainWindow(std::shared_ptr<IContactRepository> repo, QWidget* parent)
    : QMainWindow(parent), repository(std::move(repo)),
      service(new ContactService(repository))
{
    setWindowTitle("Телефонный справочник");
    resize(1050, 620);
    auto* central = new QWidget(this); auto* layout = new QVBoxLayout(central);
    auto* top = new QHBoxLayout;
    search = new QLineEdit(this); search->setPlaceholderText("Поиск по имени, фамилии, адресу, email или телефону...");
    auto* find = new QPushButton("Найти", this);
    auto* all = new QPushButton("Сбросить", this);
    top->addWidget(search); top->addWidget(find); top->addWidget(all);
    layout->addLayout(top);
    auto* tools = new QHBoxLayout;
    auto* add = new QPushButton("Добавить", this);
    auto* edit = new QPushButton("Изменить", this);
    auto* del = new QPushButton("Удалить", this);
    sortField = new QComboBox(this);
    sortField->addItems({"Имя","Фамилия","Отчество","Адрес","Дата рождения","Email"});
    auto* sort = new QPushButton("Сортировать", this);
    tools->addWidget(add); tools->addWidget(edit); tools->addWidget(del);
    tools->addSpacing(20); tools->addWidget(new QLabel("Сортировка:", this));
    tools->addWidget(sortField); tools->addWidget(sort);
    layout->addLayout(tools);
    table = new QTableWidget(this);
    table->setColumnCount(8);
    table->setHorizontalHeaderLabels({"ID","Имя","Фамилия","Отчество","Адрес","Дата рождения","Email","Телефоны"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table); setCentralWidget(central);
    connect(add,&QPushButton::clicked,this,&MainWindow::addContact);
    connect(edit,&QPushButton::clicked,this,&MainWindow::editContact);
    connect(del,&QPushButton::clicked,this,&MainWindow::deleteContact);
    connect(find,&QPushButton::clicked,this,&MainWindow::searchContacts);
    connect(all,&QPushButton::clicked,this,[this]{search->clear();refresh();});
    connect(search,&QLineEdit::returnPressed,this,&MainWindow::searchContacts);
    connect(sort,&QPushButton::clicked,this,&MainWindow::sortContacts);
    refresh();
}
std::uint64_t MainWindow::selectedId() const {
    int row=table->currentRow(); if(row<0) return 0;
    return table->item(row,0)->text().toULongLong();
}
void MainWindow::refresh() {
    auto contacts=service->getAllContacts(); table->setRowCount(0);
    for(const Contact& c:contacts) {
        int r=table->rowCount(); table->insertRow(r);
        auto set=[&](int col,const QString& value){table->setItem(r,col,new QTableWidgetItem(value));};
        set(0,QString::number(static_cast<qulonglong>(c.getId())));
        set(1,QString::fromStdString(c.getFirstName())); set(2,QString::fromStdString(c.getLastName()));
        set(3,QString::fromStdString(c.getMiddleName())); set(4,QString::fromStdString(c.getAddress()));
        QString birth;
        if(c.getBirthDate()){auto d=*c.getBirthDate();birth=QDate(d.getYear(),d.getMonth(),d.getDay()).toString("dd.MM.yyyy");}
        set(5,birth); set(6,QString::fromStdString(c.getEmail()));
        QStringList ps; for(const auto& p:c.getPhones())
            ps << QString::fromStdString(PhoneNumber::typeToString(p.getType())+": "+p.getNumber());
        set(7,ps.join("; "));
    }
}
void MainWindow::addContact() {
    ContactDialog d(this); if(d.exec()!=QDialog::Accepted)return;
    std::string error; if(!service->addContact(d.contact(),error))
        QMessageBox::warning(this,"Ошибка",QString::fromStdString(error));
    refresh();
}
void MainWindow::editContact() {
    auto id=selectedId(); if(!id){QMessageBox::information(this,"Изменение","Выберите контакт.");return;}
    Contact c; if(!service->getContactById(id,c))return;
    ContactDialog d(this); d.setContact(c); if(d.exec()!=QDialog::Accepted)return;
    Contact updated=d.contact(); updated.setId(id); std::string error;
    if(!service->updateContact(updated,error)) QMessageBox::warning(this,"Ошибка",QString::fromStdString(error));
    refresh();
}
void MainWindow::deleteContact() {
    auto id=selectedId(); if(!id){QMessageBox::information(this,"Удаление","Выберите контакт.");return;}
    if(QMessageBox::question(this,"Удаление","Удалить выбранный контакт?")==QMessageBox::Yes) {
        if(!service->removeContact(id)) QMessageBox::warning(this,"Ошибка","Не удалось удалить контакт.");
        refresh();
    }
}
void MainWindow::searchContacts() {
    const QString needle = search->text().trimmed();
    if (needle.isEmpty()) { refresh(); return; }

    table->setRowCount(0);
    const auto contacts = service->getAllContacts();
    for (const Contact& c : contacts) {
        QStringList values = {
            QString::fromStdString(c.getFirstName()),
            QString::fromStdString(c.getLastName()),
            QString::fromStdString(c.getMiddleName()),
            QString::fromStdString(c.getAddress()),
            QString::fromStdString(c.getEmail())
        };
        bool matches = false;
        for (const QString& value : values)
            if (value.contains(needle, Qt::CaseInsensitive)) { matches = true; break; }
        for (const auto& p : c.getPhones())
            if (QString::fromStdString(p.getNumber()).contains(needle, Qt::CaseInsensitive))
                matches = true;
        if (!matches) continue;

        int r = table->rowCount(); table->insertRow(r);
        auto set = [&](int col, const QString& value) {
            table->setItem(r, col, new QTableWidgetItem(value));
        };
        set(0, QString::number(static_cast<qulonglong>(c.getId())));
        set(1, QString::fromStdString(c.getFirstName()));
        set(2, QString::fromStdString(c.getLastName()));
        set(3, QString::fromStdString(c.getMiddleName()));
        set(4, QString::fromStdString(c.getAddress()));
        QString birth;
        if (c.getBirthDate()) {
            const Date d = *c.getBirthDate();
            birth = QDate(d.getYear(), d.getMonth(), d.getDay()).toString("dd.MM.yyyy");
        }
        set(5, birth);
        set(6, QString::fromStdString(c.getEmail()));
        QStringList phoneValues;
        for (const auto& p : c.getPhones())
            phoneValues << QString::fromStdString(PhoneNumber::typeToString(p.getType()) +
                                                   ": " + p.getNumber());
        set(7, phoneValues.join("; "));
    }
}
void MainWindow::sortContacts() {
    SortField f=SortField::FirstName;
    switch(sortField->currentIndex()){
    case 1:f=SortField::LastName;break;case 2:f=SortField::MiddleName;break;
    case 3:f=SortField::Address;break;case 4:f=SortField::BirthDate;break;
    case 5:f=SortField::Email;break;default:break;}
    auto contacts=service->sortContacts(f,true); table->setRowCount(0);
    for(const Contact& c:contacts) {
        int r=table->rowCount();table->insertRow(r);
        QString vals[8]={QString::number(static_cast<qulonglong>(c.getId())),
            QString::fromStdString(c.getFirstName()),QString::fromStdString(c.getLastName()),
            QString::fromStdString(c.getMiddleName()),QString::fromStdString(c.getAddress()),"",
            QString::fromStdString(c.getEmail()),""};
        if(c.getBirthDate()){auto d=*c.getBirthDate();vals[5]=QDate(d.getYear(),d.getMonth(),d.getDay()).toString("dd.MM.yyyy");}
        QStringList ps;for(const auto&p:c.getPhones())ps<<QString::fromStdString(p.getNumber());vals[7]=ps.join("; ");
        for(int col=0;col<8;++col)table->setItem(r,col,new QTableWidgetItem(vals[col]));
    }
}
