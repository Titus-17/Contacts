#include "contact.h"

QJsonObject Contact::toJson() const {
    QJsonObject obj;
    obj["name"] = m_name;
    obj["surname"] = m_surname;
    obj["phoneNumber"] = m_phoneNumber;
    obj["email"] = m_email;
    obj["note"] = m_note;
    return obj;
}

Contact Contact::fromJson(const QJsonObject& json) {
    Contact contact;
    if (json.contains("name") && json["name"].isString()) {
        contact.m_name = json["name"].toString();
    }
    if (json.contains("surname") && json["surname"].isString()) {
        contact.m_surname = json["surname"].toString();
    }
    if (json.contains("phoneNumber") && json["phoneNumber"].isString()) {
        contact.m_phoneNumber = json["phoneNumber"].toString();
    }
    if (json.contains("email") && json["email"].isString()) {
        contact.m_email = json["email"].toString();
    }
    if (json.contains("note") && json["note"].isString()) {
        contact.m_note = json["note"].toString();
    }
    return contact;
}
