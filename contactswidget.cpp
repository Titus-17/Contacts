#include "contactswidget.h"

#include <QApplication> // QApplication::quit
#include "contactmodel.h"
#include <QHBoxLayout>
#include <QMessageBox>

ContactsWidget::ContactsWidget()
{
    m_contactModel = new ContactModel();
    m_contactList = new ContactList(m_contactModel);
    m_contactData = new ContactData();
    setupUI();
    setupSignals();
}

ContactsWidget::~ContactsWidget()
{
    delete m_contactList;
    delete m_contactData;
    delete m_contactModel;
}

void ContactsWidget::setupUI()
{
    QVBoxLayout *vertLayout = new QVBoxLayout();

    QWidget *forms = new QWidget(this);
    QHBoxLayout *formsLayout = new QHBoxLayout(forms);

    formsLayout->addWidget(m_contactList);
    formsLayout->addWidget(m_contactData);

    QWidget *buttons = new QWidget(this);
    QHBoxLayout *buttonsLayout = new QHBoxLayout(buttons);
    m_bAdd = new QPushButton("Добавить");
    m_bSave = new QPushButton("Сохранить");
    m_bDelete = new QPushButton("Удалить");
    m_bExit = new QPushButton("Выход");
    buttonsLayout->addWidget(m_bAdd);
    buttonsLayout->addWidget(m_bSave);
    buttonsLayout->addWidget(m_bDelete);
    buttonsLayout->addWidget(m_bExit);

    vertLayout->addWidget(forms);
    vertLayout->addWidget(buttons);
    setLayout(vertLayout);
}

void ContactsWidget::setupSignals()
{
    connect(m_contactList, &ContactList::signalOnSelectionChanged, this, &ContactsWidget::slotOnListSelectionChanged);
    connect(m_bAdd, &QPushButton::clicked, m_contactData, &ContactData::slotStartEdit);
    connect(m_bAdd, &QPushButton::clicked, m_contactList, &ContactList::clearSelection);
    connect(m_bSave, &QPushButton::clicked, this, &ContactsWidget::slotOnSaveButtonClicked);
    connect(m_bDelete, &QPushButton::clicked, this, &ContactsWidget::slotOnDeleteButtonClicked);
    connect(m_bExit, &QPushButton::clicked, QApplication::instance(), &QApplication::quit);
}

void ContactsWidget::slotOnListSelectionChanged(Contact & contact)
{
    if (!m_contactList)
        return;

    m_contactData->updateForm(contact);
}

void ContactsWidget::slotOnSaveButtonClicked()
{    
    if (!m_contactModel || !m_contactList)
        return;

    if (!m_contactData->validateInput())
        return;

    if (m_contactList->selectionModel()->hasSelection()) {
        // Если в списке есть выденение на каком-то элементе - обновляем его
        QModelIndex currentIndex = m_contactList->selectionModel()->currentIndex();
        m_contactModel->updateContact(currentIndex.row(), m_contactData->buildContact());
    } else {
        // Если выбранного элемента нет - добавляем новый
        m_contactModel->addContact(m_contactData->buildContact());
    }
}

void ContactsWidget::slotOnDeleteButtonClicked()
{
    if (!m_contactModel || !m_contactList)
        return;

    if (!m_contactList->selectionModel()->hasSelection())
        return;

    QMessageBox::StandardButton reply;
        reply = QMessageBox::question(nullptr, "Подтверждение удаления",
                                     "Вы действительно хотите удалить запись?",
                                     QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QModelIndex currentIndex = m_contactList->selectionModel()->currentIndex();
        m_contactModel->removeContact(currentIndex.row());
    }
}

