#include "contactlist.h"


ContactList::ContactList(ContactModel *model)
{
    m_model = model;
    setModel(m_model);
    connect(selectionModel(), &QItemSelectionModel::currentChanged, this, &ContactList::slotSelectionChanged);
}

void ContactList::updateSelectedContact(const Contact &contact)
{
    QModelIndex index = selectionModel()->currentIndex();
    m_model->updateContact(index.row(), contact);
}

void ContactList::slotSelectionChanged(const QModelIndex &current, const QModelIndex &previous)
{
    Q_UNUSED(previous)
    if (current.isValid()) {
        Contact contact = m_model->getContact(current.row());
        emit signalOnSelectionChanged(contact);
    }
}
