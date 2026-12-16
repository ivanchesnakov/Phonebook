#include "ContactDialog.h"
#include <QLineEdit>
#include <QTextEdit>
#include <QDateEdit>
#include <QCheckBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QLabel>
#include <QMessageBox>
#include <QDate>
#include <QStringList>
#include "../validators/ContactValidator.h"

ContactDialog::ContactDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle("Контакт");
    firstName = new QLineEdit(this); lastName = new QLineEdit(this);
    middleName = new QLineEdit(this); address = new QLineEdit(this);
    email = new QLineEdit(this); phones = new QTextEdit(this);
    phones->setPlaceholderText("Каждый телефон с новой строки: тип;номер\nТип: Рабочий, Домашний или Служебный");
    birthDate = new QDateEdit(QDate::currentDate().addYears(-18), this);
    birthDate->setCalendarPopup(true);
    hasBirthDate = new QCheckBox("Указать дату рождения", this);
    auto* form = new QFormLayout;
    form->addRow("Имя *", firstName); form->addRow("Фамилия *", lastName);
    form->addRow("Отчество", middleName); form->addRow("Адрес", address);
    form->addRow("Email *", email); form->addRow(hasBirthDate, birthDate);
    form->addRow("Телефоны *", phones);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel, this);
    auto* layout = new QVBoxLayout(this); layout->addLayout(form); layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, [this]() {
        Contact c = contact(); std::string error;
        if (!ContactValidator::validateContact(c, error) ||
            !ContactValidator::validateName(c.getFirstName()) ||
            !ContactValidator::validateName(c.getLastName())) {
            QMessageBox::warning(this, "Проверка данных",
                QString::fromStdString(error.empty() ? "Проверьте имя и фамилию." : error));
            return;
        }
        accept();
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void ContactDialog::setContact(const Contact& c)
{
    firstName->setText(QString::fromStdString(c.getFirstName()));
    lastName->setText(QString::fromStdString(c.getLastName()));
    middleName->setText(QString::fromStdString(c.getMiddleName()));
    address->setText(QString::fromStdString(c.getAddress()));
    email->setText(QString::fromStdString(c.getEmail()));
    phones->clear();
    for (const auto& p : c.getPhones())
        phones->append(QString::fromStdString(PhoneNumber::typeToString(p.getType())) + ";" +
                       QString::fromStdString(p.getNumber()));
    if (c.getBirthDate()) {
        const Date d = *c.getBirthDate();
        birthDate->setDate(QDate(d.getYear(), d.getMonth(), d.getDay()));
        hasBirthDate->setChecked(true);
    }
}

Contact ContactDialog::contact() const
{
    Contact c;
    c.setFirstName(firstName->text().trimmed().toStdString());
    c.setLastName(lastName->text().trimmed().toStdString());
    c.setMiddleName(middleName->text().trimmed().toStdString());
    c.setAddress(address->text().trimmed().toStdString());
    c.setEmail(email->text().trimmed().toStdString());
    if (hasBirthDate->isChecked()) {
        QDate d = birthDate->date(); c.setBirthDate(Date(d.day(), d.month(), d.year()));
    }
    std::vector<PhoneNumber> list;
    const QStringList lines = phones->toPlainText().split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        const QStringList parts = line.trimmed().split(';');
        if (parts.size() != 2) continue;
        list.emplace_back(parts[1].trimmed().toStdString(),
                          PhoneNumber::stringToType(parts[0].trimmed().toStdString()));
    }
    c.setPhones(list);
    return c;
}
