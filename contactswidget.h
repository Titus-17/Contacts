#ifndef CONTACTSWIDGET_H
#define CONTACTSWIDGET_H

#include <QWidget>
#include <QPushButton>

#include "contactlist.h"
#include "contactdata.h"

class ContactsWidget : public QWidget
{
    Q_OBJECT
public:
    ContactsWidget();
    ~ContactsWidget();

    void setupUI();
    void setupSignals();

public slots:
    void slotOnListSelectionChanged(Contact&);
    void slotOnSaveButtonClicked();
    void slotOnDeleteButtonClicked();

private:
    ContactList  *m_contactList;
    ContactData  *m_contactData;
    ContactModel *m_contactModel;
    QPushButton  *m_bAdd;
    QPushButton  *m_bSave;
    QPushButton  *m_bDelete;
    QPushButton  *m_bExit;
};

#endif // CONTACTSWIDGET_H
