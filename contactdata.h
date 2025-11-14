#ifndef CONTACTDATA_H
#define CONTACTDATA_H

#include <QWidget>
#include <QLineEdit>
#include <QTextEdit>
#include "contact.h"

class ContactData : public QWidget
{
    Q_OBJECT
public:
    ContactData();
    void setContact(const Contact& contact) {m_contact = contact; }
    void updateForm(const Contact& contact);
    void clearForm();
    bool validateInput();
    Contact buildContact() const;

signals:
    void signalNewContact(Contact&);

public slots:
    void slotStartEdit();

private:
    void setupUI();

    Contact   m_contact;
    QLineEdit *m_leName;
    QLineEdit *m_leSurname;
    QLineEdit *m_lePhoneNumber;
    QLineEdit *m_leEmail;
    QTextEdit *m_teNote;
};

#endif // CONTACTDATAFORM_H
