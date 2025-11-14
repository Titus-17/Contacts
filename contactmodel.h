#ifndef CONTACTMODEL_H
#define CONTACTMODEL_H

#include <QAbstractListModel>
#include "contact.h"

#define DEFAULT_JSON_FILENAME "contacts.json"

class ContactModel : public QAbstractListModel
{
Q_OBJECT
public:
    ContactModel(QObject *parent = nullptr);
    ~ContactModel();

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    Contact getContact(int index) const;
    bool findContactByName(const QString& name, const QString& surname, Contact& result) const;
    void addContact(const Contact& contact);
    void removeContact(int index);
    void updateContact(int row, const Contact& contact);

    bool saveJSON(const QString& filename) const;
    QVector<Contact> loadJSON(const QString& filename);

    void initSomeTestContacts();
private:
    QVector<Contact> m_contacts;
};

#endif // CONTACTMODEL_H
