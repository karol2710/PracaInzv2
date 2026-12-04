/********************************************************************************
** Form generated from reading UI file 'resourceeditdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RESOURCEEDITDIALOG_H
#define UI_RESOURCEEDITDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_ResourceEditDialog
{
public:
    QVBoxLayout *mainLayout;
    QLabel *resourceTitle;
    QSplitter *splitter;
    QTreeWidget *fieldTree;
    QGroupBox *fieldGroup;
    QVBoxLayout *fieldLayout;
    QLabel *fieldHelp;
    QFormLayout *formLayout;
    QLabel *nameLabel;
    QLineEdit *fieldName;
    QLabel *typeLabel;
    QComboBox *fieldType;
    QLabel *valueLabel;
    QPlainTextEdit *fieldValue;
    QHBoxLayout *fieldButtons;
    QPushButton *BapplyField;
    QPushButton *BaddChild;
    QPushButton *BremoveField;
    QHBoxLayout *actions;
    QPushButton *Bpreview;
    QSpacerItem *spacer;
    QPushButton *Bsave;
    QPushButton *Bcancel;

    void setupUi(QDialog *ResourceEditDialog)
    {
        if (ResourceEditDialog->objectName().isEmpty())
            ResourceEditDialog->setObjectName("ResourceEditDialog");
        ResourceEditDialog->resize(980, 740);
        mainLayout = new QVBoxLayout(ResourceEditDialog);
        mainLayout->setObjectName("mainLayout");
        resourceTitle = new QLabel(ResourceEditDialog);
        resourceTitle->setObjectName("resourceTitle");

        mainLayout->addWidget(resourceTitle);

        splitter = new QSplitter(ResourceEditDialog);
        splitter->setObjectName("splitter");
        splitter->setOrientation(Qt::Orientation::Vertical);
        fieldTree = new QTreeWidget(splitter);
        fieldTree->setObjectName("fieldTree");
        fieldTree->setAlternatingRowColors(true);
        splitter->addWidget(fieldTree);
        fieldGroup = new QGroupBox(splitter);
        fieldGroup->setObjectName("fieldGroup");
        fieldLayout = new QVBoxLayout(fieldGroup);
        fieldLayout->setObjectName("fieldLayout");
        fieldHelp = new QLabel(fieldGroup);
        fieldHelp->setObjectName("fieldHelp");
        fieldHelp->setWordWrap(true);

        fieldLayout->addWidget(fieldHelp);

        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        nameLabel = new QLabel(fieldGroup);
        nameLabel->setObjectName("nameLabel");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, nameLabel);

        fieldName = new QLineEdit(fieldGroup);
        fieldName->setObjectName("fieldName");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, fieldName);

        typeLabel = new QLabel(fieldGroup);
        typeLabel->setObjectName("typeLabel");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, typeLabel);

        fieldType = new QComboBox(fieldGroup);
        fieldType->addItem(QString());
        fieldType->addItem(QString());
        fieldType->addItem(QString());
        fieldType->addItem(QString());
        fieldType->addItem(QString());
        fieldType->addItem(QString());
        fieldType->setObjectName("fieldType");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, fieldType);

        valueLabel = new QLabel(fieldGroup);
        valueLabel->setObjectName("valueLabel");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, valueLabel);

        fieldValue = new QPlainTextEdit(fieldGroup);
        fieldValue->setObjectName("fieldValue");
        fieldValue->setMinimumSize(QSize(0, 70));

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, fieldValue);


        fieldLayout->addLayout(formLayout);

        fieldButtons = new QHBoxLayout();
        fieldButtons->setObjectName("fieldButtons");
        BapplyField = new QPushButton(fieldGroup);
        BapplyField->setObjectName("BapplyField");

        fieldButtons->addWidget(BapplyField);

        BaddChild = new QPushButton(fieldGroup);
        BaddChild->setObjectName("BaddChild");

        fieldButtons->addWidget(BaddChild);

        BremoveField = new QPushButton(fieldGroup);
        BremoveField->setObjectName("BremoveField");

        fieldButtons->addWidget(BremoveField);


        fieldLayout->addLayout(fieldButtons);

        splitter->addWidget(fieldGroup);

        mainLayout->addWidget(splitter);

        actions = new QHBoxLayout();
        actions->setObjectName("actions");
        Bpreview = new QPushButton(ResourceEditDialog);
        Bpreview->setObjectName("Bpreview");

        actions->addWidget(Bpreview);

        spacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        actions->addItem(spacer);

        Bsave = new QPushButton(ResourceEditDialog);
        Bsave->setObjectName("Bsave");

        actions->addWidget(Bsave);

        Bcancel = new QPushButton(ResourceEditDialog);
        Bcancel->setObjectName("Bcancel");

        actions->addWidget(Bcancel);


        mainLayout->addLayout(actions);


        retranslateUi(ResourceEditDialog);

        Bcancel->setDefault(true);


        QMetaObject::connectSlotsByName(ResourceEditDialog);
    } // setupUi

    void retranslateUi(QDialog *ResourceEditDialog)
    {
        ResourceEditDialog->setWindowTitle(QCoreApplication::translate("ResourceEditDialog", "Edit Resource", nullptr));
        resourceTitle->setText(QCoreApplication::translate("ResourceEditDialog", "Resource", nullptr));
        QTreeWidgetItem *___qtreewidgetitem = fieldTree->headerItem();
        ___qtreewidgetitem->setText(2, QCoreApplication::translate("ResourceEditDialog", "Current value", nullptr));
        ___qtreewidgetitem->setText(1, QCoreApplication::translate("ResourceEditDialog", "Type", nullptr));
        ___qtreewidgetitem->setText(0, QCoreApplication::translate("ResourceEditDialog", "Field", nullptr));
        fieldGroup->setTitle(QCoreApplication::translate("ResourceEditDialog", "Field configuration", nullptr));
        fieldHelp->setText(QCoreApplication::translate("ResourceEditDialog", "Select a field to edit.", nullptr));
        nameLabel->setText(QCoreApplication::translate("ResourceEditDialog", "New child name:", nullptr));
        typeLabel->setText(QCoreApplication::translate("ResourceEditDialog", "Type:", nullptr));
        fieldType->setItemText(0, QCoreApplication::translate("ResourceEditDialog", "String", nullptr));
        fieldType->setItemText(1, QCoreApplication::translate("ResourceEditDialog", "Number", nullptr));
        fieldType->setItemText(2, QCoreApplication::translate("ResourceEditDialog", "Boolean", nullptr));
        fieldType->setItemText(3, QCoreApplication::translate("ResourceEditDialog", "Object", nullptr));
        fieldType->setItemText(4, QCoreApplication::translate("ResourceEditDialog", "Array", nullptr));
        fieldType->setItemText(5, QCoreApplication::translate("ResourceEditDialog", "Null", nullptr));

        valueLabel->setText(QCoreApplication::translate("ResourceEditDialog", "Value:", nullptr));
        BapplyField->setText(QCoreApplication::translate("ResourceEditDialog", "Apply value", nullptr));
        BaddChild->setText(QCoreApplication::translate("ResourceEditDialog", "Add child", nullptr));
        BremoveField->setText(QCoreApplication::translate("ResourceEditDialog", "Remove field", nullptr));
        Bpreview->setText(QCoreApplication::translate("ResourceEditDialog", "Preview JSON", nullptr));
        Bsave->setText(QCoreApplication::translate("ResourceEditDialog", "Save changes", nullptr));
        Bcancel->setText(QCoreApplication::translate("ResourceEditDialog", "Cancel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ResourceEditDialog: public Ui_ResourceEditDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RESOURCEEDITDIALOG_H
