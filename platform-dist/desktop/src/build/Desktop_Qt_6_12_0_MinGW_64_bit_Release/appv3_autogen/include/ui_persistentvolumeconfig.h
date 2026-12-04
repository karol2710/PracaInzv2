/********************************************************************************
** Form generated from reading UI file 'persistentvolumeconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PERSISTENTVOLUMECONFIG_H
#define UI_PERSISTENTVOLUMECONFIG_H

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

class Ui_PersistentVolumeConfig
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
    QLabel *field_spec_capacity_storageLabel;
    QLineEdit *field_spec_capacity_storage;
    QLabel *field_spec_claimRef_fieldPathLabel;
    QLineEdit *field_spec_claimRef_fieldPath;
    QLabel *field_spec_volumeModeLabel;
    QComboBox *field_spec_volumeMode;
    QLabel *field_spec_storageClassNameLabel;
    QLineEdit *field_spec_storageClassName;
    QCheckBox *field_spec_storageClassNameEmpty;
    QLabel *field_spec_volumeAttributesClassNameLabel;
    QLineEdit *field_spec_volumeAttributesClassName;
    QLabel *field_spec_persistentVolumeReclaimPolicyLabel;
    QComboBox *field_spec_persistentVolumeReclaimPolicy;
    QGroupBox *field_spec_mountOptions;
    QVBoxLayout *field_spec_mountOptionsLayout;
    QPushButton *field_spec_mountOptionsAdd;
    QWidget *field_spec_mountOptionsRows;
    QVBoxLayout *field_spec_mountOptionsRowsLayout;
    QCheckBox *field_spec_mountOptionsEmpty;
    QLabel *field_spec_claimRef_apiVersionLabel;
    QLineEdit *field_spec_claimRef_apiVersion;
    QLabel *field_spec_claimRef_kindLabel;
    QLineEdit *field_spec_claimRef_kind;
    QLabel *field_spec_claimRef_nameLabel;
    QLineEdit *field_spec_claimRef_name;
    QLabel *field_spec_claimRef_namespaceLabel;
    QLineEdit *field_spec_claimRef_namespace;
    QLabel *field_spec_claimRef_uidLabel;
    QLineEdit *field_spec_claimRef_uid;
    QLabel *field_spec_claimRef_resourceVersionLabel;
    QLineEdit *field_spec_claimRef_resourceVersion;
    QSpacerItem *spacer1;
    QWidget *section2Page;
    QVBoxLayout *section2Layout;
    QScrollArea *section2Scroll;
    QWidget *section2Content;
    QGridLayout *section2ContentLayout;
    QGroupBox *field_spec_nodeAffinity_required_nodeSelectorTerms;
    QVBoxLayout *field_spec_nodeAffinity_required_nodeSelectorTermsLayout;
    QPushButton *field_spec_nodeAffinity_required_nodeSelectorTermsAdd;
    QWidget *field_spec_nodeAffinity_required_nodeSelectorTermsRows;
    QVBoxLayout *field_spec_nodeAffinity_required_nodeSelectorTermsRowsLayout;
    QCheckBox *field_spec_nodeAffinity_required_nodeSelectorTermsEmpty;
    QSpacerItem *spacer2;
    QWidget *section3Page;
    QVBoxLayout *section3Layout;
    QScrollArea *section3Scroll;
    QWidget *section3Content;
    QGridLayout *section3ContentLayout;
    QLabel *field_spec_csi_driverLabel;
    QLineEdit *field_spec_csi_driver;
    QLabel *field_spec_csi_volumeHandleLabel;
    QLineEdit *field_spec_csi_volumeHandle;
    QLabel *field_spec_csi_fsTypeLabel;
    QLineEdit *field_spec_csi_fsType;
    QCheckBox *field_spec_csi_readOnly;
    QGroupBox *field_spec_csi_volumeAttributes;
    QVBoxLayout *field_spec_csi_volumeAttributesLayout;
    QPushButton *field_spec_csi_volumeAttributesAdd;
    QWidget *field_spec_csi_volumeAttributesRows;
    QVBoxLayout *field_spec_csi_volumeAttributesRowsLayout;
    QCheckBox *field_spec_csi_volumeAttributesEmpty;
    QLabel *field_spec_csi_controllerPublishSecretRef_nameLabel;
    QLineEdit *field_spec_csi_controllerPublishSecretRef_name;
    QLabel *field_spec_csi_controllerPublishSecretRef_namespaceLabel;
    QLineEdit *field_spec_csi_controllerPublishSecretRef_namespace;
    QLabel *field_spec_csi_nodeStageSecretRef_nameLabel;
    QLineEdit *field_spec_csi_nodeStageSecretRef_name;
    QLabel *field_spec_csi_nodeStageSecretRef_namespaceLabel;
    QLineEdit *field_spec_csi_nodeStageSecretRef_namespace;
    QLabel *field_spec_csi_nodePublishSecretRef_nameLabel;
    QLineEdit *field_spec_csi_nodePublishSecretRef_name;
    QLabel *field_spec_csi_nodePublishSecretRef_namespaceLabel;
    QLineEdit *field_spec_csi_nodePublishSecretRef_namespace;
    QLabel *field_spec_csi_controllerExpandSecretRef_nameLabel;
    QLineEdit *field_spec_csi_controllerExpandSecretRef_name;
    QLabel *field_spec_csi_controllerExpandSecretRef_namespaceLabel;
    QLineEdit *field_spec_csi_controllerExpandSecretRef_namespace;
    QLabel *field_spec_csi_nodeExpandSecretRef_nameLabel;
    QLineEdit *field_spec_csi_nodeExpandSecretRef_name;
    QLabel *field_spec_csi_nodeExpandSecretRef_namespaceLabel;
    QLineEdit *field_spec_csi_nodeExpandSecretRef_namespace;
    QLabel *field_spec_nfs_serverLabel;
    QLineEdit *field_spec_nfs_server;
    QLabel *field_spec_nfs_pathLabel;
    QLineEdit *field_spec_nfs_path;
    QCheckBox *field_spec_nfs_readOnly;
    QLabel *field_spec_local_pathLabel;
    QLineEdit *field_spec_local_path;
    QLabel *field_spec_local_fsTypeLabel;
    QLineEdit *field_spec_local_fsType;
    QLabel *field_spec_hostPath_pathLabel;
    QLineEdit *field_spec_hostPath_path;
    QLabel *field_spec_hostPath_typeLabel;
    QComboBox *field_spec_hostPath_type;
    QSpacerItem *spacer3;

    void setupUi(QWidget *PersistentVolumeConfig)
    {
        if (PersistentVolumeConfig->objectName().isEmpty())
            PersistentVolumeConfig->setObjectName("PersistentVolumeConfig");
        PersistentVolumeConfig->resize(540, 520);
        PersistentVolumeConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(PersistentVolumeConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(PersistentVolumeConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(PersistentVolumeConfig);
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

        field_spec_capacity_storageLabel = new QLabel(section1Content);
        field_spec_capacity_storageLabel->setObjectName("field_spec_capacity_storageLabel");
        field_spec_capacity_storageLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_capacity_storageLabel, 1, 0, 1, 1);

        field_spec_capacity_storage = new QLineEdit(section1Content);
        field_spec_capacity_storage->setObjectName("field_spec_capacity_storage");

        section1ContentLayout->addWidget(field_spec_capacity_storage, 1, 1, 1, 1);

        field_spec_claimRef_fieldPathLabel = new QLabel(section1Content);
        field_spec_claimRef_fieldPathLabel->setObjectName("field_spec_claimRef_fieldPathLabel");
        field_spec_claimRef_fieldPathLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_claimRef_fieldPathLabel, 2, 0, 1, 1);

        field_spec_claimRef_fieldPath = new QLineEdit(section1Content);
        field_spec_claimRef_fieldPath->setObjectName("field_spec_claimRef_fieldPath");

        section1ContentLayout->addWidget(field_spec_claimRef_fieldPath, 2, 1, 1, 1);

        field_spec_volumeModeLabel = new QLabel(section1Content);
        field_spec_volumeModeLabel->setObjectName("field_spec_volumeModeLabel");
        field_spec_volumeModeLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_volumeModeLabel, 3, 0, 1, 1);

        field_spec_volumeMode = new QComboBox(section1Content);
        field_spec_volumeMode->addItem(QString());
        field_spec_volumeMode->addItem(QString());
        field_spec_volumeMode->addItem(QString());
        field_spec_volumeMode->setObjectName("field_spec_volumeMode");

        section1ContentLayout->addWidget(field_spec_volumeMode, 3, 1, 1, 1);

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

        field_spec_persistentVolumeReclaimPolicyLabel = new QLabel(section1Content);
        field_spec_persistentVolumeReclaimPolicyLabel->setObjectName("field_spec_persistentVolumeReclaimPolicyLabel");
        field_spec_persistentVolumeReclaimPolicyLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_persistentVolumeReclaimPolicyLabel, 7, 0, 1, 1);

        field_spec_persistentVolumeReclaimPolicy = new QComboBox(section1Content);
        field_spec_persistentVolumeReclaimPolicy->addItem(QString());
        field_spec_persistentVolumeReclaimPolicy->addItem(QString());
        field_spec_persistentVolumeReclaimPolicy->addItem(QString());
        field_spec_persistentVolumeReclaimPolicy->addItem(QString());
        field_spec_persistentVolumeReclaimPolicy->setObjectName("field_spec_persistentVolumeReclaimPolicy");

        section1ContentLayout->addWidget(field_spec_persistentVolumeReclaimPolicy, 7, 1, 1, 1);

        field_spec_mountOptions = new QGroupBox(section1Content);
        field_spec_mountOptions->setObjectName("field_spec_mountOptions");
        field_spec_mountOptionsLayout = new QVBoxLayout(field_spec_mountOptions);
        field_spec_mountOptionsLayout->setObjectName("field_spec_mountOptionsLayout");
        field_spec_mountOptionsAdd = new QPushButton(field_spec_mountOptions);
        field_spec_mountOptionsAdd->setObjectName("field_spec_mountOptionsAdd");

        field_spec_mountOptionsLayout->addWidget(field_spec_mountOptionsAdd);

        field_spec_mountOptionsRows = new QWidget(field_spec_mountOptions);
        field_spec_mountOptionsRows->setObjectName("field_spec_mountOptionsRows");
        field_spec_mountOptionsRowsLayout = new QVBoxLayout(field_spec_mountOptionsRows);
        field_spec_mountOptionsRowsLayout->setObjectName("field_spec_mountOptionsRowsLayout");
        field_spec_mountOptionsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_mountOptionsLayout->addWidget(field_spec_mountOptionsRows);

        field_spec_mountOptionsEmpty = new QCheckBox(field_spec_mountOptions);
        field_spec_mountOptionsEmpty->setObjectName("field_spec_mountOptionsEmpty");

        field_spec_mountOptionsLayout->addWidget(field_spec_mountOptionsEmpty);


        section1ContentLayout->addWidget(field_spec_mountOptions, 8, 0, 1, 2);

        field_spec_claimRef_apiVersionLabel = new QLabel(section1Content);
        field_spec_claimRef_apiVersionLabel->setObjectName("field_spec_claimRef_apiVersionLabel");
        field_spec_claimRef_apiVersionLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_claimRef_apiVersionLabel, 9, 0, 1, 1);

        field_spec_claimRef_apiVersion = new QLineEdit(section1Content);
        field_spec_claimRef_apiVersion->setObjectName("field_spec_claimRef_apiVersion");

        section1ContentLayout->addWidget(field_spec_claimRef_apiVersion, 9, 1, 1, 1);

        field_spec_claimRef_kindLabel = new QLabel(section1Content);
        field_spec_claimRef_kindLabel->setObjectName("field_spec_claimRef_kindLabel");
        field_spec_claimRef_kindLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_claimRef_kindLabel, 10, 0, 1, 1);

        field_spec_claimRef_kind = new QLineEdit(section1Content);
        field_spec_claimRef_kind->setObjectName("field_spec_claimRef_kind");

        section1ContentLayout->addWidget(field_spec_claimRef_kind, 10, 1, 1, 1);

        field_spec_claimRef_nameLabel = new QLabel(section1Content);
        field_spec_claimRef_nameLabel->setObjectName("field_spec_claimRef_nameLabel");
        field_spec_claimRef_nameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_claimRef_nameLabel, 11, 0, 1, 1);

        field_spec_claimRef_name = new QLineEdit(section1Content);
        field_spec_claimRef_name->setObjectName("field_spec_claimRef_name");

        section1ContentLayout->addWidget(field_spec_claimRef_name, 11, 1, 1, 1);

        field_spec_claimRef_namespaceLabel = new QLabel(section1Content);
        field_spec_claimRef_namespaceLabel->setObjectName("field_spec_claimRef_namespaceLabel");
        field_spec_claimRef_namespaceLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_claimRef_namespaceLabel, 12, 0, 1, 1);

        field_spec_claimRef_namespace = new QLineEdit(section1Content);
        field_spec_claimRef_namespace->setObjectName("field_spec_claimRef_namespace");

        section1ContentLayout->addWidget(field_spec_claimRef_namespace, 12, 1, 1, 1);

        field_spec_claimRef_uidLabel = new QLabel(section1Content);
        field_spec_claimRef_uidLabel->setObjectName("field_spec_claimRef_uidLabel");
        field_spec_claimRef_uidLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_claimRef_uidLabel, 13, 0, 1, 1);

        field_spec_claimRef_uid = new QLineEdit(section1Content);
        field_spec_claimRef_uid->setObjectName("field_spec_claimRef_uid");

        section1ContentLayout->addWidget(field_spec_claimRef_uid, 13, 1, 1, 1);

        field_spec_claimRef_resourceVersionLabel = new QLabel(section1Content);
        field_spec_claimRef_resourceVersionLabel->setObjectName("field_spec_claimRef_resourceVersionLabel");
        field_spec_claimRef_resourceVersionLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_claimRef_resourceVersionLabel, 14, 0, 1, 1);

        field_spec_claimRef_resourceVersion = new QLineEdit(section1Content);
        field_spec_claimRef_resourceVersion->setObjectName("field_spec_claimRef_resourceVersion");

        section1ContentLayout->addWidget(field_spec_claimRef_resourceVersion, 14, 1, 1, 1);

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
        field_spec_nodeAffinity_required_nodeSelectorTerms = new QGroupBox(section2Content);
        field_spec_nodeAffinity_required_nodeSelectorTerms->setObjectName("field_spec_nodeAffinity_required_nodeSelectorTerms");
        field_spec_nodeAffinity_required_nodeSelectorTermsLayout = new QVBoxLayout(field_spec_nodeAffinity_required_nodeSelectorTerms);
        field_spec_nodeAffinity_required_nodeSelectorTermsLayout->setObjectName("field_spec_nodeAffinity_required_nodeSelectorTermsLayout");
        field_spec_nodeAffinity_required_nodeSelectorTermsAdd = new QPushButton(field_spec_nodeAffinity_required_nodeSelectorTerms);
        field_spec_nodeAffinity_required_nodeSelectorTermsAdd->setObjectName("field_spec_nodeAffinity_required_nodeSelectorTermsAdd");

        field_spec_nodeAffinity_required_nodeSelectorTermsLayout->addWidget(field_spec_nodeAffinity_required_nodeSelectorTermsAdd);

        field_spec_nodeAffinity_required_nodeSelectorTermsRows = new QWidget(field_spec_nodeAffinity_required_nodeSelectorTerms);
        field_spec_nodeAffinity_required_nodeSelectorTermsRows->setObjectName("field_spec_nodeAffinity_required_nodeSelectorTermsRows");
        field_spec_nodeAffinity_required_nodeSelectorTermsRowsLayout = new QVBoxLayout(field_spec_nodeAffinity_required_nodeSelectorTermsRows);
        field_spec_nodeAffinity_required_nodeSelectorTermsRowsLayout->setObjectName("field_spec_nodeAffinity_required_nodeSelectorTermsRowsLayout");
        field_spec_nodeAffinity_required_nodeSelectorTermsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_nodeAffinity_required_nodeSelectorTermsLayout->addWidget(field_spec_nodeAffinity_required_nodeSelectorTermsRows);

        field_spec_nodeAffinity_required_nodeSelectorTermsEmpty = new QCheckBox(field_spec_nodeAffinity_required_nodeSelectorTerms);
        field_spec_nodeAffinity_required_nodeSelectorTermsEmpty->setObjectName("field_spec_nodeAffinity_required_nodeSelectorTermsEmpty");

        field_spec_nodeAffinity_required_nodeSelectorTermsLayout->addWidget(field_spec_nodeAffinity_required_nodeSelectorTermsEmpty);


        section2ContentLayout->addWidget(field_spec_nodeAffinity_required_nodeSelectorTerms, 0, 0, 1, 2);

        spacer2 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section2ContentLayout->addItem(spacer2, 1, 0, 1, 2);

        section2Scroll->setWidget(section2Content);

        section2Layout->addWidget(section2Scroll);

        toolBox->addItem(section2Page, QString::fromUtf8("Node affinity"));
        section3Page = new QWidget();
        section3Page->setObjectName("section3Page");
        section3Layout = new QVBoxLayout(section3Page);
        section3Layout->setObjectName("section3Layout");
        section3Scroll = new QScrollArea(section3Page);
        section3Scroll->setObjectName("section3Scroll");
        section3Scroll->setWidgetResizable(true);
        section3Scroll->setMinimumSize(QSize(0, 330));
        section3Scroll->setMaximumSize(QSize(16777215, 460));
        section3Content = new QWidget();
        section3Content->setObjectName("section3Content");
        section3ContentLayout = new QGridLayout(section3Content);
        section3ContentLayout->setObjectName("section3ContentLayout");
        field_spec_csi_driverLabel = new QLabel(section3Content);
        field_spec_csi_driverLabel->setObjectName("field_spec_csi_driverLabel");
        field_spec_csi_driverLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_driverLabel, 0, 0, 1, 1);

        field_spec_csi_driver = new QLineEdit(section3Content);
        field_spec_csi_driver->setObjectName("field_spec_csi_driver");

        section3ContentLayout->addWidget(field_spec_csi_driver, 0, 1, 1, 1);

        field_spec_csi_volumeHandleLabel = new QLabel(section3Content);
        field_spec_csi_volumeHandleLabel->setObjectName("field_spec_csi_volumeHandleLabel");
        field_spec_csi_volumeHandleLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_volumeHandleLabel, 1, 0, 1, 1);

        field_spec_csi_volumeHandle = new QLineEdit(section3Content);
        field_spec_csi_volumeHandle->setObjectName("field_spec_csi_volumeHandle");

        section3ContentLayout->addWidget(field_spec_csi_volumeHandle, 1, 1, 1, 1);

        field_spec_csi_fsTypeLabel = new QLabel(section3Content);
        field_spec_csi_fsTypeLabel->setObjectName("field_spec_csi_fsTypeLabel");
        field_spec_csi_fsTypeLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_fsTypeLabel, 2, 0, 1, 1);

        field_spec_csi_fsType = new QLineEdit(section3Content);
        field_spec_csi_fsType->setObjectName("field_spec_csi_fsType");

        section3ContentLayout->addWidget(field_spec_csi_fsType, 2, 1, 1, 1);

        field_spec_csi_readOnly = new QCheckBox(section3Content);
        field_spec_csi_readOnly->setObjectName("field_spec_csi_readOnly");
        field_spec_csi_readOnly->setTristate(true);

        section3ContentLayout->addWidget(field_spec_csi_readOnly, 3, 0, 1, 2);

        field_spec_csi_volumeAttributes = new QGroupBox(section3Content);
        field_spec_csi_volumeAttributes->setObjectName("field_spec_csi_volumeAttributes");
        field_spec_csi_volumeAttributesLayout = new QVBoxLayout(field_spec_csi_volumeAttributes);
        field_spec_csi_volumeAttributesLayout->setObjectName("field_spec_csi_volumeAttributesLayout");
        field_spec_csi_volumeAttributesAdd = new QPushButton(field_spec_csi_volumeAttributes);
        field_spec_csi_volumeAttributesAdd->setObjectName("field_spec_csi_volumeAttributesAdd");

        field_spec_csi_volumeAttributesLayout->addWidget(field_spec_csi_volumeAttributesAdd);

        field_spec_csi_volumeAttributesRows = new QWidget(field_spec_csi_volumeAttributes);
        field_spec_csi_volumeAttributesRows->setObjectName("field_spec_csi_volumeAttributesRows");
        field_spec_csi_volumeAttributesRowsLayout = new QVBoxLayout(field_spec_csi_volumeAttributesRows);
        field_spec_csi_volumeAttributesRowsLayout->setObjectName("field_spec_csi_volumeAttributesRowsLayout");
        field_spec_csi_volumeAttributesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_csi_volumeAttributesLayout->addWidget(field_spec_csi_volumeAttributesRows);

        field_spec_csi_volumeAttributesEmpty = new QCheckBox(field_spec_csi_volumeAttributes);
        field_spec_csi_volumeAttributesEmpty->setObjectName("field_spec_csi_volumeAttributesEmpty");

        field_spec_csi_volumeAttributesLayout->addWidget(field_spec_csi_volumeAttributesEmpty);


        section3ContentLayout->addWidget(field_spec_csi_volumeAttributes, 4, 0, 1, 2);

        field_spec_csi_controllerPublishSecretRef_nameLabel = new QLabel(section3Content);
        field_spec_csi_controllerPublishSecretRef_nameLabel->setObjectName("field_spec_csi_controllerPublishSecretRef_nameLabel");
        field_spec_csi_controllerPublishSecretRef_nameLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_controllerPublishSecretRef_nameLabel, 5, 0, 1, 1);

        field_spec_csi_controllerPublishSecretRef_name = new QLineEdit(section3Content);
        field_spec_csi_controllerPublishSecretRef_name->setObjectName("field_spec_csi_controllerPublishSecretRef_name");

        section3ContentLayout->addWidget(field_spec_csi_controllerPublishSecretRef_name, 5, 1, 1, 1);

        field_spec_csi_controllerPublishSecretRef_namespaceLabel = new QLabel(section3Content);
        field_spec_csi_controllerPublishSecretRef_namespaceLabel->setObjectName("field_spec_csi_controllerPublishSecretRef_namespaceLabel");
        field_spec_csi_controllerPublishSecretRef_namespaceLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_controllerPublishSecretRef_namespaceLabel, 6, 0, 1, 1);

        field_spec_csi_controllerPublishSecretRef_namespace = new QLineEdit(section3Content);
        field_spec_csi_controllerPublishSecretRef_namespace->setObjectName("field_spec_csi_controllerPublishSecretRef_namespace");

        section3ContentLayout->addWidget(field_spec_csi_controllerPublishSecretRef_namespace, 6, 1, 1, 1);

        field_spec_csi_nodeStageSecretRef_nameLabel = new QLabel(section3Content);
        field_spec_csi_nodeStageSecretRef_nameLabel->setObjectName("field_spec_csi_nodeStageSecretRef_nameLabel");
        field_spec_csi_nodeStageSecretRef_nameLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_nodeStageSecretRef_nameLabel, 7, 0, 1, 1);

        field_spec_csi_nodeStageSecretRef_name = new QLineEdit(section3Content);
        field_spec_csi_nodeStageSecretRef_name->setObjectName("field_spec_csi_nodeStageSecretRef_name");

        section3ContentLayout->addWidget(field_spec_csi_nodeStageSecretRef_name, 7, 1, 1, 1);

        field_spec_csi_nodeStageSecretRef_namespaceLabel = new QLabel(section3Content);
        field_spec_csi_nodeStageSecretRef_namespaceLabel->setObjectName("field_spec_csi_nodeStageSecretRef_namespaceLabel");
        field_spec_csi_nodeStageSecretRef_namespaceLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_nodeStageSecretRef_namespaceLabel, 8, 0, 1, 1);

        field_spec_csi_nodeStageSecretRef_namespace = new QLineEdit(section3Content);
        field_spec_csi_nodeStageSecretRef_namespace->setObjectName("field_spec_csi_nodeStageSecretRef_namespace");

        section3ContentLayout->addWidget(field_spec_csi_nodeStageSecretRef_namespace, 8, 1, 1, 1);

        field_spec_csi_nodePublishSecretRef_nameLabel = new QLabel(section3Content);
        field_spec_csi_nodePublishSecretRef_nameLabel->setObjectName("field_spec_csi_nodePublishSecretRef_nameLabel");
        field_spec_csi_nodePublishSecretRef_nameLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_nodePublishSecretRef_nameLabel, 9, 0, 1, 1);

        field_spec_csi_nodePublishSecretRef_name = new QLineEdit(section3Content);
        field_spec_csi_nodePublishSecretRef_name->setObjectName("field_spec_csi_nodePublishSecretRef_name");

        section3ContentLayout->addWidget(field_spec_csi_nodePublishSecretRef_name, 9, 1, 1, 1);

        field_spec_csi_nodePublishSecretRef_namespaceLabel = new QLabel(section3Content);
        field_spec_csi_nodePublishSecretRef_namespaceLabel->setObjectName("field_spec_csi_nodePublishSecretRef_namespaceLabel");
        field_spec_csi_nodePublishSecretRef_namespaceLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_nodePublishSecretRef_namespaceLabel, 10, 0, 1, 1);

        field_spec_csi_nodePublishSecretRef_namespace = new QLineEdit(section3Content);
        field_spec_csi_nodePublishSecretRef_namespace->setObjectName("field_spec_csi_nodePublishSecretRef_namespace");

        section3ContentLayout->addWidget(field_spec_csi_nodePublishSecretRef_namespace, 10, 1, 1, 1);

        field_spec_csi_controllerExpandSecretRef_nameLabel = new QLabel(section3Content);
        field_spec_csi_controllerExpandSecretRef_nameLabel->setObjectName("field_spec_csi_controllerExpandSecretRef_nameLabel");
        field_spec_csi_controllerExpandSecretRef_nameLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_controllerExpandSecretRef_nameLabel, 11, 0, 1, 1);

        field_spec_csi_controllerExpandSecretRef_name = new QLineEdit(section3Content);
        field_spec_csi_controllerExpandSecretRef_name->setObjectName("field_spec_csi_controllerExpandSecretRef_name");

        section3ContentLayout->addWidget(field_spec_csi_controllerExpandSecretRef_name, 11, 1, 1, 1);

        field_spec_csi_controllerExpandSecretRef_namespaceLabel = new QLabel(section3Content);
        field_spec_csi_controllerExpandSecretRef_namespaceLabel->setObjectName("field_spec_csi_controllerExpandSecretRef_namespaceLabel");
        field_spec_csi_controllerExpandSecretRef_namespaceLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_controllerExpandSecretRef_namespaceLabel, 12, 0, 1, 1);

        field_spec_csi_controllerExpandSecretRef_namespace = new QLineEdit(section3Content);
        field_spec_csi_controllerExpandSecretRef_namespace->setObjectName("field_spec_csi_controllerExpandSecretRef_namespace");

        section3ContentLayout->addWidget(field_spec_csi_controllerExpandSecretRef_namespace, 12, 1, 1, 1);

        field_spec_csi_nodeExpandSecretRef_nameLabel = new QLabel(section3Content);
        field_spec_csi_nodeExpandSecretRef_nameLabel->setObjectName("field_spec_csi_nodeExpandSecretRef_nameLabel");
        field_spec_csi_nodeExpandSecretRef_nameLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_nodeExpandSecretRef_nameLabel, 13, 0, 1, 1);

        field_spec_csi_nodeExpandSecretRef_name = new QLineEdit(section3Content);
        field_spec_csi_nodeExpandSecretRef_name->setObjectName("field_spec_csi_nodeExpandSecretRef_name");

        section3ContentLayout->addWidget(field_spec_csi_nodeExpandSecretRef_name, 13, 1, 1, 1);

        field_spec_csi_nodeExpandSecretRef_namespaceLabel = new QLabel(section3Content);
        field_spec_csi_nodeExpandSecretRef_namespaceLabel->setObjectName("field_spec_csi_nodeExpandSecretRef_namespaceLabel");
        field_spec_csi_nodeExpandSecretRef_namespaceLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_csi_nodeExpandSecretRef_namespaceLabel, 14, 0, 1, 1);

        field_spec_csi_nodeExpandSecretRef_namespace = new QLineEdit(section3Content);
        field_spec_csi_nodeExpandSecretRef_namespace->setObjectName("field_spec_csi_nodeExpandSecretRef_namespace");

        section3ContentLayout->addWidget(field_spec_csi_nodeExpandSecretRef_namespace, 14, 1, 1, 1);

        field_spec_nfs_serverLabel = new QLabel(section3Content);
        field_spec_nfs_serverLabel->setObjectName("field_spec_nfs_serverLabel");
        field_spec_nfs_serverLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_nfs_serverLabel, 15, 0, 1, 1);

        field_spec_nfs_server = new QLineEdit(section3Content);
        field_spec_nfs_server->setObjectName("field_spec_nfs_server");

        section3ContentLayout->addWidget(field_spec_nfs_server, 15, 1, 1, 1);

        field_spec_nfs_pathLabel = new QLabel(section3Content);
        field_spec_nfs_pathLabel->setObjectName("field_spec_nfs_pathLabel");
        field_spec_nfs_pathLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_nfs_pathLabel, 16, 0, 1, 1);

        field_spec_nfs_path = new QLineEdit(section3Content);
        field_spec_nfs_path->setObjectName("field_spec_nfs_path");

        section3ContentLayout->addWidget(field_spec_nfs_path, 16, 1, 1, 1);

        field_spec_nfs_readOnly = new QCheckBox(section3Content);
        field_spec_nfs_readOnly->setObjectName("field_spec_nfs_readOnly");
        field_spec_nfs_readOnly->setTristate(true);

        section3ContentLayout->addWidget(field_spec_nfs_readOnly, 17, 0, 1, 2);

        field_spec_local_pathLabel = new QLabel(section3Content);
        field_spec_local_pathLabel->setObjectName("field_spec_local_pathLabel");
        field_spec_local_pathLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_local_pathLabel, 18, 0, 1, 1);

        field_spec_local_path = new QLineEdit(section3Content);
        field_spec_local_path->setObjectName("field_spec_local_path");

        section3ContentLayout->addWidget(field_spec_local_path, 18, 1, 1, 1);

        field_spec_local_fsTypeLabel = new QLabel(section3Content);
        field_spec_local_fsTypeLabel->setObjectName("field_spec_local_fsTypeLabel");
        field_spec_local_fsTypeLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_local_fsTypeLabel, 19, 0, 1, 1);

        field_spec_local_fsType = new QLineEdit(section3Content);
        field_spec_local_fsType->setObjectName("field_spec_local_fsType");

        section3ContentLayout->addWidget(field_spec_local_fsType, 19, 1, 1, 1);

        field_spec_hostPath_pathLabel = new QLabel(section3Content);
        field_spec_hostPath_pathLabel->setObjectName("field_spec_hostPath_pathLabel");
        field_spec_hostPath_pathLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_hostPath_pathLabel, 20, 0, 1, 1);

        field_spec_hostPath_path = new QLineEdit(section3Content);
        field_spec_hostPath_path->setObjectName("field_spec_hostPath_path");

        section3ContentLayout->addWidget(field_spec_hostPath_path, 20, 1, 1, 1);

        field_spec_hostPath_typeLabel = new QLabel(section3Content);
        field_spec_hostPath_typeLabel->setObjectName("field_spec_hostPath_typeLabel");
        field_spec_hostPath_typeLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_hostPath_typeLabel, 21, 0, 1, 1);

        field_spec_hostPath_type = new QComboBox(section3Content);
        field_spec_hostPath_type->addItem(QString());
        field_spec_hostPath_type->addItem(QString());
        field_spec_hostPath_type->addItem(QString());
        field_spec_hostPath_type->addItem(QString());
        field_spec_hostPath_type->addItem(QString());
        field_spec_hostPath_type->addItem(QString());
        field_spec_hostPath_type->addItem(QString());
        field_spec_hostPath_type->addItem(QString());
        field_spec_hostPath_type->setObjectName("field_spec_hostPath_type");

        section3ContentLayout->addWidget(field_spec_hostPath_type, 21, 1, 1, 1);

        spacer3 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section3ContentLayout->addItem(spacer3, 22, 0, 1, 2);

        section3Scroll->setWidget(section3Content);

        section3Layout->addWidget(section3Scroll);

        toolBox->addItem(section3Page, QString::fromUtf8("Volume sources"));

        bodyLayout->addWidget(toolBox);


        verticalLayout->addWidget(resourceWidget);


        retranslateUi(PersistentVolumeConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(PersistentVolumeConfig);
    } // setupUi

    void retranslateUi(QWidget *PersistentVolumeConfig)
    {
        hideResource->setText(QCoreApplication::translate("PersistentVolumeConfig", "PersistentVolume", nullptr));
        nameLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Scope:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("PersistentVolumeConfig", "v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("PersistentVolumeConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("PersistentVolumeConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("PersistentVolumeConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("PersistentVolumeConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("PersistentVolumeConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("PersistentVolumeConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("PersistentVolumeConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("PersistentVolumeConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("PersistentVolumeConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("PersistentVolumeConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("PersistentVolumeConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("PersistentVolumeConfig", "Metadata", nullptr));
        field_spec_accessModes->setTitle(QCoreApplication::translate("PersistentVolumeConfig", "Access modes", nullptr));
        field_spec_accessModesAdd->setText(QCoreApplication::translate("PersistentVolumeConfig", "Add Access modes", nullptr));
        field_spec_accessModesEmpty->setText(QCoreApplication::translate("PersistentVolumeConfig", "Include empty collection", nullptr));
        field_spec_capacity_storageLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Storage capacity:", nullptr));
        field_spec_capacity_storage->setPlaceholderText(QCoreApplication::translate("PersistentVolumeConfig", "10Gi", nullptr));
        field_spec_claimRef_fieldPathLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Claim reference / Field path:", nullptr));
        field_spec_volumeModeLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Volume mode", nullptr));
        field_spec_volumeMode->setItemText(0, QCoreApplication::translate("PersistentVolumeConfig", "(unset)", nullptr));
        field_spec_volumeMode->setItemText(1, QCoreApplication::translate("PersistentVolumeConfig", "Filesystem", nullptr));
        field_spec_volumeMode->setItemText(2, QCoreApplication::translate("PersistentVolumeConfig", "Block", nullptr));

        field_spec_storageClassNameLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "StorageClass", nullptr));
        field_spec_storageClassName->setPlaceholderText(QCoreApplication::translate("PersistentVolumeConfig", "platform-storageclass", nullptr));
        field_spec_storageClassNameEmpty->setText(QCoreApplication::translate("PersistentVolumeConfig", "Explicit empty string", nullptr));
        field_spec_volumeAttributesClassNameLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "VolumeAttributesClass", nullptr));
        field_spec_persistentVolumeReclaimPolicyLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Reclaim policy", nullptr));
        field_spec_persistentVolumeReclaimPolicy->setItemText(0, QCoreApplication::translate("PersistentVolumeConfig", "(unset)", nullptr));
        field_spec_persistentVolumeReclaimPolicy->setItemText(1, QCoreApplication::translate("PersistentVolumeConfig", "Retain", nullptr));
        field_spec_persistentVolumeReclaimPolicy->setItemText(2, QCoreApplication::translate("PersistentVolumeConfig", "Delete", nullptr));
        field_spec_persistentVolumeReclaimPolicy->setItemText(3, QCoreApplication::translate("PersistentVolumeConfig", "Recycle", nullptr));

        field_spec_mountOptions->setTitle(QCoreApplication::translate("PersistentVolumeConfig", "Mount options", nullptr));
        field_spec_mountOptionsAdd->setText(QCoreApplication::translate("PersistentVolumeConfig", "Add Mount options", nullptr));
        field_spec_mountOptionsEmpty->setText(QCoreApplication::translate("PersistentVolumeConfig", "Include empty collection", nullptr));
        field_spec_claimRef_apiVersionLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Claim reference / apiVersion", nullptr));
        field_spec_claimRef_kindLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Claim reference / kind", nullptr));
        field_spec_claimRef_nameLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Claim reference / name", nullptr));
        field_spec_claimRef_namespaceLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Claim reference / namespace", nullptr));
        field_spec_claimRef_uidLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Claim reference / uid", nullptr));
        field_spec_claimRef_resourceVersionLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Claim reference / resourceVersion", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("PersistentVolumeConfig", "Spec", nullptr));
        field_spec_nodeAffinity_required_nodeSelectorTerms->setTitle(QCoreApplication::translate("PersistentVolumeConfig", "Node affinity / required / nodeSelectorTerms", nullptr));
        field_spec_nodeAffinity_required_nodeSelectorTermsAdd->setText(QCoreApplication::translate("PersistentVolumeConfig", "Add nodeSelectorTerms", nullptr));
        field_spec_nodeAffinity_required_nodeSelectorTermsEmpty->setText(QCoreApplication::translate("PersistentVolumeConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("PersistentVolumeConfig", "Node affinity", nullptr));
        field_spec_csi_driverLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / driver", nullptr));
        field_spec_csi_volumeHandleLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / volumeHandle", nullptr));
        field_spec_csi_fsTypeLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / fsType", nullptr));
        field_spec_csi_readOnly->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / readOnly", nullptr));
        field_spec_csi_volumeAttributes->setTitle(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / volumeAttributes", nullptr));
        field_spec_csi_volumeAttributesAdd->setText(QCoreApplication::translate("PersistentVolumeConfig", "Add volumeAttributes", nullptr));
        field_spec_csi_volumeAttributesEmpty->setText(QCoreApplication::translate("PersistentVolumeConfig", "Include empty collection", nullptr));
        field_spec_csi_controllerPublishSecretRef_nameLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / controllerPublishSecretRef / name", nullptr));
        field_spec_csi_controllerPublishSecretRef_namespaceLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / controllerPublishSecretRef / namespace", nullptr));
        field_spec_csi_nodeStageSecretRef_nameLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / nodeStageSecretRef / name", nullptr));
        field_spec_csi_nodeStageSecretRef_namespaceLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / nodeStageSecretRef / namespace", nullptr));
        field_spec_csi_nodePublishSecretRef_nameLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / nodePublishSecretRef / name", nullptr));
        field_spec_csi_nodePublishSecretRef_namespaceLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / nodePublishSecretRef / namespace", nullptr));
        field_spec_csi_controllerExpandSecretRef_nameLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / controllerExpandSecretRef / name", nullptr));
        field_spec_csi_controllerExpandSecretRef_namespaceLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / controllerExpandSecretRef / namespace", nullptr));
        field_spec_csi_nodeExpandSecretRef_nameLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / nodeExpandSecretRef / name", nullptr));
        field_spec_csi_nodeExpandSecretRef_namespaceLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "CSI volume source / nodeExpandSecretRef / namespace", nullptr));
        field_spec_nfs_serverLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "NFS volume source / server", nullptr));
        field_spec_nfs_pathLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "NFS volume source / path", nullptr));
        field_spec_nfs_readOnly->setText(QCoreApplication::translate("PersistentVolumeConfig", "NFS volume source / readOnly", nullptr));
        field_spec_local_pathLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Local volume source / path", nullptr));
        field_spec_local_fsTypeLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "Local volume source / fsType", nullptr));
        field_spec_hostPath_pathLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "HostPath volume source / path", nullptr));
        field_spec_hostPath_typeLabel->setText(QCoreApplication::translate("PersistentVolumeConfig", "HostPath volume source / type", nullptr));
        field_spec_hostPath_type->setItemText(0, QCoreApplication::translate("PersistentVolumeConfig", "(unset)", nullptr));
        field_spec_hostPath_type->setItemText(1, QCoreApplication::translate("PersistentVolumeConfig", "DirectoryOrCreate", nullptr));
        field_spec_hostPath_type->setItemText(2, QCoreApplication::translate("PersistentVolumeConfig", "Directory", nullptr));
        field_spec_hostPath_type->setItemText(3, QCoreApplication::translate("PersistentVolumeConfig", "FileOrCreate", nullptr));
        field_spec_hostPath_type->setItemText(4, QCoreApplication::translate("PersistentVolumeConfig", "File", nullptr));
        field_spec_hostPath_type->setItemText(5, QCoreApplication::translate("PersistentVolumeConfig", "Socket", nullptr));
        field_spec_hostPath_type->setItemText(6, QCoreApplication::translate("PersistentVolumeConfig", "CharDevice", nullptr));
        field_spec_hostPath_type->setItemText(7, QCoreApplication::translate("PersistentVolumeConfig", "BlockDevice", nullptr));

        toolBox->setItemText(toolBox->indexOf(section3Page), QCoreApplication::translate("PersistentVolumeConfig", "Volume sources", nullptr));
        (void)PersistentVolumeConfig;
    } // retranslateUi

};

namespace Ui {
    class PersistentVolumeConfig: public Ui_PersistentVolumeConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PERSISTENTVOLUMECONFIG_H
