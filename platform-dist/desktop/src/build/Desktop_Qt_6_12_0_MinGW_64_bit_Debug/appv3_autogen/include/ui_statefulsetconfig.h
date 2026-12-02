/********************************************************************************
** Form generated from reading UI file 'statefulsetconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STATEFULSETCONFIG_H
#define UI_STATEFULSETCONFIG_H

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

class Ui_StatefulSetConfig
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
    QLabel *field_spec_replicasLabel;
    QLineEdit *field_spec_replicas;
    QLabel *field_spec_minReadySecondsLabel;
    QLineEdit *field_spec_minReadySeconds;
    QLabel *field_spec_serviceNameLabel;
    QLineEdit *field_spec_serviceName;
    QLabel *field_spec_podManagementPolicyLabel;
    QComboBox *field_spec_podManagementPolicy;
    QLabel *field_spec_revisionHistoryLimitLabel;
    QLineEdit *field_spec_revisionHistoryLimit;
    QLabel *field_spec_updateStrategy_typeLabel;
    QComboBox *field_spec_updateStrategy_type;
    QLabel *field_spec_updateStrategy_rollingUpdate_partitionLabel;
    QLineEdit *field_spec_updateStrategy_rollingUpdate_partition;
    QLabel *field_spec_updateStrategy_rollingUpdate_maxUnavailableLabel;
    QLineEdit *field_spec_updateStrategy_rollingUpdate_maxUnavailable;
    QLabel *field_spec_ordinals_startLabel;
    QLineEdit *field_spec_ordinals_start;
    QLabel *field_spec_persistentVolumeClaimRetentionPolicy_whenDeletedLabel;
    QComboBox *field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted;
    QLabel *field_spec_persistentVolumeClaimRetentionPolicy_whenScaledLabel;
    QComboBox *field_spec_persistentVolumeClaimRetentionPolicy_whenScaled;
    QSpacerItem *spacer1;
    QWidget *section2Page;
    QVBoxLayout *section2Layout;
    QScrollArea *section2Scroll;
    QWidget *section2Content;
    QGridLayout *section2ContentLayout;
    QGroupBox *field_spec_volumeClaimTemplates;
    QVBoxLayout *field_spec_volumeClaimTemplatesLayout;
    QPushButton *field_spec_volumeClaimTemplatesAdd;
    QWidget *field_spec_volumeClaimTemplatesRows;
    QVBoxLayout *field_spec_volumeClaimTemplatesRowsLayout;
    QCheckBox *field_spec_volumeClaimTemplatesEmpty;
    QSpacerItem *spacer2;
    QWidget *section3Page;
    QVBoxLayout *section3Layout;
    QScrollArea *section3Scroll;
    QWidget *section3Content;
    QGridLayout *section3ContentLayout;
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
    QSpacerItem *spacer3;
    QPushButton *BaddPod;
    QWidget *podTemplatePanel;
    QVBoxLayout *podTemplateLayout;

    void setupUi(QWidget *StatefulSetConfig)
    {
        if (StatefulSetConfig->objectName().isEmpty())
            StatefulSetConfig->setObjectName("StatefulSetConfig");
        StatefulSetConfig->resize(540, 520);
        StatefulSetConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(StatefulSetConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(StatefulSetConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(StatefulSetConfig);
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
        field_spec_replicasLabel = new QLabel(section1Content);
        field_spec_replicasLabel->setObjectName("field_spec_replicasLabel");
        field_spec_replicasLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_replicasLabel, 0, 0, 1, 1);

        field_spec_replicas = new QLineEdit(section1Content);
        field_spec_replicas->setObjectName("field_spec_replicas");

        section1ContentLayout->addWidget(field_spec_replicas, 0, 1, 1, 1);

        field_spec_minReadySecondsLabel = new QLabel(section1Content);
        field_spec_minReadySecondsLabel->setObjectName("field_spec_minReadySecondsLabel");
        field_spec_minReadySecondsLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_minReadySecondsLabel, 1, 0, 1, 1);

        field_spec_minReadySeconds = new QLineEdit(section1Content);
        field_spec_minReadySeconds->setObjectName("field_spec_minReadySeconds");

        section1ContentLayout->addWidget(field_spec_minReadySeconds, 1, 1, 1, 1);

        field_spec_serviceNameLabel = new QLabel(section1Content);
        field_spec_serviceNameLabel->setObjectName("field_spec_serviceNameLabel");
        field_spec_serviceNameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_serviceNameLabel, 2, 0, 1, 1);

        field_spec_serviceName = new QLineEdit(section1Content);
        field_spec_serviceName->setObjectName("field_spec_serviceName");

        section1ContentLayout->addWidget(field_spec_serviceName, 2, 1, 1, 1);

        field_spec_podManagementPolicyLabel = new QLabel(section1Content);
        field_spec_podManagementPolicyLabel->setObjectName("field_spec_podManagementPolicyLabel");
        field_spec_podManagementPolicyLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_podManagementPolicyLabel, 3, 0, 1, 1);

        field_spec_podManagementPolicy = new QComboBox(section1Content);
        field_spec_podManagementPolicy->addItem(QString());
        field_spec_podManagementPolicy->addItem(QString());
        field_spec_podManagementPolicy->addItem(QString());
        field_spec_podManagementPolicy->setObjectName("field_spec_podManagementPolicy");

        section1ContentLayout->addWidget(field_spec_podManagementPolicy, 3, 1, 1, 1);

        field_spec_revisionHistoryLimitLabel = new QLabel(section1Content);
        field_spec_revisionHistoryLimitLabel->setObjectName("field_spec_revisionHistoryLimitLabel");
        field_spec_revisionHistoryLimitLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_revisionHistoryLimitLabel, 4, 0, 1, 1);

        field_spec_revisionHistoryLimit = new QLineEdit(section1Content);
        field_spec_revisionHistoryLimit->setObjectName("field_spec_revisionHistoryLimit");

        section1ContentLayout->addWidget(field_spec_revisionHistoryLimit, 4, 1, 1, 1);

        field_spec_updateStrategy_typeLabel = new QLabel(section1Content);
        field_spec_updateStrategy_typeLabel->setObjectName("field_spec_updateStrategy_typeLabel");
        field_spec_updateStrategy_typeLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_updateStrategy_typeLabel, 5, 0, 1, 1);

        field_spec_updateStrategy_type = new QComboBox(section1Content);
        field_spec_updateStrategy_type->addItem(QString());
        field_spec_updateStrategy_type->addItem(QString());
        field_spec_updateStrategy_type->addItem(QString());
        field_spec_updateStrategy_type->setObjectName("field_spec_updateStrategy_type");

        section1ContentLayout->addWidget(field_spec_updateStrategy_type, 5, 1, 1, 1);

        field_spec_updateStrategy_rollingUpdate_partitionLabel = new QLabel(section1Content);
        field_spec_updateStrategy_rollingUpdate_partitionLabel->setObjectName("field_spec_updateStrategy_rollingUpdate_partitionLabel");
        field_spec_updateStrategy_rollingUpdate_partitionLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_updateStrategy_rollingUpdate_partitionLabel, 6, 0, 1, 1);

        field_spec_updateStrategy_rollingUpdate_partition = new QLineEdit(section1Content);
        field_spec_updateStrategy_rollingUpdate_partition->setObjectName("field_spec_updateStrategy_rollingUpdate_partition");

        section1ContentLayout->addWidget(field_spec_updateStrategy_rollingUpdate_partition, 6, 1, 1, 1);

        field_spec_updateStrategy_rollingUpdate_maxUnavailableLabel = new QLabel(section1Content);
        field_spec_updateStrategy_rollingUpdate_maxUnavailableLabel->setObjectName("field_spec_updateStrategy_rollingUpdate_maxUnavailableLabel");
        field_spec_updateStrategy_rollingUpdate_maxUnavailableLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_updateStrategy_rollingUpdate_maxUnavailableLabel, 7, 0, 1, 1);

        field_spec_updateStrategy_rollingUpdate_maxUnavailable = new QLineEdit(section1Content);
        field_spec_updateStrategy_rollingUpdate_maxUnavailable->setObjectName("field_spec_updateStrategy_rollingUpdate_maxUnavailable");

        section1ContentLayout->addWidget(field_spec_updateStrategy_rollingUpdate_maxUnavailable, 7, 1, 1, 1);

        field_spec_ordinals_startLabel = new QLabel(section1Content);
        field_spec_ordinals_startLabel->setObjectName("field_spec_ordinals_startLabel");
        field_spec_ordinals_startLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_ordinals_startLabel, 8, 0, 1, 1);

        field_spec_ordinals_start = new QLineEdit(section1Content);
        field_spec_ordinals_start->setObjectName("field_spec_ordinals_start");

        section1ContentLayout->addWidget(field_spec_ordinals_start, 8, 1, 1, 1);

        field_spec_persistentVolumeClaimRetentionPolicy_whenDeletedLabel = new QLabel(section1Content);
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeletedLabel->setObjectName("field_spec_persistentVolumeClaimRetentionPolicy_whenDeletedLabel");
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeletedLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_persistentVolumeClaimRetentionPolicy_whenDeletedLabel, 9, 0, 1, 1);

        field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted = new QComboBox(section1Content);
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted->addItem(QString());
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted->addItem(QString());
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted->addItem(QString());
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted->setObjectName("field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted");

        section1ContentLayout->addWidget(field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted, 9, 1, 1, 1);

        field_spec_persistentVolumeClaimRetentionPolicy_whenScaledLabel = new QLabel(section1Content);
        field_spec_persistentVolumeClaimRetentionPolicy_whenScaledLabel->setObjectName("field_spec_persistentVolumeClaimRetentionPolicy_whenScaledLabel");
        field_spec_persistentVolumeClaimRetentionPolicy_whenScaledLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_persistentVolumeClaimRetentionPolicy_whenScaledLabel, 10, 0, 1, 1);

        field_spec_persistentVolumeClaimRetentionPolicy_whenScaled = new QComboBox(section1Content);
        field_spec_persistentVolumeClaimRetentionPolicy_whenScaled->addItem(QString());
        field_spec_persistentVolumeClaimRetentionPolicy_whenScaled->addItem(QString());
        field_spec_persistentVolumeClaimRetentionPolicy_whenScaled->addItem(QString());
        field_spec_persistentVolumeClaimRetentionPolicy_whenScaled->setObjectName("field_spec_persistentVolumeClaimRetentionPolicy_whenScaled");

        section1ContentLayout->addWidget(field_spec_persistentVolumeClaimRetentionPolicy_whenScaled, 10, 1, 1, 1);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 11, 0, 1, 2);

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
        field_spec_volumeClaimTemplates = new QGroupBox(section2Content);
        field_spec_volumeClaimTemplates->setObjectName("field_spec_volumeClaimTemplates");
        field_spec_volumeClaimTemplatesLayout = new QVBoxLayout(field_spec_volumeClaimTemplates);
        field_spec_volumeClaimTemplatesLayout->setObjectName("field_spec_volumeClaimTemplatesLayout");
        field_spec_volumeClaimTemplatesAdd = new QPushButton(field_spec_volumeClaimTemplates);
        field_spec_volumeClaimTemplatesAdd->setObjectName("field_spec_volumeClaimTemplatesAdd");

        field_spec_volumeClaimTemplatesLayout->addWidget(field_spec_volumeClaimTemplatesAdd);

        field_spec_volumeClaimTemplatesRows = new QWidget(field_spec_volumeClaimTemplates);
        field_spec_volumeClaimTemplatesRows->setObjectName("field_spec_volumeClaimTemplatesRows");
        field_spec_volumeClaimTemplatesRowsLayout = new QVBoxLayout(field_spec_volumeClaimTemplatesRows);
        field_spec_volumeClaimTemplatesRowsLayout->setObjectName("field_spec_volumeClaimTemplatesRowsLayout");
        field_spec_volumeClaimTemplatesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_volumeClaimTemplatesLayout->addWidget(field_spec_volumeClaimTemplatesRows);

        field_spec_volumeClaimTemplatesEmpty = new QCheckBox(field_spec_volumeClaimTemplates);
        field_spec_volumeClaimTemplatesEmpty->setObjectName("field_spec_volumeClaimTemplatesEmpty");

        field_spec_volumeClaimTemplatesLayout->addWidget(field_spec_volumeClaimTemplatesEmpty);


        section2ContentLayout->addWidget(field_spec_volumeClaimTemplates, 0, 0, 1, 2);

        spacer2 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section2ContentLayout->addItem(spacer2, 1, 0, 1, 2);

        section2Scroll->setWidget(section2Content);

        section2Layout->addWidget(section2Scroll);

        toolBox->addItem(section2Page, QString::fromUtf8("Volume claims"));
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
        field_spec_selector_matchLabels = new QGroupBox(section3Content);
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


        section3ContentLayout->addWidget(field_spec_selector_matchLabels, 0, 0, 1, 2);

        field_spec_selector_matchExpressions = new QGroupBox(section3Content);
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


        section3ContentLayout->addWidget(field_spec_selector_matchExpressions, 1, 0, 1, 2);

        spacer3 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section3ContentLayout->addItem(spacer3, 2, 0, 1, 2);

        section3Scroll->setWidget(section3Content);

        section3Layout->addWidget(section3Scroll);

        toolBox->addItem(section3Page, QString::fromUtf8("Selector"));

        bodyLayout->addWidget(toolBox);

        BaddPod = new QPushButton(resourceWidget);
        BaddPod->setObjectName("BaddPod");

        bodyLayout->addWidget(BaddPod);

        podTemplatePanel = new QWidget(resourceWidget);
        podTemplatePanel->setObjectName("podTemplatePanel");
        podTemplateLayout = new QVBoxLayout(podTemplatePanel);
        podTemplateLayout->setObjectName("podTemplateLayout");
        podTemplateLayout->setContentsMargins(0, 0, 0, 0);

        bodyLayout->addWidget(podTemplatePanel);


        verticalLayout->addWidget(resourceWidget);


        retranslateUi(StatefulSetConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(StatefulSetConfig);
    } // setupUi

    void retranslateUi(QWidget *StatefulSetConfig)
    {
        hideResource->setText(QCoreApplication::translate("StatefulSetConfig", "StatefulSet", nullptr));
        nameLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Namespace:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("StatefulSetConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("StatefulSetConfig", "apps/v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("StatefulSetConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("StatefulSetConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("StatefulSetConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("StatefulSetConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("StatefulSetConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("StatefulSetConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("StatefulSetConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("StatefulSetConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("StatefulSetConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("StatefulSetConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("StatefulSetConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("StatefulSetConfig", "Metadata", nullptr));
        field_spec_replicasLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Replicas", nullptr));
        field_spec_replicas->setPlaceholderText(QCoreApplication::translate("StatefulSetConfig", "2", nullptr));
        field_spec_minReadySecondsLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Minimum ready (s)", nullptr));
        field_spec_minReadySeconds->setPlaceholderText(QCoreApplication::translate("StatefulSetConfig", "0", nullptr));
        field_spec_serviceNameLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Governing Service", nullptr));
        field_spec_serviceName->setPlaceholderText(QCoreApplication::translate("StatefulSetConfig", "example-headless", nullptr));
        field_spec_podManagementPolicyLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Pod management policy", nullptr));
        field_spec_podManagementPolicy->setItemText(0, QCoreApplication::translate("StatefulSetConfig", "(unset)", nullptr));
        field_spec_podManagementPolicy->setItemText(1, QCoreApplication::translate("StatefulSetConfig", "OrderedReady", nullptr));
        field_spec_podManagementPolicy->setItemText(2, QCoreApplication::translate("StatefulSetConfig", "Parallel", nullptr));

        field_spec_revisionHistoryLimitLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Revision history limit", nullptr));
        field_spec_revisionHistoryLimit->setPlaceholderText(QCoreApplication::translate("StatefulSetConfig", "3", nullptr));
        field_spec_updateStrategy_typeLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Update strategy", nullptr));
        field_spec_updateStrategy_type->setItemText(0, QCoreApplication::translate("StatefulSetConfig", "(unset)", nullptr));
        field_spec_updateStrategy_type->setItemText(1, QCoreApplication::translate("StatefulSetConfig", "RollingUpdate", nullptr));
        field_spec_updateStrategy_type->setItemText(2, QCoreApplication::translate("StatefulSetConfig", "OnDelete", nullptr));

        field_spec_updateStrategy_rollingUpdate_partitionLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Rolling update partition", nullptr));
        field_spec_updateStrategy_rollingUpdate_partition->setPlaceholderText(QCoreApplication::translate("StatefulSetConfig", "0", nullptr));
        field_spec_updateStrategy_rollingUpdate_maxUnavailableLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Rolling max unavailable", nullptr));
        field_spec_updateStrategy_rollingUpdate_maxUnavailable->setPlaceholderText(QCoreApplication::translate("StatefulSetConfig", "1 or 25%", nullptr));
        field_spec_ordinals_startLabel->setText(QCoreApplication::translate("StatefulSetConfig", "Start ordinal", nullptr));
        field_spec_ordinals_start->setPlaceholderText(QCoreApplication::translate("StatefulSetConfig", "0", nullptr));
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeletedLabel->setText(QCoreApplication::translate("StatefulSetConfig", "PVC when deleted", nullptr));
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted->setItemText(0, QCoreApplication::translate("StatefulSetConfig", "(unset)", nullptr));
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted->setItemText(1, QCoreApplication::translate("StatefulSetConfig", "Retain", nullptr));
        field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted->setItemText(2, QCoreApplication::translate("StatefulSetConfig", "Delete", nullptr));

        field_spec_persistentVolumeClaimRetentionPolicy_whenScaledLabel->setText(QCoreApplication::translate("StatefulSetConfig", "PVC when scaled", nullptr));
        field_spec_persistentVolumeClaimRetentionPolicy_whenScaled->setItemText(0, QCoreApplication::translate("StatefulSetConfig", "(unset)", nullptr));
        field_spec_persistentVolumeClaimRetentionPolicy_whenScaled->setItemText(1, QCoreApplication::translate("StatefulSetConfig", "Retain", nullptr));
        field_spec_persistentVolumeClaimRetentionPolicy_whenScaled->setItemText(2, QCoreApplication::translate("StatefulSetConfig", "Delete", nullptr));

        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("StatefulSetConfig", "Spec", nullptr));
        field_spec_volumeClaimTemplates->setTitle(QCoreApplication::translate("StatefulSetConfig", "Volume claim templates", nullptr));
        field_spec_volumeClaimTemplatesAdd->setText(QCoreApplication::translate("StatefulSetConfig", "Add PVC template", nullptr));
        field_spec_volumeClaimTemplatesEmpty->setText(QCoreApplication::translate("StatefulSetConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("StatefulSetConfig", "Volume claims", nullptr));
        field_spec_selector_matchLabels->setTitle(QCoreApplication::translate("StatefulSetConfig", "Match labels", nullptr));
        field_spec_selector_matchLabelsAdd->setText(QCoreApplication::translate("StatefulSetConfig", "Add match label", nullptr));
        field_spec_selector_matchLabelsEmpty->setText(QCoreApplication::translate("StatefulSetConfig", "Include empty collection", nullptr));
        field_spec_selector_matchExpressions->setTitle(QCoreApplication::translate("StatefulSetConfig", "Match expressions", nullptr));
        field_spec_selector_matchExpressionsAdd->setText(QCoreApplication::translate("StatefulSetConfig", "Add match expression", nullptr));
        field_spec_selector_matchExpressionsEmpty->setText(QCoreApplication::translate("StatefulSetConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section3Page), QCoreApplication::translate("StatefulSetConfig", "Selector", nullptr));
        BaddPod->setText(QCoreApplication::translate("StatefulSetConfig", "Add Pod", nullptr));
        (void)StatefulSetConfig;
    } // retranslateUi

};

namespace Ui {
    class StatefulSetConfig: public Ui_StatefulSetConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STATEFULSETCONFIG_H
