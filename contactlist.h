#ifndef CONTACTLIST_H
#define CONTACTLIST_H

#include <QListView>
#include "contactmodel.h"

class ContactList : public QListView
{
    Q_OBJECT
public:
    ContactList(ContactModel *model);

    ContactModel *getModel() { return m_model; }
    void updateSelectedContact(const Contact& contact);

public slots:
    void slotSelectionChanged(const QModelIndex &current, const QModelIndex &previous);
signals:
    void signalOnSelectionChanged(Contact&);

private:
    ContactModel *m_model;
};

#endif // CONTACTLIST_H
