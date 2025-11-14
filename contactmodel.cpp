#include "contactmodel.h"

#include <QJsonArray>
#include <QDateTime>
#include <QFile>
#include <QDebug>

ContactModel::ContactModel(QObject *parent)
{
    m_contacts = loadJSON(DEFAULT_JSON_FILENAME);
    if (m_contacts.empty()) {
        qDebug() << "Инициалзация тестовых контактов";
        initSomeTestContacts();
    }
}

ContactModel::~ContactModel()
{
    qDebug() << "Контакты сохранены";
    saveJSON(DEFAULT_JSON_FILENAME);
}

int ContactModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return m_contacts.size();
}

QVariant ContactModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_contacts.size())
        return QVariant();

    const Contact &contact = m_contacts.at(index.row());

    switch (role) {
    case Qt::DisplayRole:
        return QString(contact.m_name + " " + contact.m_surname);
    case Qt::ToolTipRole:
        return QString(contact.m_name + " " + contact.m_surname);
    default:
        break;
    }

    return QVariant();
}

Contact ContactModel::getContact(int index) const
{
    return m_contacts[index];
}

bool ContactModel::findContactByName(const QString& name, const QString& surname,
                                     Contact& result) const
{
    QVector<Contact>::const_iterator iter;
    for (iter = m_contacts.begin(); iter != m_contacts.end(); iter++) {
        if (iter->m_name == name && iter->m_surname == surname) {
            result = *iter;
            return true;
        }
    }
    return false;
}

void ContactModel::addContact(const Contact &contact)
{
    beginInsertRows(QModelIndex(), m_contacts.size(), m_contacts.size());
    m_contacts.append(contact);
    endInsertRows();
}

void ContactModel::removeContact(int index)
{
    if (index < 0 || index >= m_contacts.size())
        return;

    beginRemoveRows(QModelIndex(), index, index);
    m_contacts.removeAt(index);
    endRemoveRows();
}

void ContactModel::updateContact(int row, const Contact &contact)
{
    if (row < 0 || row >= m_contacts.size())
        return;

    m_contacts[row] = contact;

    QModelIndex changedIndex = createIndex(row, 0);
    emit dataChanged(changedIndex, changedIndex, {Qt::DisplayRole, Qt::EditRole});
}

bool ContactModel::saveJSON(const QString& filename) const
{
    QJsonArray contactsArray;

    for (const auto& contact : m_contacts) {
        contactsArray.append(contact.toJson());
    }

    QJsonObject root;
    root["contacts"] = contactsArray;
    root["version"] = "1.0";
    root["saveDate"] = QDateTime::currentDateTime().toString(Qt::TextDate);
    root["totalContacts"] = static_cast<int>(m_contacts.size());

    QJsonDocument doc(root);
    QFile file(filename);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
        return true;
    }
    return false;
}

QVector<Contact> ContactModel::loadJSON(const QString& filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Невозможно открыть файл:" << filename;
        return m_contacts;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (doc.isNull()) {
        qWarning() << "Ошибка парсинга JSON";
        return m_contacts;
    }

    QJsonObject root = doc.object();
    if (!root.contains("contacts") || !root["contacts"].isArray()) {
        qWarning() << "Неверный формат файла: отсутствует массив contacts";
        return m_contacts;
    }

    QJsonArray contactsArray = root["contacts"].toArray();
    m_contacts.reserve(contactsArray.size());

    for (const QJsonValue& value : contactsArray) {
        if (value.isObject()) {
            Contact contact = Contact::fromJson(value.toObject());
            m_contacts.push_back(contact);
        }
    }

    qDebug() << "Загружено контактов:" << m_contacts.size();
    return m_contacts;
}

void ContactModel::initSomeTestContacts()
{
    m_contacts.push_back(Contact("Иван", "Иванов", "+79358329921", "ivy@mail.ru", "Обычный работник"));
    m_contacts.push_back(Contact("Сергей", "Кузнецов", "+79358329922", "serg@mail.ru", "Необычный работник"));
    m_contacts.push_back(Contact("Елена", "Соколова", "+79616281863", "lenasokol@mail.ru", "Супер работник"));
    m_contacts.push_back(Contact("Вин", "Дизель", "+1058726091", "diselek@mail.com", "Семейный парень"));
}
