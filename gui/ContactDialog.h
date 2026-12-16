#ifndef CONTACTDIALOG_H
#define CONTACTDIALOG_H
#include <QDialog>
#include "../models/Contact.h"
class QLineEdit;
class QTextEdit;
class QDateEdit;
class QCheckBox;
class QComboBox;
class ContactDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ContactDialog(QWidget* parent = nullptr);
    void setContact(const Contact& contact);
    Contact contact() const;
private:
    QLineEdit *firstName, *lastName, *middleName, *address, *email;
    QTextEdit *phones;
    QDateEdit *birthDate;
    QCheckBox *hasBirthDate;
};
#endif
