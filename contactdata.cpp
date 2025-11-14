#include "contactdata.h"

#include <QVBoxLayout>
#include <QRegExpValidator>
#include <QLabel>
#include <QPropertyAnimation>



ContactData::ContactData()
{
    setupUI();
}

void ContactData::updateForm(const Contact &contact)
{
    m_leName->setText(contact.m_name);
    m_leSurname->setText(contact.m_surname);
    m_lePhoneNumber->setText(contact.m_phoneNumber);
    m_leEmail->setText(contact.m_email);
    m_teNote->setText(contact.m_note);
}

void ContactData::clearForm()
{
    m_leName->clear();
    m_leSurname->clear();
    m_lePhoneNumber->clear();
    m_leEmail->clear();
    m_teNote->clear();
}

bool ContactData::validateInput()
{
    bool valid = true;
    const QString styleError = "QLineEdit { border: 2px solid red; background-color: #FFF0F0; }";
    if (!m_leName->text().trimmed().isEmpty()) {
        m_leName->setStyleSheet("");
    } else {
        m_leName->setStyleSheet(styleError);
        valid = false;
    }

    if (!m_leSurname->text().trimmed().isEmpty()) {
        m_leSurname->setStyleSheet("");
    } else {
        m_leSurname->setStyleSheet(styleError);
        valid = false;
    }

    if (!m_lePhoneNumber->text().trimmed().isEmpty()) {
        m_lePhoneNumber->setStyleSheet("");
    } else {
        m_lePhoneNumber->setStyleSheet(styleError);
        valid = false;
    }

    if (!(m_leEmail->text().indexOf('@') == -1)) {
        m_leEmail->setStyleSheet("");
    } else {
        m_leEmail->setStyleSheet(styleError);
        valid = false;
    }

    return valid;
}

Contact ContactData::buildContact() const
{
    Contact contact(m_leName->text(),
                    m_leSurname->text(),
                    m_lePhoneNumber->text(),
                    m_leEmail->text(),
                    m_teNote->toPlainText());
    return contact;
}

void ContactData::slotStartEdit()
{
    clearForm();
    m_leName->setFocus();
}

void ContactData::setupUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    QRegExpValidator *textValidator = new QRegExpValidator(QRegExp("[A-Za-zА-Яа-я\\s]{1,30}"), this);

    // Имя
    layout->addWidget(new QLabel("Имя:"));
    m_leName = new QLineEdit();
    m_leName->setValidator(textValidator);
    layout->addWidget(m_leName);

    // Фамилия
    layout->addWidget(new QLabel("Фамилия:"));
    m_leSurname = new QLineEdit();
    m_leSurname->setValidator(textValidator);
    layout->addWidget(m_leSurname);

    // Номер телефона
    layout->addWidget(new QLabel("Номер телефона:"));
    m_lePhoneNumber = new QLineEdit();
    m_lePhoneNumber->setValidator(new QRegExpValidator(QRegExp("\\+?\\d{1,10}"), this));
    layout->addWidget(m_lePhoneNumber);

    // Почта
    layout->addWidget(new QLabel("Почта:"));
    m_leEmail = new QLineEdit();
    m_leEmail->setValidator(new QRegExpValidator(QRegExp("[A-Za-z\\d\\@\\.]{1,25}"), this));
    layout->addWidget(m_leEmail);

    // Заметки
    layout->addWidget(new QLabel("Заметки:"));
    m_teNote = new QTextEdit();
    m_teNote->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    m_teNote->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    layout->addWidget(m_teNote);
}
