/********************************************************************************
** Form generated from reading UI file 'clientinfoeditdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CLIENTINFOEDITDIALOG_H
#define UI_CLIENTINFOEDITDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QToolBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ClientInfoEditDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *hint;
    QToolBox *toolBox;
    QWidget *contactPage;
    QFormLayout *contactForm;
    QLabel *label_contact_clientName;
    QLineEdit *contact_clientName;
    QLabel *label_contact_businessNumber;
    QLineEdit *contact_businessNumber;
    QLabel *label_contact_emailAddress;
    QLineEdit *contact_emailAddress;
    QLabel *label_contact_phoneNumber1;
    QLineEdit *contact_phoneNumber1;
    QLabel *label_contact_phoneNumber2;
    QLineEdit *contact_phoneNumber2;
    QLabel *label_contact_phoneNumber3;
    QLineEdit *contact_phoneNumber3;
    QWidget *physicalPage;
    QFormLayout *physicalForm;
    QLabel *label_physical_country;
    QLineEdit *physical_country;
    QLabel *label_physical_city;
    QLineEdit *physical_city;
    QLabel *label_physical_street;
    QLineEdit *physical_street;
    QLabel *label_physical_buildingNumber;
    QLineEdit *physical_buildingNumber;
    QLabel *label_physical_apartmentNumber;
    QLineEdit *physical_apartmentNumber;
    QLabel *label_physical_postalCode;
    QLineEdit *physical_postalCode;
    QWidget *mailingPage;
    QFormLayout *mailingForm;
    QLabel *label_mailing_mailingName;
    QLineEdit *mailing_mailingName;
    QLabel *label_mailing_country;
    QLineEdit *mailing_country;
    QLabel *label_mailing_city;
    QLineEdit *mailing_city;
    QLabel *label_mailing_street;
    QLineEdit *mailing_street;
    QLabel *label_mailing_buildingNumber;
    QLineEdit *mailing_buildingNumber;
    QLabel *label_mailing_apartmentNumber;
    QLineEdit *mailing_apartmentNumber;
    QLabel *label_mailing_postalCode;
    QLineEdit *mailing_postalCode;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *ClientInfoEditDialog)
    {
        if (ClientInfoEditDialog->objectName().isEmpty())
            ClientInfoEditDialog->setObjectName("ClientInfoEditDialog");
        ClientInfoEditDialog->resize(540, 640);
        verticalLayout = new QVBoxLayout(ClientInfoEditDialog);
        verticalLayout->setObjectName("verticalLayout");
        hint = new QLabel(ClientInfoEditDialog);
        hint->setObjectName("hint");
        hint->setWordWrap(true);

        verticalLayout->addWidget(hint);

        toolBox = new QToolBox(ClientInfoEditDialog);
        toolBox->setObjectName("toolBox");
        contactPage = new QWidget();
        contactPage->setObjectName("contactPage");
        contactForm = new QFormLayout(contactPage);
        contactForm->setObjectName("contactForm");
        label_contact_clientName = new QLabel(contactPage);
        label_contact_clientName->setObjectName("label_contact_clientName");

        contactForm->setWidget(0, QFormLayout::ItemRole::LabelRole, label_contact_clientName);

        contact_clientName = new QLineEdit(contactPage);
        contact_clientName->setObjectName("contact_clientName");
        contact_clientName->setMaxLength(200);

        contactForm->setWidget(0, QFormLayout::ItemRole::FieldRole, contact_clientName);

        label_contact_businessNumber = new QLabel(contactPage);
        label_contact_businessNumber->setObjectName("label_contact_businessNumber");

        contactForm->setWidget(1, QFormLayout::ItemRole::LabelRole, label_contact_businessNumber);

        contact_businessNumber = new QLineEdit(contactPage);
        contact_businessNumber->setObjectName("contact_businessNumber");
        contact_businessNumber->setMaxLength(100);

        contactForm->setWidget(1, QFormLayout::ItemRole::FieldRole, contact_businessNumber);

        label_contact_emailAddress = new QLabel(contactPage);
        label_contact_emailAddress->setObjectName("label_contact_emailAddress");

        contactForm->setWidget(2, QFormLayout::ItemRole::LabelRole, label_contact_emailAddress);

        contact_emailAddress = new QLineEdit(contactPage);
        contact_emailAddress->setObjectName("contact_emailAddress");
        contact_emailAddress->setMaxLength(255);

        contactForm->setWidget(2, QFormLayout::ItemRole::FieldRole, contact_emailAddress);

        label_contact_phoneNumber1 = new QLabel(contactPage);
        label_contact_phoneNumber1->setObjectName("label_contact_phoneNumber1");

        contactForm->setWidget(3, QFormLayout::ItemRole::LabelRole, label_contact_phoneNumber1);

        contact_phoneNumber1 = new QLineEdit(contactPage);
        contact_phoneNumber1->setObjectName("contact_phoneNumber1");
        contact_phoneNumber1->setMaxLength(40);

        contactForm->setWidget(3, QFormLayout::ItemRole::FieldRole, contact_phoneNumber1);

        label_contact_phoneNumber2 = new QLabel(contactPage);
        label_contact_phoneNumber2->setObjectName("label_contact_phoneNumber2");

        contactForm->setWidget(4, QFormLayout::ItemRole::LabelRole, label_contact_phoneNumber2);

        contact_phoneNumber2 = new QLineEdit(contactPage);
        contact_phoneNumber2->setObjectName("contact_phoneNumber2");
        contact_phoneNumber2->setMaxLength(40);

        contactForm->setWidget(4, QFormLayout::ItemRole::FieldRole, contact_phoneNumber2);

        label_contact_phoneNumber3 = new QLabel(contactPage);
        label_contact_phoneNumber3->setObjectName("label_contact_phoneNumber3");

        contactForm->setWidget(5, QFormLayout::ItemRole::LabelRole, label_contact_phoneNumber3);

        contact_phoneNumber3 = new QLineEdit(contactPage);
        contact_phoneNumber3->setObjectName("contact_phoneNumber3");
        contact_phoneNumber3->setMaxLength(40);

        contactForm->setWidget(5, QFormLayout::ItemRole::FieldRole, contact_phoneNumber3);

        toolBox->addItem(contactPage, QString::fromUtf8("Client information"));
        physicalPage = new QWidget();
        physicalPage->setObjectName("physicalPage");
        physicalForm = new QFormLayout(physicalPage);
        physicalForm->setObjectName("physicalForm");
        label_physical_country = new QLabel(physicalPage);
        label_physical_country->setObjectName("label_physical_country");

        physicalForm->setWidget(0, QFormLayout::ItemRole::LabelRole, label_physical_country);

        physical_country = new QLineEdit(physicalPage);
        physical_country->setObjectName("physical_country");
        physical_country->setMaxLength(100);

        physicalForm->setWidget(0, QFormLayout::ItemRole::FieldRole, physical_country);

        label_physical_city = new QLabel(physicalPage);
        label_physical_city->setObjectName("label_physical_city");

        physicalForm->setWidget(1, QFormLayout::ItemRole::LabelRole, label_physical_city);

        physical_city = new QLineEdit(physicalPage);
        physical_city->setObjectName("physical_city");
        physical_city->setMaxLength(150);

        physicalForm->setWidget(1, QFormLayout::ItemRole::FieldRole, physical_city);

        label_physical_street = new QLabel(physicalPage);
        label_physical_street->setObjectName("label_physical_street");

        physicalForm->setWidget(2, QFormLayout::ItemRole::LabelRole, label_physical_street);

        physical_street = new QLineEdit(physicalPage);
        physical_street->setObjectName("physical_street");
        physical_street->setMaxLength(200);

        physicalForm->setWidget(2, QFormLayout::ItemRole::FieldRole, physical_street);

        label_physical_buildingNumber = new QLabel(physicalPage);
        label_physical_buildingNumber->setObjectName("label_physical_buildingNumber");

        physicalForm->setWidget(3, QFormLayout::ItemRole::LabelRole, label_physical_buildingNumber);

        physical_buildingNumber = new QLineEdit(physicalPage);
        physical_buildingNumber->setObjectName("physical_buildingNumber");
        physical_buildingNumber->setMaxLength(30);

        physicalForm->setWidget(3, QFormLayout::ItemRole::FieldRole, physical_buildingNumber);

        label_physical_apartmentNumber = new QLabel(physicalPage);
        label_physical_apartmentNumber->setObjectName("label_physical_apartmentNumber");

        physicalForm->setWidget(4, QFormLayout::ItemRole::LabelRole, label_physical_apartmentNumber);

        physical_apartmentNumber = new QLineEdit(physicalPage);
        physical_apartmentNumber->setObjectName("physical_apartmentNumber");
        physical_apartmentNumber->setMaxLength(30);

        physicalForm->setWidget(4, QFormLayout::ItemRole::FieldRole, physical_apartmentNumber);

        label_physical_postalCode = new QLabel(physicalPage);
        label_physical_postalCode->setObjectName("label_physical_postalCode");

        physicalForm->setWidget(5, QFormLayout::ItemRole::LabelRole, label_physical_postalCode);

        physical_postalCode = new QLineEdit(physicalPage);
        physical_postalCode->setObjectName("physical_postalCode");
        physical_postalCode->setMaxLength(30);

        physicalForm->setWidget(5, QFormLayout::ItemRole::FieldRole, physical_postalCode);

        toolBox->addItem(physicalPage, QString::fromUtf8("Physical address"));
        mailingPage = new QWidget();
        mailingPage->setObjectName("mailingPage");
        mailingForm = new QFormLayout(mailingPage);
        mailingForm->setObjectName("mailingForm");
        label_mailing_mailingName = new QLabel(mailingPage);
        label_mailing_mailingName->setObjectName("label_mailing_mailingName");

        mailingForm->setWidget(0, QFormLayout::ItemRole::LabelRole, label_mailing_mailingName);

        mailing_mailingName = new QLineEdit(mailingPage);
        mailing_mailingName->setObjectName("mailing_mailingName");
        mailing_mailingName->setMaxLength(200);

        mailingForm->setWidget(0, QFormLayout::ItemRole::FieldRole, mailing_mailingName);

        label_mailing_country = new QLabel(mailingPage);
        label_mailing_country->setObjectName("label_mailing_country");

        mailingForm->setWidget(1, QFormLayout::ItemRole::LabelRole, label_mailing_country);

        mailing_country = new QLineEdit(mailingPage);
        mailing_country->setObjectName("mailing_country");
        mailing_country->setMaxLength(100);

        mailingForm->setWidget(1, QFormLayout::ItemRole::FieldRole, mailing_country);

        label_mailing_city = new QLabel(mailingPage);
        label_mailing_city->setObjectName("label_mailing_city");

        mailingForm->setWidget(2, QFormLayout::ItemRole::LabelRole, label_mailing_city);

        mailing_city = new QLineEdit(mailingPage);
        mailing_city->setObjectName("mailing_city");
        mailing_city->setMaxLength(150);

        mailingForm->setWidget(2, QFormLayout::ItemRole::FieldRole, mailing_city);

        label_mailing_street = new QLabel(mailingPage);
        label_mailing_street->setObjectName("label_mailing_street");

        mailingForm->setWidget(3, QFormLayout::ItemRole::LabelRole, label_mailing_street);

        mailing_street = new QLineEdit(mailingPage);
        mailing_street->setObjectName("mailing_street");
        mailing_street->setMaxLength(200);

        mailingForm->setWidget(3, QFormLayout::ItemRole::FieldRole, mailing_street);

        label_mailing_buildingNumber = new QLabel(mailingPage);
        label_mailing_buildingNumber->setObjectName("label_mailing_buildingNumber");

        mailingForm->setWidget(4, QFormLayout::ItemRole::LabelRole, label_mailing_buildingNumber);

        mailing_buildingNumber = new QLineEdit(mailingPage);
        mailing_buildingNumber->setObjectName("mailing_buildingNumber");
        mailing_buildingNumber->setMaxLength(30);

        mailingForm->setWidget(4, QFormLayout::ItemRole::FieldRole, mailing_buildingNumber);

        label_mailing_apartmentNumber = new QLabel(mailingPage);
        label_mailing_apartmentNumber->setObjectName("label_mailing_apartmentNumber");

        mailingForm->setWidget(5, QFormLayout::ItemRole::LabelRole, label_mailing_apartmentNumber);

        mailing_apartmentNumber = new QLineEdit(mailingPage);
        mailing_apartmentNumber->setObjectName("mailing_apartmentNumber");
        mailing_apartmentNumber->setMaxLength(30);

        mailingForm->setWidget(5, QFormLayout::ItemRole::FieldRole, mailing_apartmentNumber);

        label_mailing_postalCode = new QLabel(mailingPage);
        label_mailing_postalCode->setObjectName("label_mailing_postalCode");

        mailingForm->setWidget(6, QFormLayout::ItemRole::LabelRole, label_mailing_postalCode);

        mailing_postalCode = new QLineEdit(mailingPage);
        mailing_postalCode->setObjectName("mailing_postalCode");
        mailing_postalCode->setMaxLength(30);

        mailingForm->setWidget(6, QFormLayout::ItemRole::FieldRole, mailing_postalCode);

        toolBox->addItem(mailingPage, QString::fromUtf8("Mailing address"));

        verticalLayout->addWidget(toolBox);

        buttonBox = new QDialogButtonBox(ClientInfoEditDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Save);

        verticalLayout->addWidget(buttonBox);

#if QT_CONFIG(shortcut)
        label_contact_clientName->setBuddy(contact_clientName);
        label_contact_businessNumber->setBuddy(contact_businessNumber);
        label_contact_emailAddress->setBuddy(contact_emailAddress);
        label_contact_phoneNumber1->setBuddy(contact_phoneNumber1);
        label_contact_phoneNumber2->setBuddy(contact_phoneNumber2);
        label_contact_phoneNumber3->setBuddy(contact_phoneNumber3);
        label_physical_country->setBuddy(physical_country);
        label_physical_city->setBuddy(physical_city);
        label_physical_street->setBuddy(physical_street);
        label_physical_buildingNumber->setBuddy(physical_buildingNumber);
        label_physical_apartmentNumber->setBuddy(physical_apartmentNumber);
        label_physical_postalCode->setBuddy(physical_postalCode);
        label_mailing_mailingName->setBuddy(mailing_mailingName);
        label_mailing_country->setBuddy(mailing_country);
        label_mailing_city->setBuddy(mailing_city);
        label_mailing_street->setBuddy(mailing_street);
        label_mailing_buildingNumber->setBuddy(mailing_buildingNumber);
        label_mailing_apartmentNumber->setBuddy(mailing_apartmentNumber);
        label_mailing_postalCode->setBuddy(mailing_postalCode);
#endif // QT_CONFIG(shortcut)

        retranslateUi(ClientInfoEditDialog);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(ClientInfoEditDialog);
    } // setupUi

    void retranslateUi(QDialog *ClientInfoEditDialog)
    {
        ClientInfoEditDialog->setWindowTitle(QCoreApplication::translate("ClientInfoEditDialog", "Edit client information", nullptr));
        hint->setText(QCoreApplication::translate("ClientInfoEditDialog", "Edit contact and address data. Kubernetes resources are not changed.", nullptr));
        label_contact_clientName->setText(QCoreApplication::translate("ClientInfoEditDialog", "Client name:", nullptr));
        label_contact_businessNumber->setText(QCoreApplication::translate("ClientInfoEditDialog", "Business number:", nullptr));
        label_contact_emailAddress->setText(QCoreApplication::translate("ClientInfoEditDialog", "Email address:", nullptr));
        label_contact_phoneNumber1->setText(QCoreApplication::translate("ClientInfoEditDialog", "Telephone 1:", nullptr));
        label_contact_phoneNumber2->setText(QCoreApplication::translate("ClientInfoEditDialog", "Telephone 2:", nullptr));
        label_contact_phoneNumber3->setText(QCoreApplication::translate("ClientInfoEditDialog", "Telephone 3:", nullptr));
        toolBox->setItemText(toolBox->indexOf(contactPage), QCoreApplication::translate("ClientInfoEditDialog", "Client information", nullptr));
        label_physical_country->setText(QCoreApplication::translate("ClientInfoEditDialog", "Country:", nullptr));
        label_physical_city->setText(QCoreApplication::translate("ClientInfoEditDialog", "City:", nullptr));
        label_physical_street->setText(QCoreApplication::translate("ClientInfoEditDialog", "Street:", nullptr));
        label_physical_buildingNumber->setText(QCoreApplication::translate("ClientInfoEditDialog", "Building number:", nullptr));
        label_physical_apartmentNumber->setText(QCoreApplication::translate("ClientInfoEditDialog", "Apartment number:", nullptr));
        label_physical_postalCode->setText(QCoreApplication::translate("ClientInfoEditDialog", "Postal code:", nullptr));
        toolBox->setItemText(toolBox->indexOf(physicalPage), QCoreApplication::translate("ClientInfoEditDialog", "Physical address", nullptr));
        label_mailing_mailingName->setText(QCoreApplication::translate("ClientInfoEditDialog", "Mailing name:", nullptr));
        label_mailing_country->setText(QCoreApplication::translate("ClientInfoEditDialog", "Country:", nullptr));
        label_mailing_city->setText(QCoreApplication::translate("ClientInfoEditDialog", "City:", nullptr));
        label_mailing_street->setText(QCoreApplication::translate("ClientInfoEditDialog", "Street:", nullptr));
        label_mailing_buildingNumber->setText(QCoreApplication::translate("ClientInfoEditDialog", "Building number:", nullptr));
        label_mailing_apartmentNumber->setText(QCoreApplication::translate("ClientInfoEditDialog", "Apartment number:", nullptr));
        label_mailing_postalCode->setText(QCoreApplication::translate("ClientInfoEditDialog", "Postal code:", nullptr));
        toolBox->setItemText(toolBox->indexOf(mailingPage), QCoreApplication::translate("ClientInfoEditDialog", "Mailing address", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ClientInfoEditDialog: public Ui_ClientInfoEditDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CLIENTINFOEDITDIALOG_H
