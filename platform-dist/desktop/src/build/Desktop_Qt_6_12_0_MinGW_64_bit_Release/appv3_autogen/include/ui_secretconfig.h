/********************************************************************************
** Form generated from reading UI file 'secretconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SECRETCONFIG_H
#define UI_SECRETCONFIG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QToolBox>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SecretConfig
{
public:
    QVBoxLayout *verticalLayout;
    QToolButton *hideResource;
    QWidget *resourceWidget;
    QVBoxLayout *bodyLayout;
    QToolBox *toolBox;
    QWidget *metaPage;
    QVBoxLayout *metaLayout;
    QScrollArea *metaScroll;
    QWidget *metaContent;
    QGridLayout *metaContentLayout;
    QLabel *nameLabel;
    QLineEdit *metaName;
    QLabel *namespaceLabel;
    QLineEdit *metaNamespace;
    QLabel *field_apiVersionDisplayLabel;
    QLineEdit *field_apiVersionDisplay;
    QLabel *field_deletionGraceDisplayLabel;
    QLineEdit *field_deletionGraceDisplay;
    QGroupBox *field_annotations;
    QVBoxLayout *field_annotationsLayout;
    QPushButton *field_annotationsAdd;
    QWidget *field_annotationsRows;
    QVBoxLayout *field_annotationsRowsLayout;
    QCheckBox *field_annotationsEmpty;
    QGroupBox *field_labels;
    QVBoxLayout *field_labelsLayout;
    QPushButton *field_labelsAdd;
    QWidget *field_labelsRows;
    QVBoxLayout *field_labelsRowsLayout;
    QCheckBox *field_labelsEmpty;
    QGroupBox *field_ownerReferences;
    QVBoxLayout *field_ownerReferencesLayout;
    QPushButton *field_ownerReferencesAdd;
    QWidget *field_ownerReferencesRows;
    QVBoxLayout *field_ownerReferencesRowsLayout;
    QCheckBox *field_ownerReferencesEmpty;
    QSpacerItem *spacer0;
    QWidget *section1Page;
    QVBoxLayout *section1Layout;
    QScrollArea *section1Scroll;
    QWidget *section1Content;
    QGridLayout *section1ContentLayout;
    QLabel *field_typeLabel;
    QLineEdit *field_type;
    QGroupBox *field_stringData;
    QVBoxLayout *field_stringDataLayout;
    QPushButton *field_stringDataAdd;
    QWidget *field_stringDataRows;
    QVBoxLayout *field_stringDataRowsLayout;
    QCheckBox *field_stringDataEmpty;
    QGroupBox *field_data;
    QVBoxLayout *field_dataLayout;
    QPushButton *field_dataAdd;
    QWidget *field_dataRows;
    QVBoxLayout *field_dataRowsLayout;
    QCheckBox *field_dataEmpty;
    QCheckBox *field_immutable;
    QSpacerItem *spacer1;

    void setupUi(QWidget *SecretConfig)
    {
        if (SecretConfig->objectName().isEmpty())
            SecretConfig->setObjectName("SecretConfig");
        SecretConfig->resize(540, 520);
        SecretConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(SecretConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(SecretConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(SecretConfig);
        resourceWidget->setObjectName("resourceWidget");
        bodyLayout = new QVBoxLayout(resourceWidget);
        bodyLayout->setObjectName("bodyLayout");
        bodyLayout->setContentsMargins(0, 0, 0, 0);
        toolBox = new QToolBox(resourceWidget);
        toolBox->setObjectName("toolBox");
        metaPage = new QWidget();
        metaPage->setObjectName("metaPage");
        metaLayout = new QVBoxLayout(metaPage);
        metaLayout->setObjectName("metaLayout");
        metaScroll = new QScrollArea(metaPage);
        metaScroll->setObjectName("metaScroll");
        metaScroll->setWidgetResizable(true);
        metaScroll->setMinimumSize(QSize(0, 330));
        metaScroll->setMaximumSize(QSize(16777215, 460));
        metaContent = new QWidget();
        metaContent->setObjectName("metaContent");
        metaContentLayout = new QGridLayout(metaContent);
        metaContentLayout->setObjectName("metaContentLayout");
        nameLabel = new QLabel(metaContent);
        nameLabel->setObjectName("nameLabel");
        nameLabel->setWordWrap(true);

        metaContentLayout->addWidget(nameLabel, 0, 0, 1, 1);

        metaName = new QLineEdit(metaContent);
        metaName->setObjectName("metaName");

        metaContentLayout->addWidget(metaName, 0, 1, 1, 1);

        namespaceLabel = new QLabel(metaContent);
        namespaceLabel->setObjectName("namespaceLabel");
        namespaceLabel->setWordWrap(true);

        metaContentLayout->addWidget(namespaceLabel, 1, 0, 1, 1);

        metaNamespace = new QLineEdit(metaContent);
        metaNamespace->setObjectName("metaNamespace");
        metaNamespace->setReadOnly(true);

        metaContentLayout->addWidget(metaNamespace, 1, 1, 1, 1);

        field_apiVersionDisplayLabel = new QLabel(metaContent);
        field_apiVersionDisplayLabel->setObjectName("field_apiVersionDisplayLabel");
        field_apiVersionDisplayLabel->setWordWrap(true);

        metaContentLayout->addWidget(field_apiVersionDisplayLabel, 2, 0, 1, 1);

        field_apiVersionDisplay = new QLineEdit(metaContent);
        field_apiVersionDisplay->setObjectName("field_apiVersionDisplay");
        field_apiVersionDisplay->setReadOnly(true);

        metaContentLayout->addWidget(field_apiVersionDisplay, 2, 1, 1, 1);

        field_deletionGraceDisplayLabel = new QLabel(metaContent);
        field_deletionGraceDisplayLabel->setObjectName("field_deletionGraceDisplayLabel");
        field_deletionGraceDisplayLabel->setWordWrap(true);

        metaContentLayout->addWidget(field_deletionGraceDisplayLabel, 3, 0, 1, 1);

        field_deletionGraceDisplay = new QLineEdit(metaContent);
        field_deletionGraceDisplay->setObjectName("field_deletionGraceDisplay");
        field_deletionGraceDisplay->setReadOnly(true);
        field_deletionGraceDisplay->setEnabled(false);

        metaContentLayout->addWidget(field_deletionGraceDisplay, 3, 1, 1, 1);

        field_annotations = new QGroupBox(metaContent);
        field_annotations->setObjectName("field_annotations");
        field_annotationsLayout = new QVBoxLayout(field_annotations);
        field_annotationsLayout->setObjectName("field_annotationsLayout");
        field_annotationsAdd = new QPushButton(field_annotations);
        field_annotationsAdd->setObjectName("field_annotationsAdd");

        field_annotationsLayout->addWidget(field_annotationsAdd);

        field_annotationsRows = new QWidget(field_annotations);
        field_annotationsRows->setObjectName("field_annotationsRows");
        field_annotationsRowsLayout = new QVBoxLayout(field_annotationsRows);
        field_annotationsRowsLayout->setObjectName("field_annotationsRowsLayout");
        field_annotationsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_annotationsLayout->addWidget(field_annotationsRows);

        field_annotationsEmpty = new QCheckBox(field_annotations);
        field_annotationsEmpty->setObjectName("field_annotationsEmpty");

        field_annotationsLayout->addWidget(field_annotationsEmpty);


        metaContentLayout->addWidget(field_annotations, 4, 0, 1, 2);

        field_labels = new QGroupBox(metaContent);
        field_labels->setObjectName("field_labels");
        field_labelsLayout = new QVBoxLayout(field_labels);
        field_labelsLayout->setObjectName("field_labelsLayout");
        field_labelsAdd = new QPushButton(field_labels);
        field_labelsAdd->setObjectName("field_labelsAdd");

        field_labelsLayout->addWidget(field_labelsAdd);

        field_labelsRows = new QWidget(field_labels);
        field_labelsRows->setObjectName("field_labelsRows");
        field_labelsRowsLayout = new QVBoxLayout(field_labelsRows);
        field_labelsRowsLayout->setObjectName("field_labelsRowsLayout");
        field_labelsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_labelsLayout->addWidget(field_labelsRows);

        field_labelsEmpty = new QCheckBox(field_labels);
        field_labelsEmpty->setObjectName("field_labelsEmpty");

        field_labelsLayout->addWidget(field_labelsEmpty);


        metaContentLayout->addWidget(field_labels, 5, 0, 1, 2);

        field_ownerReferences = new QGroupBox(metaContent);
        field_ownerReferences->setObjectName("field_ownerReferences");
        field_ownerReferencesLayout = new QVBoxLayout(field_ownerReferences);
        field_ownerReferencesLayout->setObjectName("field_ownerReferencesLayout");
        field_ownerReferencesAdd = new QPushButton(field_ownerReferences);
        field_ownerReferencesAdd->setObjectName("field_ownerReferencesAdd");

        field_ownerReferencesLayout->addWidget(field_ownerReferencesAdd);

        field_ownerReferencesRows = new QWidget(field_ownerReferences);
        field_ownerReferencesRows->setObjectName("field_ownerReferencesRows");
        field_ownerReferencesRowsLayout = new QVBoxLayout(field_ownerReferencesRows);
        field_ownerReferencesRowsLayout->setObjectName("field_ownerReferencesRowsLayout");
        field_ownerReferencesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_ownerReferencesLayout->addWidget(field_ownerReferencesRows);

        field_ownerReferencesEmpty = new QCheckBox(field_ownerReferences);
        field_ownerReferencesEmpty->setObjectName("field_ownerReferencesEmpty");

        field_ownerReferencesLayout->addWidget(field_ownerReferencesEmpty);


        metaContentLayout->addWidget(field_ownerReferences, 6, 0, 1, 2);

        spacer0 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        metaContentLayout->addItem(spacer0, 7, 0, 1, 2);

        metaScroll->setWidget(metaContent);

        metaLayout->addWidget(metaScroll);

        toolBox->addItem(metaPage, QString::fromUtf8("Metadata"));
        section1Page = new QWidget();
        section1Page->setObjectName("section1Page");
        section1Layout = new QVBoxLayout(section1Page);
        section1Layout->setObjectName("section1Layout");
        section1Scroll = new QScrollArea(section1Page);
        section1Scroll->setObjectName("section1Scroll");
        section1Scroll->setWidgetResizable(true);
        section1Scroll->setMinimumSize(QSize(0, 330));
        section1Scroll->setMaximumSize(QSize(16777215, 460));
        section1Content = new QWidget();
        section1Content->setObjectName("section1Content");
        section1ContentLayout = new QGridLayout(section1Content);
        section1ContentLayout->setObjectName("section1ContentLayout");
        field_typeLabel = new QLabel(section1Content);
        field_typeLabel->setObjectName("field_typeLabel");
        field_typeLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_typeLabel, 0, 0, 1, 1);

        field_type = new QLineEdit(section1Content);
        field_type->setObjectName("field_type");

        section1ContentLayout->addWidget(field_type, 0, 1, 1, 1);

        field_stringData = new QGroupBox(section1Content);
        field_stringData->setObjectName("field_stringData");
        field_stringDataLayout = new QVBoxLayout(field_stringData);
        field_stringDataLayout->setObjectName("field_stringDataLayout");
        field_stringDataAdd = new QPushButton(field_stringData);
        field_stringDataAdd->setObjectName("field_stringDataAdd");

        field_stringDataLayout->addWidget(field_stringDataAdd);

        field_stringDataRows = new QWidget(field_stringData);
        field_stringDataRows->setObjectName("field_stringDataRows");
        field_stringDataRowsLayout = new QVBoxLayout(field_stringDataRows);
        field_stringDataRowsLayout->setObjectName("field_stringDataRowsLayout");
        field_stringDataRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_stringDataLayout->addWidget(field_stringDataRows);

        field_stringDataEmpty = new QCheckBox(field_stringData);
        field_stringDataEmpty->setObjectName("field_stringDataEmpty");

        field_stringDataLayout->addWidget(field_stringDataEmpty);


        section1ContentLayout->addWidget(field_stringData, 1, 0, 1, 2);

        field_data = new QGroupBox(section1Content);
        field_data->setObjectName("field_data");
        field_dataLayout = new QVBoxLayout(field_data);
        field_dataLayout->setObjectName("field_dataLayout");
        field_dataAdd = new QPushButton(field_data);
        field_dataAdd->setObjectName("field_dataAdd");

        field_dataLayout->addWidget(field_dataAdd);

        field_dataRows = new QWidget(field_data);
        field_dataRows->setObjectName("field_dataRows");
        field_dataRowsLayout = new QVBoxLayout(field_dataRows);
        field_dataRowsLayout->setObjectName("field_dataRowsLayout");
        field_dataRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_dataLayout->addWidget(field_dataRows);

        field_dataEmpty = new QCheckBox(field_data);
        field_dataEmpty->setObjectName("field_dataEmpty");

        field_dataLayout->addWidget(field_dataEmpty);


        section1ContentLayout->addWidget(field_data, 2, 0, 1, 2);

        field_immutable = new QCheckBox(section1Content);
        field_immutable->setObjectName("field_immutable");
        field_immutable->setTristate(true);

        section1ContentLayout->addWidget(field_immutable, 3, 0, 1, 2);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 4, 0, 1, 2);

        section1Scroll->setWidget(section1Content);

        section1Layout->addWidget(section1Scroll);

        toolBox->addItem(section1Page, QString::fromUtf8("Data"));

        bodyLayout->addWidget(toolBox);


        verticalLayout->addWidget(resourceWidget);


        retranslateUi(SecretConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(SecretConfig);
    } // setupUi

    void retranslateUi(QWidget *SecretConfig)
    {
        hideResource->setText(QCoreApplication::translate("SecretConfig", "Secret", nullptr));
        nameLabel->setText(QCoreApplication::translate("SecretConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("SecretConfig", "Namespace:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("SecretConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("SecretConfig", "v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("SecretConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("SecretConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("SecretConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("SecretConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("SecretConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("SecretConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("SecretConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("SecretConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("SecretConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("SecretConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("SecretConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("SecretConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("SecretConfig", "Metadata", nullptr));
        field_typeLabel->setText(QCoreApplication::translate("SecretConfig", "Secret type", nullptr));
        field_type->setPlaceholderText(QCoreApplication::translate("SecretConfig", "Opaque", nullptr));
        field_stringData->setTitle(QCoreApplication::translate("SecretConfig", "Plain text data", nullptr));
        field_stringDataAdd->setText(QCoreApplication::translate("SecretConfig", "Add string data", nullptr));
        field_stringDataEmpty->setText(QCoreApplication::translate("SecretConfig", "Include empty collection", nullptr));
        field_data->setTitle(QCoreApplication::translate("SecretConfig", "Base64 data (Base64)", nullptr));
#if QT_CONFIG(tooltip)
        field_data->setToolTip(QCoreApplication::translate("SecretConfig", "Enter Base64-encoded values. For plain text use data (ConfigMap) or stringData (Secret).", nullptr));
#endif // QT_CONFIG(tooltip)
        field_dataAdd->setText(QCoreApplication::translate("SecretConfig", "Add data", nullptr));
        field_dataEmpty->setText(QCoreApplication::translate("SecretConfig", "Include empty collection", nullptr));
        field_immutable->setText(QCoreApplication::translate("SecretConfig", "Immutable", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("SecretConfig", "Data", nullptr));
        (void)SecretConfig;
    } // retranslateUi

};

namespace Ui {
    class SecretConfig: public Ui_SecretConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SECRETCONFIG_H
