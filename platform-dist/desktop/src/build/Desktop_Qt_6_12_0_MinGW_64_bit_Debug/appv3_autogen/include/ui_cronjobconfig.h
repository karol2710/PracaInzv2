/********************************************************************************
** Form generated from reading UI file 'cronjobconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CRONJOBCONFIG_H
#define UI_CRONJOBCONFIG_H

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

class Ui_CronJobConfig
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
    QLabel *field_spec_scheduleLabel;
    QLineEdit *field_spec_schedule;
    QLabel *field_spec_timeZoneLabel;
    QLineEdit *field_spec_timeZone;
    QLabel *field_spec_concurrencyPolicyLabel;
    QComboBox *field_spec_concurrencyPolicy;
    QLabel *field_spec_startingDeadlineSecondsLabel;
    QLineEdit *field_spec_startingDeadlineSeconds;
    QLabel *field_spec_successfulJobsHistoryLimitLabel;
    QLineEdit *field_spec_successfulJobsHistoryLimit;
    QLabel *field_spec_failedJobsHistoryLimitLabel;
    QLineEdit *field_spec_failedJobsHistoryLimit;
    QSpacerItem *spacer1;
    QWidget *section2Page;
    QVBoxLayout *section2Layout;
    QScrollArea *section2Scroll;
    QWidget *section2Content;
    QGridLayout *section2ContentLayout;
    QGroupBox *field_spec_jobTemplate_metadata_labels;
    QVBoxLayout *field_spec_jobTemplate_metadata_labelsLayout;
    QPushButton *field_spec_jobTemplate_metadata_labelsAdd;
    QWidget *field_spec_jobTemplate_metadata_labelsRows;
    QVBoxLayout *field_spec_jobTemplate_metadata_labelsRowsLayout;
    QCheckBox *field_spec_jobTemplate_metadata_labelsEmpty;
    QGroupBox *field_spec_jobTemplate_metadata_annotations;
    QVBoxLayout *field_spec_jobTemplate_metadata_annotationsLayout;
    QPushButton *field_spec_jobTemplate_metadata_annotationsAdd;
    QWidget *field_spec_jobTemplate_metadata_annotationsRows;
    QVBoxLayout *field_spec_jobTemplate_metadata_annotationsRowsLayout;
    QCheckBox *field_spec_jobTemplate_metadata_annotationsEmpty;
    QGroupBox *field_spec_jobTemplate_metadata_ownerReferences;
    QVBoxLayout *field_spec_jobTemplate_metadata_ownerReferencesLayout;
    QPushButton *field_spec_jobTemplate_metadata_ownerReferencesAdd;
    QWidget *field_spec_jobTemplate_metadata_ownerReferencesRows;
    QVBoxLayout *field_spec_jobTemplate_metadata_ownerReferencesRowsLayout;
    QCheckBox *field_spec_jobTemplate_metadata_ownerReferencesEmpty;
    QLabel *field_spec_jobTemplate_spec_parallelismLabel;
    QLineEdit *field_spec_jobTemplate_spec_parallelism;
    QLabel *field_spec_jobTemplate_spec_completionsLabel;
    QLineEdit *field_spec_jobTemplate_spec_completions;
    QLabel *field_spec_jobTemplate_spec_backoffLimitLabel;
    QLineEdit *field_spec_jobTemplate_spec_backoffLimit;
    QLabel *field_spec_jobTemplate_spec_activeDeadlineSecondsLabel;
    QLineEdit *field_spec_jobTemplate_spec_activeDeadlineSeconds;
    QLabel *field_spec_jobTemplate_spec_ttlSecondsAfterFinishedLabel;
    QLineEdit *field_spec_jobTemplate_spec_ttlSecondsAfterFinished;
    QLabel *field_spec_jobTemplate_spec_completionModeLabel;
    QComboBox *field_spec_jobTemplate_spec_completionMode;
    QCheckBox *field_spec_jobTemplate_spec_manualSelector;
    QLabel *field_spec_jobTemplate_spec_backoffLimitPerIndexLabel;
    QLineEdit *field_spec_jobTemplate_spec_backoffLimitPerIndex;
    QLabel *field_spec_jobTemplate_spec_maxFailedIndexesLabel;
    QLineEdit *field_spec_jobTemplate_spec_maxFailedIndexes;
    QLabel *field_spec_jobTemplate_spec_podReplacementPolicyLabel;
    QComboBox *field_spec_jobTemplate_spec_podReplacementPolicy;
    QGroupBox *field_spec_jobTemplate_spec_podFailurePolicy_rules;
    QVBoxLayout *field_spec_jobTemplate_spec_podFailurePolicy_rulesLayout;
    QPushButton *field_spec_jobTemplate_spec_podFailurePolicy_rulesAdd;
    QWidget *field_spec_jobTemplate_spec_podFailurePolicy_rulesRows;
    QVBoxLayout *field_spec_jobTemplate_spec_podFailurePolicy_rulesRowsLayout;
    QCheckBox *field_spec_jobTemplate_spec_podFailurePolicy_rulesEmpty;
    QGroupBox *field_spec_jobTemplate_spec_successPolicy_rules;
    QVBoxLayout *field_spec_jobTemplate_spec_successPolicy_rulesLayout;
    QPushButton *field_spec_jobTemplate_spec_successPolicy_rulesAdd;
    QWidget *field_spec_jobTemplate_spec_successPolicy_rulesRows;
    QVBoxLayout *field_spec_jobTemplate_spec_successPolicy_rulesRowsLayout;
    QCheckBox *field_spec_jobTemplate_spec_successPolicy_rulesEmpty;
    QGroupBox *field_spec_jobTemplate_spec_selector_matchLabels;
    QVBoxLayout *field_spec_jobTemplate_spec_selector_matchLabelsLayout;
    QPushButton *field_spec_jobTemplate_spec_selector_matchLabelsAdd;
    QWidget *field_spec_jobTemplate_spec_selector_matchLabelsRows;
    QVBoxLayout *field_spec_jobTemplate_spec_selector_matchLabelsRowsLayout;
    QCheckBox *field_spec_jobTemplate_spec_selector_matchLabelsEmpty;
    QGroupBox *field_spec_jobTemplate_spec_selector_matchExpressions;
    QVBoxLayout *field_spec_jobTemplate_spec_selector_matchExpressionsLayout;
    QPushButton *field_spec_jobTemplate_spec_selector_matchExpressionsAdd;
    QWidget *field_spec_jobTemplate_spec_selector_matchExpressionsRows;
    QVBoxLayout *field_spec_jobTemplate_spec_selector_matchExpressionsRowsLayout;
    QCheckBox *field_spec_jobTemplate_spec_selector_matchExpressionsEmpty;
    QSpacerItem *spacer2;
    QPushButton *BaddPod;
    QWidget *podTemplatePanel;
    QVBoxLayout *podTemplateLayout;

    void setupUi(QWidget *CronJobConfig)
    {
        if (CronJobConfig->objectName().isEmpty())
            CronJobConfig->setObjectName("CronJobConfig");
        CronJobConfig->resize(540, 520);
        CronJobConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(CronJobConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(CronJobConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(CronJobConfig);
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
        field_spec_scheduleLabel = new QLabel(section1Content);
        field_spec_scheduleLabel->setObjectName("field_spec_scheduleLabel");
        field_spec_scheduleLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_scheduleLabel, 0, 0, 1, 1);

        field_spec_schedule = new QLineEdit(section1Content);
        field_spec_schedule->setObjectName("field_spec_schedule");

        section1ContentLayout->addWidget(field_spec_schedule, 0, 1, 1, 1);

        field_spec_timeZoneLabel = new QLabel(section1Content);
        field_spec_timeZoneLabel->setObjectName("field_spec_timeZoneLabel");
        field_spec_timeZoneLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_timeZoneLabel, 1, 0, 1, 1);

        field_spec_timeZone = new QLineEdit(section1Content);
        field_spec_timeZone->setObjectName("field_spec_timeZone");

        section1ContentLayout->addWidget(field_spec_timeZone, 1, 1, 1, 1);

        field_spec_concurrencyPolicyLabel = new QLabel(section1Content);
        field_spec_concurrencyPolicyLabel->setObjectName("field_spec_concurrencyPolicyLabel");
        field_spec_concurrencyPolicyLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_concurrencyPolicyLabel, 2, 0, 1, 1);

        field_spec_concurrencyPolicy = new QComboBox(section1Content);
        field_spec_concurrencyPolicy->addItem(QString());
        field_spec_concurrencyPolicy->addItem(QString());
        field_spec_concurrencyPolicy->addItem(QString());
        field_spec_concurrencyPolicy->addItem(QString());
        field_spec_concurrencyPolicy->setObjectName("field_spec_concurrencyPolicy");

        section1ContentLayout->addWidget(field_spec_concurrencyPolicy, 2, 1, 1, 1);

        field_spec_startingDeadlineSecondsLabel = new QLabel(section1Content);
        field_spec_startingDeadlineSecondsLabel->setObjectName("field_spec_startingDeadlineSecondsLabel");
        field_spec_startingDeadlineSecondsLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_startingDeadlineSecondsLabel, 3, 0, 1, 1);

        field_spec_startingDeadlineSeconds = new QLineEdit(section1Content);
        field_spec_startingDeadlineSeconds->setObjectName("field_spec_startingDeadlineSeconds");

        section1ContentLayout->addWidget(field_spec_startingDeadlineSeconds, 3, 1, 1, 1);

        field_spec_successfulJobsHistoryLimitLabel = new QLabel(section1Content);
        field_spec_successfulJobsHistoryLimitLabel->setObjectName("field_spec_successfulJobsHistoryLimitLabel");
        field_spec_successfulJobsHistoryLimitLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_successfulJobsHistoryLimitLabel, 4, 0, 1, 1);

        field_spec_successfulJobsHistoryLimit = new QLineEdit(section1Content);
        field_spec_successfulJobsHistoryLimit->setObjectName("field_spec_successfulJobsHistoryLimit");

        section1ContentLayout->addWidget(field_spec_successfulJobsHistoryLimit, 4, 1, 1, 1);

        field_spec_failedJobsHistoryLimitLabel = new QLabel(section1Content);
        field_spec_failedJobsHistoryLimitLabel->setObjectName("field_spec_failedJobsHistoryLimitLabel");
        field_spec_failedJobsHistoryLimitLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_failedJobsHistoryLimitLabel, 5, 0, 1, 1);

        field_spec_failedJobsHistoryLimit = new QLineEdit(section1Content);
        field_spec_failedJobsHistoryLimit->setObjectName("field_spec_failedJobsHistoryLimit");

        section1ContentLayout->addWidget(field_spec_failedJobsHistoryLimit, 5, 1, 1, 1);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 6, 0, 1, 2);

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
        field_spec_jobTemplate_metadata_labels = new QGroupBox(section2Content);
        field_spec_jobTemplate_metadata_labels->setObjectName("field_spec_jobTemplate_metadata_labels");
        field_spec_jobTemplate_metadata_labelsLayout = new QVBoxLayout(field_spec_jobTemplate_metadata_labels);
        field_spec_jobTemplate_metadata_labelsLayout->setObjectName("field_spec_jobTemplate_metadata_labelsLayout");
        field_spec_jobTemplate_metadata_labelsAdd = new QPushButton(field_spec_jobTemplate_metadata_labels);
        field_spec_jobTemplate_metadata_labelsAdd->setObjectName("field_spec_jobTemplate_metadata_labelsAdd");

        field_spec_jobTemplate_metadata_labelsLayout->addWidget(field_spec_jobTemplate_metadata_labelsAdd);

        field_spec_jobTemplate_metadata_labelsRows = new QWidget(field_spec_jobTemplate_metadata_labels);
        field_spec_jobTemplate_metadata_labelsRows->setObjectName("field_spec_jobTemplate_metadata_labelsRows");
        field_spec_jobTemplate_metadata_labelsRowsLayout = new QVBoxLayout(field_spec_jobTemplate_metadata_labelsRows);
        field_spec_jobTemplate_metadata_labelsRowsLayout->setObjectName("field_spec_jobTemplate_metadata_labelsRowsLayout");
        field_spec_jobTemplate_metadata_labelsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_jobTemplate_metadata_labelsLayout->addWidget(field_spec_jobTemplate_metadata_labelsRows);

        field_spec_jobTemplate_metadata_labelsEmpty = new QCheckBox(field_spec_jobTemplate_metadata_labels);
        field_spec_jobTemplate_metadata_labelsEmpty->setObjectName("field_spec_jobTemplate_metadata_labelsEmpty");

        field_spec_jobTemplate_metadata_labelsLayout->addWidget(field_spec_jobTemplate_metadata_labelsEmpty);


        section2ContentLayout->addWidget(field_spec_jobTemplate_metadata_labels, 0, 0, 1, 2);

        field_spec_jobTemplate_metadata_annotations = new QGroupBox(section2Content);
        field_spec_jobTemplate_metadata_annotations->setObjectName("field_spec_jobTemplate_metadata_annotations");
        field_spec_jobTemplate_metadata_annotationsLayout = new QVBoxLayout(field_spec_jobTemplate_metadata_annotations);
        field_spec_jobTemplate_metadata_annotationsLayout->setObjectName("field_spec_jobTemplate_metadata_annotationsLayout");
        field_spec_jobTemplate_metadata_annotationsAdd = new QPushButton(field_spec_jobTemplate_metadata_annotations);
        field_spec_jobTemplate_metadata_annotationsAdd->setObjectName("field_spec_jobTemplate_metadata_annotationsAdd");

        field_spec_jobTemplate_metadata_annotationsLayout->addWidget(field_spec_jobTemplate_metadata_annotationsAdd);

        field_spec_jobTemplate_metadata_annotationsRows = new QWidget(field_spec_jobTemplate_metadata_annotations);
        field_spec_jobTemplate_metadata_annotationsRows->setObjectName("field_spec_jobTemplate_metadata_annotationsRows");
        field_spec_jobTemplate_metadata_annotationsRowsLayout = new QVBoxLayout(field_spec_jobTemplate_metadata_annotationsRows);
        field_spec_jobTemplate_metadata_annotationsRowsLayout->setObjectName("field_spec_jobTemplate_metadata_annotationsRowsLayout");
        field_spec_jobTemplate_metadata_annotationsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_jobTemplate_metadata_annotationsLayout->addWidget(field_spec_jobTemplate_metadata_annotationsRows);

        field_spec_jobTemplate_metadata_annotationsEmpty = new QCheckBox(field_spec_jobTemplate_metadata_annotations);
        field_spec_jobTemplate_metadata_annotationsEmpty->setObjectName("field_spec_jobTemplate_metadata_annotationsEmpty");

        field_spec_jobTemplate_metadata_annotationsLayout->addWidget(field_spec_jobTemplate_metadata_annotationsEmpty);


        section2ContentLayout->addWidget(field_spec_jobTemplate_metadata_annotations, 1, 0, 1, 2);

        field_spec_jobTemplate_metadata_ownerReferences = new QGroupBox(section2Content);
        field_spec_jobTemplate_metadata_ownerReferences->setObjectName("field_spec_jobTemplate_metadata_ownerReferences");
        field_spec_jobTemplate_metadata_ownerReferencesLayout = new QVBoxLayout(field_spec_jobTemplate_metadata_ownerReferences);
        field_spec_jobTemplate_metadata_ownerReferencesLayout->setObjectName("field_spec_jobTemplate_metadata_ownerReferencesLayout");
        field_spec_jobTemplate_metadata_ownerReferencesAdd = new QPushButton(field_spec_jobTemplate_metadata_ownerReferences);
        field_spec_jobTemplate_metadata_ownerReferencesAdd->setObjectName("field_spec_jobTemplate_metadata_ownerReferencesAdd");

        field_spec_jobTemplate_metadata_ownerReferencesLayout->addWidget(field_spec_jobTemplate_metadata_ownerReferencesAdd);

        field_spec_jobTemplate_metadata_ownerReferencesRows = new QWidget(field_spec_jobTemplate_metadata_ownerReferences);
        field_spec_jobTemplate_metadata_ownerReferencesRows->setObjectName("field_spec_jobTemplate_metadata_ownerReferencesRows");
        field_spec_jobTemplate_metadata_ownerReferencesRowsLayout = new QVBoxLayout(field_spec_jobTemplate_metadata_ownerReferencesRows);
        field_spec_jobTemplate_metadata_ownerReferencesRowsLayout->setObjectName("field_spec_jobTemplate_metadata_ownerReferencesRowsLayout");
        field_spec_jobTemplate_metadata_ownerReferencesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_jobTemplate_metadata_ownerReferencesLayout->addWidget(field_spec_jobTemplate_metadata_ownerReferencesRows);

        field_spec_jobTemplate_metadata_ownerReferencesEmpty = new QCheckBox(field_spec_jobTemplate_metadata_ownerReferences);
        field_spec_jobTemplate_metadata_ownerReferencesEmpty->setObjectName("field_spec_jobTemplate_metadata_ownerReferencesEmpty");

        field_spec_jobTemplate_metadata_ownerReferencesLayout->addWidget(field_spec_jobTemplate_metadata_ownerReferencesEmpty);


        section2ContentLayout->addWidget(field_spec_jobTemplate_metadata_ownerReferences, 2, 0, 1, 2);

        field_spec_jobTemplate_spec_parallelismLabel = new QLabel(section2Content);
        field_spec_jobTemplate_spec_parallelismLabel->setObjectName("field_spec_jobTemplate_spec_parallelismLabel");
        field_spec_jobTemplate_spec_parallelismLabel->setWordWrap(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_parallelismLabel, 3, 0, 1, 1);

        field_spec_jobTemplate_spec_parallelism = new QLineEdit(section2Content);
        field_spec_jobTemplate_spec_parallelism->setObjectName("field_spec_jobTemplate_spec_parallelism");

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_parallelism, 3, 1, 1, 1);

        field_spec_jobTemplate_spec_completionsLabel = new QLabel(section2Content);
        field_spec_jobTemplate_spec_completionsLabel->setObjectName("field_spec_jobTemplate_spec_completionsLabel");
        field_spec_jobTemplate_spec_completionsLabel->setWordWrap(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_completionsLabel, 4, 0, 1, 1);

        field_spec_jobTemplate_spec_completions = new QLineEdit(section2Content);
        field_spec_jobTemplate_spec_completions->setObjectName("field_spec_jobTemplate_spec_completions");

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_completions, 4, 1, 1, 1);

        field_spec_jobTemplate_spec_backoffLimitLabel = new QLabel(section2Content);
        field_spec_jobTemplate_spec_backoffLimitLabel->setObjectName("field_spec_jobTemplate_spec_backoffLimitLabel");
        field_spec_jobTemplate_spec_backoffLimitLabel->setWordWrap(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_backoffLimitLabel, 5, 0, 1, 1);

        field_spec_jobTemplate_spec_backoffLimit = new QLineEdit(section2Content);
        field_spec_jobTemplate_spec_backoffLimit->setObjectName("field_spec_jobTemplate_spec_backoffLimit");

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_backoffLimit, 5, 1, 1, 1);

        field_spec_jobTemplate_spec_activeDeadlineSecondsLabel = new QLabel(section2Content);
        field_spec_jobTemplate_spec_activeDeadlineSecondsLabel->setObjectName("field_spec_jobTemplate_spec_activeDeadlineSecondsLabel");
        field_spec_jobTemplate_spec_activeDeadlineSecondsLabel->setWordWrap(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_activeDeadlineSecondsLabel, 6, 0, 1, 1);

        field_spec_jobTemplate_spec_activeDeadlineSeconds = new QLineEdit(section2Content);
        field_spec_jobTemplate_spec_activeDeadlineSeconds->setObjectName("field_spec_jobTemplate_spec_activeDeadlineSeconds");

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_activeDeadlineSeconds, 6, 1, 1, 1);

        field_spec_jobTemplate_spec_ttlSecondsAfterFinishedLabel = new QLabel(section2Content);
        field_spec_jobTemplate_spec_ttlSecondsAfterFinishedLabel->setObjectName("field_spec_jobTemplate_spec_ttlSecondsAfterFinishedLabel");
        field_spec_jobTemplate_spec_ttlSecondsAfterFinishedLabel->setWordWrap(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_ttlSecondsAfterFinishedLabel, 7, 0, 1, 1);

        field_spec_jobTemplate_spec_ttlSecondsAfterFinished = new QLineEdit(section2Content);
        field_spec_jobTemplate_spec_ttlSecondsAfterFinished->setObjectName("field_spec_jobTemplate_spec_ttlSecondsAfterFinished");

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_ttlSecondsAfterFinished, 7, 1, 1, 1);

        field_spec_jobTemplate_spec_completionModeLabel = new QLabel(section2Content);
        field_spec_jobTemplate_spec_completionModeLabel->setObjectName("field_spec_jobTemplate_spec_completionModeLabel");
        field_spec_jobTemplate_spec_completionModeLabel->setWordWrap(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_completionModeLabel, 8, 0, 1, 1);

        field_spec_jobTemplate_spec_completionMode = new QComboBox(section2Content);
        field_spec_jobTemplate_spec_completionMode->addItem(QString());
        field_spec_jobTemplate_spec_completionMode->addItem(QString());
        field_spec_jobTemplate_spec_completionMode->addItem(QString());
        field_spec_jobTemplate_spec_completionMode->setObjectName("field_spec_jobTemplate_spec_completionMode");

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_completionMode, 8, 1, 1, 1);

        field_spec_jobTemplate_spec_manualSelector = new QCheckBox(section2Content);
        field_spec_jobTemplate_spec_manualSelector->setObjectName("field_spec_jobTemplate_spec_manualSelector");
        field_spec_jobTemplate_spec_manualSelector->setTristate(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_manualSelector, 9, 0, 1, 2);

        field_spec_jobTemplate_spec_backoffLimitPerIndexLabel = new QLabel(section2Content);
        field_spec_jobTemplate_spec_backoffLimitPerIndexLabel->setObjectName("field_spec_jobTemplate_spec_backoffLimitPerIndexLabel");
        field_spec_jobTemplate_spec_backoffLimitPerIndexLabel->setWordWrap(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_backoffLimitPerIndexLabel, 10, 0, 1, 1);

        field_spec_jobTemplate_spec_backoffLimitPerIndex = new QLineEdit(section2Content);
        field_spec_jobTemplate_spec_backoffLimitPerIndex->setObjectName("field_spec_jobTemplate_spec_backoffLimitPerIndex");

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_backoffLimitPerIndex, 10, 1, 1, 1);

        field_spec_jobTemplate_spec_maxFailedIndexesLabel = new QLabel(section2Content);
        field_spec_jobTemplate_spec_maxFailedIndexesLabel->setObjectName("field_spec_jobTemplate_spec_maxFailedIndexesLabel");
        field_spec_jobTemplate_spec_maxFailedIndexesLabel->setWordWrap(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_maxFailedIndexesLabel, 11, 0, 1, 1);

        field_spec_jobTemplate_spec_maxFailedIndexes = new QLineEdit(section2Content);
        field_spec_jobTemplate_spec_maxFailedIndexes->setObjectName("field_spec_jobTemplate_spec_maxFailedIndexes");

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_maxFailedIndexes, 11, 1, 1, 1);

        field_spec_jobTemplate_spec_podReplacementPolicyLabel = new QLabel(section2Content);
        field_spec_jobTemplate_spec_podReplacementPolicyLabel->setObjectName("field_spec_jobTemplate_spec_podReplacementPolicyLabel");
        field_spec_jobTemplate_spec_podReplacementPolicyLabel->setWordWrap(true);

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_podReplacementPolicyLabel, 12, 0, 1, 1);

        field_spec_jobTemplate_spec_podReplacementPolicy = new QComboBox(section2Content);
        field_spec_jobTemplate_spec_podReplacementPolicy->addItem(QString());
        field_spec_jobTemplate_spec_podReplacementPolicy->addItem(QString());
        field_spec_jobTemplate_spec_podReplacementPolicy->addItem(QString());
        field_spec_jobTemplate_spec_podReplacementPolicy->setObjectName("field_spec_jobTemplate_spec_podReplacementPolicy");

        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_podReplacementPolicy, 12, 1, 1, 1);

        field_spec_jobTemplate_spec_podFailurePolicy_rules = new QGroupBox(section2Content);
        field_spec_jobTemplate_spec_podFailurePolicy_rules->setObjectName("field_spec_jobTemplate_spec_podFailurePolicy_rules");
        field_spec_jobTemplate_spec_podFailurePolicy_rulesLayout = new QVBoxLayout(field_spec_jobTemplate_spec_podFailurePolicy_rules);
        field_spec_jobTemplate_spec_podFailurePolicy_rulesLayout->setObjectName("field_spec_jobTemplate_spec_podFailurePolicy_rulesLayout");
        field_spec_jobTemplate_spec_podFailurePolicy_rulesAdd = new QPushButton(field_spec_jobTemplate_spec_podFailurePolicy_rules);
        field_spec_jobTemplate_spec_podFailurePolicy_rulesAdd->setObjectName("field_spec_jobTemplate_spec_podFailurePolicy_rulesAdd");

        field_spec_jobTemplate_spec_podFailurePolicy_rulesLayout->addWidget(field_spec_jobTemplate_spec_podFailurePolicy_rulesAdd);

        field_spec_jobTemplate_spec_podFailurePolicy_rulesRows = new QWidget(field_spec_jobTemplate_spec_podFailurePolicy_rules);
        field_spec_jobTemplate_spec_podFailurePolicy_rulesRows->setObjectName("field_spec_jobTemplate_spec_podFailurePolicy_rulesRows");
        field_spec_jobTemplate_spec_podFailurePolicy_rulesRowsLayout = new QVBoxLayout(field_spec_jobTemplate_spec_podFailurePolicy_rulesRows);
        field_spec_jobTemplate_spec_podFailurePolicy_rulesRowsLayout->setObjectName("field_spec_jobTemplate_spec_podFailurePolicy_rulesRowsLayout");
        field_spec_jobTemplate_spec_podFailurePolicy_rulesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_jobTemplate_spec_podFailurePolicy_rulesLayout->addWidget(field_spec_jobTemplate_spec_podFailurePolicy_rulesRows);

        field_spec_jobTemplate_spec_podFailurePolicy_rulesEmpty = new QCheckBox(field_spec_jobTemplate_spec_podFailurePolicy_rules);
        field_spec_jobTemplate_spec_podFailurePolicy_rulesEmpty->setObjectName("field_spec_jobTemplate_spec_podFailurePolicy_rulesEmpty");

        field_spec_jobTemplate_spec_podFailurePolicy_rulesLayout->addWidget(field_spec_jobTemplate_spec_podFailurePolicy_rulesEmpty);


        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_podFailurePolicy_rules, 13, 0, 1, 2);

        field_spec_jobTemplate_spec_successPolicy_rules = new QGroupBox(section2Content);
        field_spec_jobTemplate_spec_successPolicy_rules->setObjectName("field_spec_jobTemplate_spec_successPolicy_rules");
        field_spec_jobTemplate_spec_successPolicy_rulesLayout = new QVBoxLayout(field_spec_jobTemplate_spec_successPolicy_rules);
        field_spec_jobTemplate_spec_successPolicy_rulesLayout->setObjectName("field_spec_jobTemplate_spec_successPolicy_rulesLayout");
        field_spec_jobTemplate_spec_successPolicy_rulesAdd = new QPushButton(field_spec_jobTemplate_spec_successPolicy_rules);
        field_spec_jobTemplate_spec_successPolicy_rulesAdd->setObjectName("field_spec_jobTemplate_spec_successPolicy_rulesAdd");

        field_spec_jobTemplate_spec_successPolicy_rulesLayout->addWidget(field_spec_jobTemplate_spec_successPolicy_rulesAdd);

        field_spec_jobTemplate_spec_successPolicy_rulesRows = new QWidget(field_spec_jobTemplate_spec_successPolicy_rules);
        field_spec_jobTemplate_spec_successPolicy_rulesRows->setObjectName("field_spec_jobTemplate_spec_successPolicy_rulesRows");
        field_spec_jobTemplate_spec_successPolicy_rulesRowsLayout = new QVBoxLayout(field_spec_jobTemplate_spec_successPolicy_rulesRows);
        field_spec_jobTemplate_spec_successPolicy_rulesRowsLayout->setObjectName("field_spec_jobTemplate_spec_successPolicy_rulesRowsLayout");
        field_spec_jobTemplate_spec_successPolicy_rulesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_jobTemplate_spec_successPolicy_rulesLayout->addWidget(field_spec_jobTemplate_spec_successPolicy_rulesRows);

        field_spec_jobTemplate_spec_successPolicy_rulesEmpty = new QCheckBox(field_spec_jobTemplate_spec_successPolicy_rules);
        field_spec_jobTemplate_spec_successPolicy_rulesEmpty->setObjectName("field_spec_jobTemplate_spec_successPolicy_rulesEmpty");

        field_spec_jobTemplate_spec_successPolicy_rulesLayout->addWidget(field_spec_jobTemplate_spec_successPolicy_rulesEmpty);


        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_successPolicy_rules, 14, 0, 1, 2);

        field_spec_jobTemplate_spec_selector_matchLabels = new QGroupBox(section2Content);
        field_spec_jobTemplate_spec_selector_matchLabels->setObjectName("field_spec_jobTemplate_spec_selector_matchLabels");
        field_spec_jobTemplate_spec_selector_matchLabelsLayout = new QVBoxLayout(field_spec_jobTemplate_spec_selector_matchLabels);
        field_spec_jobTemplate_spec_selector_matchLabelsLayout->setObjectName("field_spec_jobTemplate_spec_selector_matchLabelsLayout");
        field_spec_jobTemplate_spec_selector_matchLabelsAdd = new QPushButton(field_spec_jobTemplate_spec_selector_matchLabels);
        field_spec_jobTemplate_spec_selector_matchLabelsAdd->setObjectName("field_spec_jobTemplate_spec_selector_matchLabelsAdd");

        field_spec_jobTemplate_spec_selector_matchLabelsLayout->addWidget(field_spec_jobTemplate_spec_selector_matchLabelsAdd);

        field_spec_jobTemplate_spec_selector_matchLabelsRows = new QWidget(field_spec_jobTemplate_spec_selector_matchLabels);
        field_spec_jobTemplate_spec_selector_matchLabelsRows->setObjectName("field_spec_jobTemplate_spec_selector_matchLabelsRows");
        field_spec_jobTemplate_spec_selector_matchLabelsRowsLayout = new QVBoxLayout(field_spec_jobTemplate_spec_selector_matchLabelsRows);
        field_spec_jobTemplate_spec_selector_matchLabelsRowsLayout->setObjectName("field_spec_jobTemplate_spec_selector_matchLabelsRowsLayout");
        field_spec_jobTemplate_spec_selector_matchLabelsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_jobTemplate_spec_selector_matchLabelsLayout->addWidget(field_spec_jobTemplate_spec_selector_matchLabelsRows);

        field_spec_jobTemplate_spec_selector_matchLabelsEmpty = new QCheckBox(field_spec_jobTemplate_spec_selector_matchLabels);
        field_spec_jobTemplate_spec_selector_matchLabelsEmpty->setObjectName("field_spec_jobTemplate_spec_selector_matchLabelsEmpty");

        field_spec_jobTemplate_spec_selector_matchLabelsLayout->addWidget(field_spec_jobTemplate_spec_selector_matchLabelsEmpty);


        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_selector_matchLabels, 15, 0, 1, 2);

        field_spec_jobTemplate_spec_selector_matchExpressions = new QGroupBox(section2Content);
        field_spec_jobTemplate_spec_selector_matchExpressions->setObjectName("field_spec_jobTemplate_spec_selector_matchExpressions");
        field_spec_jobTemplate_spec_selector_matchExpressionsLayout = new QVBoxLayout(field_spec_jobTemplate_spec_selector_matchExpressions);
        field_spec_jobTemplate_spec_selector_matchExpressionsLayout->setObjectName("field_spec_jobTemplate_spec_selector_matchExpressionsLayout");
        field_spec_jobTemplate_spec_selector_matchExpressionsAdd = new QPushButton(field_spec_jobTemplate_spec_selector_matchExpressions);
        field_spec_jobTemplate_spec_selector_matchExpressionsAdd->setObjectName("field_spec_jobTemplate_spec_selector_matchExpressionsAdd");

        field_spec_jobTemplate_spec_selector_matchExpressionsLayout->addWidget(field_spec_jobTemplate_spec_selector_matchExpressionsAdd);

        field_spec_jobTemplate_spec_selector_matchExpressionsRows = new QWidget(field_spec_jobTemplate_spec_selector_matchExpressions);
        field_spec_jobTemplate_spec_selector_matchExpressionsRows->setObjectName("field_spec_jobTemplate_spec_selector_matchExpressionsRows");
        field_spec_jobTemplate_spec_selector_matchExpressionsRowsLayout = new QVBoxLayout(field_spec_jobTemplate_spec_selector_matchExpressionsRows);
        field_spec_jobTemplate_spec_selector_matchExpressionsRowsLayout->setObjectName("field_spec_jobTemplate_spec_selector_matchExpressionsRowsLayout");
        field_spec_jobTemplate_spec_selector_matchExpressionsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_jobTemplate_spec_selector_matchExpressionsLayout->addWidget(field_spec_jobTemplate_spec_selector_matchExpressionsRows);

        field_spec_jobTemplate_spec_selector_matchExpressionsEmpty = new QCheckBox(field_spec_jobTemplate_spec_selector_matchExpressions);
        field_spec_jobTemplate_spec_selector_matchExpressionsEmpty->setObjectName("field_spec_jobTemplate_spec_selector_matchExpressionsEmpty");

        field_spec_jobTemplate_spec_selector_matchExpressionsLayout->addWidget(field_spec_jobTemplate_spec_selector_matchExpressionsEmpty);


        section2ContentLayout->addWidget(field_spec_jobTemplate_spec_selector_matchExpressions, 16, 0, 1, 2);

        spacer2 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section2ContentLayout->addItem(spacer2, 17, 0, 1, 2);

        section2Scroll->setWidget(section2Content);

        section2Layout->addWidget(section2Scroll);

        toolBox->addItem(section2Page, QString::fromUtf8("Job template"));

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


        retranslateUi(CronJobConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(CronJobConfig);
    } // setupUi

    void retranslateUi(QWidget *CronJobConfig)
    {
        hideResource->setText(QCoreApplication::translate("CronJobConfig", "CronJob", nullptr));
        nameLabel->setText(QCoreApplication::translate("CronJobConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("CronJobConfig", "Namespace:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("CronJobConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("CronJobConfig", "batch/v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("CronJobConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("CronJobConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("CronJobConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("CronJobConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("CronJobConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("CronJobConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("CronJobConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("CronJobConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("CronJobConfig", "Metadata", nullptr));
        field_spec_scheduleLabel->setText(QCoreApplication::translate("CronJobConfig", "Schedule (cron)", nullptr));
        field_spec_schedule->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "*/5 * * * *", nullptr));
        field_spec_timeZoneLabel->setText(QCoreApplication::translate("CronJobConfig", "Time zone", nullptr));
        field_spec_timeZone->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "Europe/Warsaw", nullptr));
        field_spec_concurrencyPolicyLabel->setText(QCoreApplication::translate("CronJobConfig", "Concurrency policy", nullptr));
        field_spec_concurrencyPolicy->setItemText(0, QCoreApplication::translate("CronJobConfig", "(unset)", nullptr));
        field_spec_concurrencyPolicy->setItemText(1, QCoreApplication::translate("CronJobConfig", "Allow", nullptr));
        field_spec_concurrencyPolicy->setItemText(2, QCoreApplication::translate("CronJobConfig", "Forbid", nullptr));
        field_spec_concurrencyPolicy->setItemText(3, QCoreApplication::translate("CronJobConfig", "Replace", nullptr));

        field_spec_startingDeadlineSecondsLabel->setText(QCoreApplication::translate("CronJobConfig", "Starting deadline (s)", nullptr));
        field_spec_startingDeadlineSeconds->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "60", nullptr));
        field_spec_successfulJobsHistoryLimitLabel->setText(QCoreApplication::translate("CronJobConfig", "Successful jobs history", nullptr));
        field_spec_successfulJobsHistoryLimit->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "3", nullptr));
        field_spec_failedJobsHistoryLimitLabel->setText(QCoreApplication::translate("CronJobConfig", "Failed jobs history", nullptr));
        field_spec_failedJobsHistoryLimit->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "1", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("CronJobConfig", "Spec", nullptr));
        field_spec_jobTemplate_metadata_labels->setTitle(QCoreApplication::translate("CronJobConfig", "Job template labels", nullptr));
        field_spec_jobTemplate_metadata_labelsAdd->setText(QCoreApplication::translate("CronJobConfig", "Add Job template labels", nullptr));
        field_spec_jobTemplate_metadata_labelsEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        field_spec_jobTemplate_metadata_annotations->setTitle(QCoreApplication::translate("CronJobConfig", "Job template annotations", nullptr));
        field_spec_jobTemplate_metadata_annotationsAdd->setText(QCoreApplication::translate("CronJobConfig", "Add Job template annotations", nullptr));
        field_spec_jobTemplate_metadata_annotationsEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        field_spec_jobTemplate_metadata_ownerReferences->setTitle(QCoreApplication::translate("CronJobConfig", "Job template owner reference", nullptr));
        field_spec_jobTemplate_metadata_ownerReferencesAdd->setText(QCoreApplication::translate("CronJobConfig", "Add Job template owner reference", nullptr));
        field_spec_jobTemplate_metadata_ownerReferencesEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        field_spec_jobTemplate_spec_parallelismLabel->setText(QCoreApplication::translate("CronJobConfig", "Parallelism", nullptr));
        field_spec_jobTemplate_spec_parallelism->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "1", nullptr));
        field_spec_jobTemplate_spec_completionsLabel->setText(QCoreApplication::translate("CronJobConfig", "Completions", nullptr));
        field_spec_jobTemplate_spec_completions->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "1", nullptr));
        field_spec_jobTemplate_spec_backoffLimitLabel->setText(QCoreApplication::translate("CronJobConfig", "Backoff limit", nullptr));
        field_spec_jobTemplate_spec_backoffLimit->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "3", nullptr));
        field_spec_jobTemplate_spec_activeDeadlineSecondsLabel->setText(QCoreApplication::translate("CronJobConfig", "Active deadline (s)", nullptr));
        field_spec_jobTemplate_spec_activeDeadlineSeconds->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "600", nullptr));
        field_spec_jobTemplate_spec_ttlSecondsAfterFinishedLabel->setText(QCoreApplication::translate("CronJobConfig", "TTL after finished (s)", nullptr));
        field_spec_jobTemplate_spec_ttlSecondsAfterFinished->setPlaceholderText(QCoreApplication::translate("CronJobConfig", "300", nullptr));
        field_spec_jobTemplate_spec_completionModeLabel->setText(QCoreApplication::translate("CronJobConfig", "Completion mode", nullptr));
        field_spec_jobTemplate_spec_completionMode->setItemText(0, QCoreApplication::translate("CronJobConfig", "(unset)", nullptr));
        field_spec_jobTemplate_spec_completionMode->setItemText(1, QCoreApplication::translate("CronJobConfig", "NonIndexed", nullptr));
        field_spec_jobTemplate_spec_completionMode->setItemText(2, QCoreApplication::translate("CronJobConfig", "Indexed", nullptr));

        field_spec_jobTemplate_spec_manualSelector->setText(QCoreApplication::translate("CronJobConfig", "Manual selector", nullptr));
        field_spec_jobTemplate_spec_backoffLimitPerIndexLabel->setText(QCoreApplication::translate("CronJobConfig", "Backoff limit per index", nullptr));
        field_spec_jobTemplate_spec_maxFailedIndexesLabel->setText(QCoreApplication::translate("CronJobConfig", "Maximum failed indexes", nullptr));
        field_spec_jobTemplate_spec_podReplacementPolicyLabel->setText(QCoreApplication::translate("CronJobConfig", "Pod replacement policy", nullptr));
        field_spec_jobTemplate_spec_podReplacementPolicy->setItemText(0, QCoreApplication::translate("CronJobConfig", "(unset)", nullptr));
        field_spec_jobTemplate_spec_podReplacementPolicy->setItemText(1, QCoreApplication::translate("CronJobConfig", "TerminatingOrFailed", nullptr));
        field_spec_jobTemplate_spec_podReplacementPolicy->setItemText(2, QCoreApplication::translate("CronJobConfig", "Failed", nullptr));

        field_spec_jobTemplate_spec_podFailurePolicy_rules->setTitle(QCoreApplication::translate("CronJobConfig", "Pod failure policy / rules", nullptr));
        field_spec_jobTemplate_spec_podFailurePolicy_rulesAdd->setText(QCoreApplication::translate("CronJobConfig", "Add rules", nullptr));
        field_spec_jobTemplate_spec_podFailurePolicy_rulesEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        field_spec_jobTemplate_spec_successPolicy_rules->setTitle(QCoreApplication::translate("CronJobConfig", "Success policy / rules", nullptr));
        field_spec_jobTemplate_spec_successPolicy_rulesAdd->setText(QCoreApplication::translate("CronJobConfig", "Add rules", nullptr));
        field_spec_jobTemplate_spec_successPolicy_rulesEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        field_spec_jobTemplate_spec_selector_matchLabels->setTitle(QCoreApplication::translate("CronJobConfig", "Match labels", nullptr));
        field_spec_jobTemplate_spec_selector_matchLabelsAdd->setText(QCoreApplication::translate("CronJobConfig", "Add match label", nullptr));
        field_spec_jobTemplate_spec_selector_matchLabelsEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        field_spec_jobTemplate_spec_selector_matchExpressions->setTitle(QCoreApplication::translate("CronJobConfig", "Match expressions", nullptr));
        field_spec_jobTemplate_spec_selector_matchExpressionsAdd->setText(QCoreApplication::translate("CronJobConfig", "Add match expression", nullptr));
        field_spec_jobTemplate_spec_selector_matchExpressionsEmpty->setText(QCoreApplication::translate("CronJobConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("CronJobConfig", "Job template", nullptr));
        BaddPod->setText(QCoreApplication::translate("CronJobConfig", "Add Pod", nullptr));
        (void)CronJobConfig;
    } // retranslateUi

};

namespace Ui {
    class CronJobConfig: public Ui_CronJobConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CRONJOBCONFIG_H
