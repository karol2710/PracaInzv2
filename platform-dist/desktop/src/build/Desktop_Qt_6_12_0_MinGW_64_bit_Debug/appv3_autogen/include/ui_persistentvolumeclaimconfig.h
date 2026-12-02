/********************************************************************************
** Form generated from reading UI file 'persistentvolumeclaimconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PERSISTENTVOLUMECLAIMCONFIG_H
#define UI_PERSISTENTVOLUMECLAIMCONFIG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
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

class Ui_PersistentVolumeClaimConfig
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
    QGroupBox *field_spec_accessModes;
    QVBoxLayout *field_spec_accessModesLayout;
    QPushButton *field_spec_accessModesAdd;
    QWidget *field_spec_accessModesRows;
    QVBoxLayout *field_spec_accessModesRowsLayout;
    QCheckBox *field_spec_accessModesEmpty;
    QLabel *field_spec_volumeModeLabel;
    QComboBox *field_spec_volumeMode;
    QLabel *field_spec_resources_requests_storageLabel;
    QLineEdit *field_spec_resources_requests_storage;
    QLabel *field_spec_resources_limits_storageLabel;
    QLineEdit *field_spec_resources_limits_storage;
    QLabel *field_spec_storageClassNameLabel;
    QLineEdit *field_spec_storageClassName;
    QCheckBox *field_spec_storageClassNameEmpty;
    QLabel *field_spec_volumeAttributesClassNameLabel;
    QLineEdit *field_spec_volumeAttributesClassName;
    QLabel *field_spec_volumeNameLabel;
    QLineEdit *field_spec_volumeName;
    QLabel *field_spec_dataSource_apiGroupLabel;
    QLineEdit *field_spec_dataSource_apiGroup;
    QLabel *field_spec_dataSource_kindLabel;
    QLineEdit *field_spec_dataSource_kind;
    QLabel *field_spec_dataSource_nameLabel;
    QLineEdit *field_spec_dataSource_name;
    QLabel *field_spec_dataSourceRef_apiGroupLabel;
    QLineEdit *field_spec_dataSourceRef_apiGroup;
    QLabel *field_spec_dataSourceRef_kindLabel;
    QLineEdit *field_spec_dataSourceRef_kind;
    QLabel *field_spec_dataSourceRef_nameLabel;
    QLineEdit *field_spec_dataSourceRef_name;
    QLabel *field_spec_dataSourceRef_namespaceLabel;
    QLineEdit *field_spec_dataSourceRef_namespace;
    QSpacerItem *spacer1;
    QWidget *section2Page;
    QVBoxLayout *section2Layout;
    QScrollArea *section2Scroll;
    QWidget *section2Content;
    QGridLayout *section2ContentLayout;
    QGroupBox *field_spec_selector_matchLabels;
    QVBoxLayout *field_spec_selector_matchLabelsLayout;
    QPushButton *field_spec_selector_matchLabelsAdd;
    QWidget *field_spec_selector_matchLabelsRows;
    QVBoxLayout *field_spec_selector_matchLabelsRowsLayout;
    QCheckBox *field_spec_selector_matchLabelsEmpty;
    QGroupBox *field_spec_selector_matchExpressions;
    QVBoxLayout *field_spec_selector_matchExpressionsLayout;
    QPushButton *field_spec_selector_matchExpressionsAdd;
    QWidget *field_spec_selector_matchExpressionsRows;
    QVBoxLayout *field_spec_selector_matchExpressionsRowsLayout;
    QCheckBox *field_spec_selector_matchExpressionsEmpty;
    QSpacerItem *spacer2;

    void setupUi(QWidget *PersistentVolumeClaimConfig)
    {
        if (PersistentVolumeClaimConfig->objectName().isEmpty())
            PersistentVolumeClaimConfig->setObjectName("PersistentVolumeClaimConfig");
        PersistentVolumeClaimConfig->resize(540, 520);
        PersistentVolumeClaimConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(PersistentVolumeClaimConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(PersistentVolumeClaimConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(PersistentVolumeClaimConfig);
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
        field_spec_accessModes = new QGroupBox(section1Content);
        field_spec_accessModes->setObjectName("field_spec_accessModes");
        field_spec_accessModesLayout = new QVBoxLayout(field_spec_accessModes);
        field_spec_accessModesLayout->setObjectName("field_spec_accessModesLayout");
        field_spec_accessModesAdd = new QPushButton(field_spec_accessModes);
        field_spec_accessModesAdd->setObjectName("field_spec_accessModesAdd");

        field_spec_accessModesLayout->addWidget(field_spec_accessModesAdd);

        field_spec_accessModesRows = new QWidget(field_spec_accessModes);
        field_spec_accessModesRows->setObjectName("field_spec_accessModesRows");
        field_spec_accessModesRowsLayout = new QVBoxLayout(field_spec_accessModesRows);
        field_spec_accessModesRowsLayout->setObjectName("field_spec_accessModesRowsLayout");
        field_spec_accessModesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_accessModesLayout->addWidget(field_spec_accessModesRows);

        field_spec_accessModesEmpty = new QCheckBox(field_spec_accessModes);
        field_spec_accessModesEmpty->setObjectName("field_spec_accessModesEmpty");

        field_spec_accessModesLayout->addWidget(field_spec_accessModesEmpty);


        section1ContentLayout->addWidget(field_spec_accessModes, 0, 0, 1, 2);

        field_spec_volumeModeLabel = new QLabel(section1Content);
        field_spec_volumeModeLabel->setObjectName("field_spec_volumeModeLabel");
        field_spec_volumeModeLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_volumeModeLabel, 1, 0, 1, 1);

        field_spec_volumeMode = new QComboBox(section1Content);
        field_spec_volumeMode->addItem(QString());
        field_spec_volumeMode->addItem(QString());
        field_spec_volumeMode->addItem(QString());
        field_spec_volumeMode->setObjectName("field_spec_volumeMode");

        section1ContentLayout->addWidget(field_spec_volumeMode, 1, 1, 1, 1);

        field_spec_resources_requests_storageLabel = new QLabel(section1Content);
        field_spec_resources_requests_storageLabel->setObjectName("field_spec_resources_requests_storageLabel");
        field_spec_resources_requests_storageLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_resources_requests_storageLabel, 2, 0, 1, 1);

        field_spec_resources_requests_storage = new QLineEdit(section1Content);
        field_spec_resources_requests_storage->setObjectName("field_spec_resources_requests_storage");

        section1ContentLayout->addWidget(field_spec_resources_requests_storage, 2, 1, 1, 1);

        field_spec_resources_limits_storageLabel = new QLabel(section1Content);
        field_spec_resources_limits_storageLabel->setObjectName("field_spec_resources_limits_storageLabel");
        field_spec_resources_limits_storageLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_resources_limits_storageLabel, 3, 0, 1, 1);

        field_spec_resources_limits_storage = new QLineEdit(section1Content);
        field_spec_resources_limits_storage->setObjectName("field_spec_resources_limits_storage");

        section1ContentLayout->addWidget(field_spec_resources_limits_storage, 3, 1, 1, 1);

        field_spec_storageClassNameLabel = new QLabel(section1Content);
        field_spec_storageClassNameLabel->setObjectName("field_spec_storageClassNameLabel");
        field_spec_storageClassNameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_storageClassNameLabel, 4, 0, 1, 1);

        field_spec_storageClassName = new QLineEdit(section1Content);
        field_spec_storageClassName->setObjectName("field_spec_storageClassName");

        section1ContentLayout->addWidget(field_spec_storageClassName, 4, 1, 1, 1);

        field_spec_storageClassNameEmpty = new QCheckBox(section1Content);
        field_spec_storageClassNameEmpty->setObjectName("field_spec_storageClassNameEmpty");

        section1ContentLayout->addWidget(field_spec_storageClassNameEmpty, 5, 0, 1, 2);

        field_spec_volumeAttributesClassNameLabel = new QLabel(section1Content);
        field_spec_volumeAttributesClassNameLabel->setObjectName("field_spec_volumeAttributesClassNameLabel");
        field_spec_volumeAttributesClassNameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_volumeAttributesClassNameLabel, 6, 0, 1, 1);

        field_spec_volumeAttributesClassName = new QLineEdit(section1Content);
        field_spec_volumeAttributesClassName->setObjectName("field_spec_volumeAttributesClassName");

        section1ContentLayout->addWidget(field_spec_volumeAttributesClassName, 6, 1, 1, 1);

        field_spec_volumeNameLabel = new QLabel(section1Content);
        field_spec_volumeNameLabel->setObjectName("field_spec_volumeNameLabel");
        field_spec_volumeNameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_volumeNameLabel, 7, 0, 1, 1);

        field_spec_volumeName = new QLineEdit(section1Content);
        field_spec_volumeName->setObjectName("field_spec_volumeName");

        section1ContentLayout->addWidget(field_spec_volumeName, 7, 1, 1, 1);

        field_spec_dataSource_apiGroupLabel = new QLabel(section1Content);
        field_spec_dataSource_apiGroupLabel->setObjectName("field_spec_dataSource_apiGroupLabel");
        field_spec_dataSource_apiGroupLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_dataSource_apiGroupLabel, 8, 0, 1, 1);

        field_spec_dataSource_apiGroup = new QLineEdit(section1Content);
        field_spec_dataSource_apiGroup->setObjectName("field_spec_dataSource_apiGroup");

        section1ContentLayout->addWidget(field_spec_dataSource_apiGroup, 8, 1, 1, 1);

        field_spec_dataSource_kindLabel = new QLabel(section1Content);
        field_spec_dataSource_kindLabel->setObjectName("field_spec_dataSource_kindLabel");
        field_spec_dataSource_kindLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_dataSource_kindLabel, 9, 0, 1, 1);

        field_spec_dataSource_kind = new QLineEdit(section1Content);
        field_spec_dataSource_kind->setObjectName("field_spec_dataSource_kind");

        section1ContentLayout->addWidget(field_spec_dataSource_kind, 9, 1, 1, 1);

        field_spec_dataSource_nameLabel = new QLabel(section1Content);
        field_spec_dataSource_nameLabel->setObjectName("field_spec_dataSource_nameLabel");
        field_spec_dataSource_nameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_dataSource_nameLabel, 10, 0, 1, 1);

        field_spec_dataSource_name = new QLineEdit(section1Content);
        field_spec_dataSource_name->setObjectName("field_spec_dataSource_name");

        section1ContentLayout->addWidget(field_spec_dataSource_name, 10, 1, 1, 1);

        field_spec_dataSourceRef_apiGroupLabel = new QLabel(section1Content);
        field_spec_dataSourceRef_apiGroupLabel->setObjectName("field_spec_dataSourceRef_apiGroupLabel");
        field_spec_dataSourceRef_apiGroupLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_dataSourceRef_apiGroupLabel, 11, 0, 1, 1);

        field_spec_dataSourceRef_apiGroup = new QLineEdit(section1Content);
        field_spec_dataSourceRef_apiGroup->setObjectName("field_spec_dataSourceRef_apiGroup");

        section1ContentLayout->addWidget(field_spec_dataSourceRef_apiGroup, 11, 1, 1, 1);

        field_spec_dataSourceRef_kindLabel = new QLabel(section1Content);
        field_spec_dataSourceRef_kindLabel->setObjectName("field_spec_dataSourceRef_kindLabel");
        field_spec_dataSourceRef_kindLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_dataSourceRef_kindLabel, 12, 0, 1, 1);

        field_spec_dataSourceRef_kind = new QLineEdit(section1Content);
        field_spec_dataSourceRef_kind->setObjectName("field_spec_dataSourceRef_kind");

        section1ContentLayout->addWidget(field_spec_dataSourceRef_kind, 12, 1, 1, 1);

        field_spec_dataSourceRef_nameLabel = new QLabel(section1Content);
        field_spec_dataSourceRef_nameLabel->setObjectName("field_spec_dataSourceRef_nameLabel");
        field_spec_dataSourceRef_nameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_dataSourceRef_nameLabel, 13, 0, 1, 1);

        field_spec_dataSourceRef_name = new QLineEdit(section1Content);
        field_spec_dataSourceRef_name->setObjectName("field_spec_dataSourceRef_name");

        section1ContentLayout->addWidget(field_spec_dataSourceRef_name, 13, 1, 1, 1);

        field_spec_dataSourceRef_namespaceLabel = new QLabel(section1Content);
        field_spec_dataSourceRef_namespaceLabel->setObjectName("field_spec_dataSourceRef_namespaceLabel");
        field_spec_dataSourceRef_namespaceLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_dataSourceRef_namespaceLabel, 14, 0, 1, 1);

        field_spec_dataSourceRef_namespace = new QLineEdit(section1Content);
        field_spec_dataSourceRef_namespace->setObjectName("field_spec_dataSourceRef_namespace");

        section1ContentLayout->addWidget(field_spec_dataSourceRef_namespace, 14, 1, 1, 1);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 15, 0, 1, 2);

        section1Scroll->setWidget(section1Content);

        section1Layout->addWidget(section1Scroll);

        toolBox->addItem(section1Page, QString::fromUtf8("Spec"));
        section2Page = new QWidget();
        section2Page->setObjectName("section2Page");
        section2Layout = new QVBoxLayout(section2Page);
        section2Layout->setObjectName("section2Layout");
        section2Scroll = new QScrollArea(section2Page);
        section2Scroll->setObjectName("section2Scroll");
        section2Scroll->setWidgetResizable(true);
        section2Scroll->setMinimumSize(QSize(0, 330));
        section2Scroll->setMaximumSize(QSize(16777215, 460));
        section2Content = new QWidget();
        section2Content->setObjectName("section2Content");
        section2ContentLayout = new QGridLayout(section2Content);
        section2ContentLayout->setObjectName("section2ContentLayout");
        field_spec_selector_matchLabels = new QGroupBox(section2Content);
        field_spec_selector_matchLabels->setObjectName("field_spec_selector_matchLabels");
        field_spec_selector_matchLabelsLayout = new QVBoxLayout(field_spec_selector_matchLabels);
        field_spec_selector_matchLabelsLayout->setObjectName("field_spec_selector_matchLabelsLayout");
        field_spec_selector_matchLabelsAdd = new QPushButton(field_spec_selector_matchLabels);
        field_spec_selector_matchLabelsAdd->setObjectName("field_spec_selector_matchLabelsAdd");

        field_spec_selector_matchLabelsLayout->addWidget(field_spec_selector_matchLabelsAdd);

        field_spec_selector_matchLabelsRows = new QWidget(field_spec_selector_matchLabels);
        field_spec_selector_matchLabelsRows->setObjectName("field_spec_selector_matchLabelsRows");
        field_spec_selector_matchLabelsRowsLayout = new QVBoxLayout(field_spec_selector_matchLabelsRows);
        field_spec_selector_matchLabelsRowsLayout->setObjectName("field_spec_selector_matchLabelsRowsLayout");
        field_spec_selector_matchLabelsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_selector_matchLabelsLayout->addWidget(field_spec_selector_matchLabelsRows);

        field_spec_selector_matchLabelsEmpty = new QCheckBox(field_spec_selector_matchLabels);
        field_spec_selector_matchLabelsEmpty->setObjectName("field_spec_selector_matchLabelsEmpty");

        field_spec_selector_matchLabelsLayout->addWidget(field_spec_selector_matchLabelsEmpty);


        section2ContentLayout->addWidget(field_spec_selector_matchLabels, 0, 0, 1, 2);

        field_spec_selector_matchExpressions = new QGroupBox(section2Content);
        field_spec_selector_matchExpressions->setObjectName("field_spec_selector_matchExpressions");
        field_spec_selector_matchExpressionsLayout = new QVBoxLayout(field_spec_selector_matchExpressions);
        field_spec_selector_matchExpressionsLayout->setObjectName("field_spec_selector_matchExpressionsLayout");
        field_spec_selector_matchExpressionsAdd = new QPushButton(field_spec_selector_matchExpressions);
        field_spec_selector_matchExpressionsAdd->setObjectName("field_spec_selector_matchExpressionsAdd");

        field_spec_selector_matchExpressionsLayout->addWidget(field_spec_selector_matchExpressionsAdd);

        field_spec_selector_matchExpressionsRows = new QWidget(field_spec_selector_matchExpressions);
        field_spec_selector_matchExpressionsRows->setObjectName("field_spec_selector_matchExpressionsRows");
        field_spec_selector_matchExpressionsRowsLayout = new QVBoxLayout(field_spec_selector_matchExpressionsRows);
        field_spec_selector_matchExpressionsRowsLayout->setObjectName("field_spec_selector_matchExpressionsRowsLayout");
        field_spec_selector_matchExpressionsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_selector_matchExpressionsLayout->addWidget(field_spec_selector_matchExpressionsRows);

        field_spec_selector_matchExpressionsEmpty = new QCheckBox(field_spec_selector_matchExpressions);
        field_spec_selector_matchExpressionsEmpty->setObjectName("field_spec_selector_matchExpressionsEmpty");

        field_spec_selector_matchExpressionsLayout->addWidget(field_spec_selector_matchExpressionsEmpty);


        section2ContentLayout->addWidget(field_spec_selector_matchExpressions, 1, 0, 1, 2);

        spacer2 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section2ContentLayout->addItem(spacer2, 2, 0, 1, 2);

        section2Scroll->setWidget(section2Content);

        section2Layout->addWidget(section2Scroll);

        toolBox->addItem(section2Page, QString::fromUtf8("Selector"));

        bodyLayout->addWidget(toolBox);


        verticalLayout->addWidget(resourceWidget);


        retranslateUi(PersistentVolumeClaimConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(PersistentVolumeClaimConfig);
    } // setupUi

    void retranslateUi(QWidget *PersistentVolumeClaimConfig)
    {
        hideResource->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "PersistentVolumeClaim", nullptr));
        nameLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Namespace:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("PersistentVolumeClaimConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("PersistentVolumeClaimConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("PersistentVolumeClaimConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("PersistentVolumeClaimConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("PersistentVolumeClaimConfig", "Metadata", nullptr));
        field_spec_accessModes->setTitle(QCoreApplication::translate("PersistentVolumeClaimConfig", "Access modes", nullptr));
        field_spec_accessModesAdd->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Add Access modes", nullptr));
        field_spec_accessModesEmpty->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Include empty collection", nullptr));
        field_spec_volumeModeLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Volume mode", nullptr));
        field_spec_volumeMode->setItemText(0, QCoreApplication::translate("PersistentVolumeClaimConfig", "(unset)", nullptr));
        field_spec_volumeMode->setItemText(1, QCoreApplication::translate("PersistentVolumeClaimConfig", "Filesystem", nullptr));
        field_spec_volumeMode->setItemText(2, QCoreApplication::translate("PersistentVolumeClaimConfig", "Block", nullptr));

        field_spec_resources_requests_storageLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Requested storage", nullptr));
        field_spec_resources_requests_storage->setPlaceholderText(QCoreApplication::translate("PersistentVolumeClaimConfig", "1Gi", nullptr));
        field_spec_resources_limits_storageLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Storage limit", nullptr));
        field_spec_storageClassNameLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "StorageClass", nullptr));
        field_spec_storageClassName->setPlaceholderText(QCoreApplication::translate("PersistentVolumeClaimConfig", "platform-storageclass", nullptr));
        field_spec_storageClassNameEmpty->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Explicit empty string", nullptr));
        field_spec_volumeAttributesClassNameLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "VolumeAttributesClass", nullptr));
        field_spec_volumeNameLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Bind to PV name", nullptr));
        field_spec_dataSource_apiGroupLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Data source / apiGroup", nullptr));
        field_spec_dataSource_kindLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Data source / kind", nullptr));
        field_spec_dataSource_nameLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Data source / name", nullptr));
        field_spec_dataSourceRef_apiGroupLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Data source reference / apiGroup", nullptr));
        field_spec_dataSourceRef_kindLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Data source reference / kind", nullptr));
        field_spec_dataSourceRef_nameLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Data source reference / name", nullptr));
        field_spec_dataSourceRef_namespaceLabel->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Data source reference / namespace", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("PersistentVolumeClaimConfig", "Spec", nullptr));
        field_spec_selector_matchLabels->setTitle(QCoreApplication::translate("PersistentVolumeClaimConfig", "Match labels", nullptr));
        field_spec_selector_matchLabelsAdd->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Add match label", nullptr));
        field_spec_selector_matchLabelsEmpty->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Include empty collection", nullptr));
        field_spec_selector_matchExpressions->setTitle(QCoreApplication::translate("PersistentVolumeClaimConfig", "Match expressions", nullptr));
        field_spec_selector_matchExpressionsAdd->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Add match expression", nullptr));
        field_spec_selector_matchExpressionsEmpty->setText(QCoreApplication::translate("PersistentVolumeClaimConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("PersistentVolumeClaimConfig", "Selector", nullptr));
        (void)PersistentVolumeClaimConfig;
    } // retranslateUi

};

namespace Ui {
    class PersistentVolumeClaimConfig: public Ui_PersistentVolumeClaimConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PERSISTENTVOLUMECLAIMCONFIG_H
