#ifndef CONTACT_H
#define CONTACT_H

#include <QString>
#include <QJsonObject>
#include <QJsonDocument>

class Contact
{
public:
    Contact() = default;
    Contact(const QString& name, const QString& surname, const QString& phoneNumber,
            const QString& email, const QString& note) :
        m_name(name), m_surname(surname), m_phoneNumber(phoneNumber), m_email(email),
        m_note(note) {}

    QJsonObject toJson() const;
    static Contact fromJson(const QJsonObject& json);

public:
    QString m_name;
    QString m_surname;
    QString m_phoneNumber;
    QString m_email;
    QString m_note;
};

#endif // CONTACT_H
