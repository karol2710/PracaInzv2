/********************************************************************************
** Form generated from reading UI file 'jobconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_JOBCONFIG_H
#define UI_JOBCONFIG_H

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

class Ui_JobConfig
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
    QLabel *field_spec_parallelismLabel;
    QLineEdit *field_spec_parallelism;
    QLabel *field_spec_completionsLabel;
    QLineEdit *field_spec_completions;
    QLabel *field_spec_backoffLimitLabel;
    QLineEdit *field_spec_backoffLimit;
    QLabel *field_spec_activeDeadlineSecondsLabel;
    QLineEdit *field_spec_activeDeadlineSeconds;
    QLabel *field_spec_ttlSecondsAfterFinishedLabel;
    QLineEdit *field_spec_ttlSecondsAfterFinished;
    QLabel *field_spec_completionModeLabel;
    QComboBox *field_spec_completionMode;
    QCheckBox *field_spec_manualSelector;
    QLabel *field_spec_backoffLimitPerIndexLabel;
    QLineEdit *field_spec_backoffLimitPerIndex;
    QLabel *field_spec_maxFailedIndexesLabel;
    QLineEdit *field_spec_maxFailedIndexes;
    QLabel *field_spec_podReplacementPolicyLabel;
    QComboBox *field_spec_podReplacementPolicy;
    QGroupBox *field_spec_podFailurePolicy_rules;
    QVBoxLayout *field_spec_podFailurePolicy_rulesLayout;
    QPushButton *field_spec_podFailurePolicy_rulesAdd;
    QWidget *field_spec_podFailurePolicy_rulesRows;
    QVBoxLayout *field_spec_podFailurePolicy_rulesRowsLayout;
    QCheckBox *field_spec_podFailurePolicy_rulesEmpty;
    QGroupBox *field_spec_successPolicy_rules;
    QVBoxLayout *field_spec_successPolicy_rulesLayout;
    QPushButton *field_spec_successPolicy_rulesAdd;
    QWidget *field_spec_successPolicy_rulesRows;
    QVBoxLayout *field_spec_successPolicy_rulesRowsLayout;
    QCheckBox *field_spec_successPolicy_rulesEmpty;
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
    QPushButton *BaddPod;
    QWidget *podTemplatePanel;
    QVBoxLayout *podTemplateLayout;

    void setupUi(QWidget *JobConfig)
    {
        if (JobConfig->objectName().isEmpty())
            JobConfig->setObjectName("JobConfig");
        JobConfig->resize(540, 520);
        JobConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(JobConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(JobConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(JobConfig);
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
        field_spec_parallelismLabel = new QLabel(section1Content);
        field_spec_parallelismLabel->setObjectName("field_spec_parallelismLabel");
        field_spec_parallelismLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_parallelismLabel, 0, 0, 1, 1);

        field_spec_parallelism = new QLineEdit(section1Content);
        field_spec_parallelism->setObjectName("field_spec_parallelism");

        section1ContentLayout->addWidget(field_spec_parallelism, 0, 1, 1, 1);

        field_spec_completionsLabel = new QLabel(section1Content);
        field_spec_completionsLabel->setObjectName("field_spec_completionsLabel");
        field_spec_completionsLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_completionsLabel, 1, 0, 1, 1);

        field_spec_completions = new QLineEdit(section1Content);
        field_spec_completions->setObjectName("field_spec_completions");

        section1ContentLayout->addWidget(field_spec_completions, 1, 1, 1, 1);

        field_spec_backoffLimitLabel = new QLabel(section1Content);
        field_spec_backoffLimitLabel->setObjectName("field_spec_backoffLimitLabel");
        field_spec_backoffLimitLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_backoffLimitLabel, 2, 0, 1, 1);

        field_spec_backoffLimit = new QLineEdit(section1Content);
        field_spec_backoffLimit->setObjectName("field_spec_backoffLimit");

        section1ContentLayout->addWidget(field_spec_backoffLimit, 2, 1, 1, 1);

        field_spec_activeDeadlineSecondsLabel = new QLabel(section1Content);
        field_spec_activeDeadlineSecondsLabel->setObjectName("field_spec_activeDeadlineSecondsLabel");
        field_spec_activeDeadlineSecondsLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_activeDeadlineSecondsLabel, 3, 0, 1, 1);

        field_spec_activeDeadlineSeconds = new QLineEdit(section1Content);
        field_spec_activeDeadlineSeconds->setObjectName("field_spec_activeDeadlineSeconds");

        section1ContentLayout->addWidget(field_spec_activeDeadlineSeconds, 3, 1, 1, 1);

        field_spec_ttlSecondsAfterFinishedLabel = new QLabel(section1Content);
        field_spec_ttlSecondsAfterFinishedLabel->setObjectName("field_spec_ttlSecondsAfterFinishedLabel");
        field_spec_ttlSecondsAfterFinishedLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_ttlSecondsAfterFinishedLabel, 4, 0, 1, 1);

        field_spec_ttlSecondsAfterFinished = new QLineEdit(section1Content);
        field_spec_ttlSecondsAfterFinished->setObjectName("field_spec_ttlSecondsAfterFinished");

        section1ContentLayout->addWidget(field_spec_ttlSecondsAfterFinished, 4, 1, 1, 1);

        field_spec_completionModeLabel = new QLabel(section1Content);
        field_spec_completionModeLabel->setObjectName("field_spec_completionModeLabel");
        field_spec_completionModeLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_completionModeLabel, 5, 0, 1, 1);

        field_spec_completionMode = new QComboBox(section1Content);
        field_spec_completionMode->addItem(QString());
        field_spec_completionMode->addItem(QString());
        field_spec_completionMode->addItem(QString());
        field_spec_completionMode->setObjectName("field_spec_completionMode");

        section1ContentLayout->addWidget(field_spec_completionMode, 5, 1, 1, 1);

        field_spec_manualSelector = new QCheckBox(section1Content);
        field_spec_manualSelector->setObjectName("field_spec_manualSelector");
        field_spec_manualSelector->setTristate(true);

        section1ContentLayout->addWidget(field_spec_manualSelector, 6, 0, 1, 2);

        field_spec_backoffLimitPerIndexLabel = new QLabel(section1Content);
        field_spec_backoffLimitPerIndexLabel->setObjectName("field_spec_backoffLimitPerIndexLabel");
        field_spec_backoffLimitPerIndexLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_backoffLimitPerIndexLabel, 7, 0, 1, 1);

        field_spec_backoffLimitPerIndex = new QLineEdit(section1Content);
        field_spec_backoffLimitPerIndex->setObjectName("field_spec_backoffLimitPerIndex");

        section1ContentLayout->addWidget(field_spec_backoffLimitPerIndex, 7, 1, 1, 1);

        field_spec_maxFailedIndexesLabel = new QLabel(section1Content);
        field_spec_maxFailedIndexesLabel->setObjectName("field_spec_maxFailedIndexesLabel");
        field_spec_maxFailedIndexesLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_maxFailedIndexesLabel, 8, 0, 1, 1);

        field_spec_maxFailedIndexes = new QLineEdit(section1Content);
        field_spec_maxFailedIndexes->setObjectName("field_spec_maxFailedIndexes");

        section1ContentLayout->addWidget(field_spec_maxFailedIndexes, 8, 1, 1, 1);

        field_spec_podReplacementPolicyLabel = new QLabel(section1Content);
        field_spec_podReplacementPolicyLabel->setObjectName("field_spec_podReplacementPolicyLabel");
        field_spec_podReplacementPolicyLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_podReplacementPolicyLabel, 9, 0, 1, 1);

        field_spec_podReplacementPolicy = new QComboBox(section1Content);
        field_spec_podReplacementPolicy->addItem(QString());
        field_spec_podReplacementPolicy->addItem(QString());
        field_spec_podReplacementPolicy->addItem(QString());
        field_spec_podReplacementPolicy->setObjectName("field_spec_podReplacementPolicy");

        section1ContentLayout->addWidget(field_spec_podReplacementPolicy, 9, 1, 1, 1);

        field_spec_podFailurePolicy_rules = new QGroupBox(section1Content);
        field_spec_podFailurePolicy_rules->setObjectName("field_spec_podFailurePolicy_rules");
        field_spec_podFailurePolicy_rulesLayout = new QVBoxLayout(field_spec_podFailurePolicy_rules);
        field_spec_podFailurePolicy_rulesLayout->setObjectName("field_spec_podFailurePolicy_rulesLayout");
        field_spec_podFailurePolicy_rulesAdd = new QPushButton(field_spec_podFailurePolicy_rules);
        field_spec_podFailurePolicy_rulesAdd->setObjectName("field_spec_podFailurePolicy_rulesAdd");

        field_spec_podFailurePolicy_rulesLayout->addWidget(field_spec_podFailurePolicy_rulesAdd);

        field_spec_podFailurePolicy_rulesRows = new QWidget(field_spec_podFailurePolicy_rules);
        field_spec_podFailurePolicy_rulesRows->setObjectName("field_spec_podFailurePolicy_rulesRows");
        field_spec_podFailurePolicy_rulesRowsLayout = new QVBoxLayout(field_spec_podFailurePolicy_rulesRows);
        field_spec_podFailurePolicy_rulesRowsLayout->setObjectName("field_spec_podFailurePolicy_rulesRowsLayout");
        field_spec_podFailurePolicy_rulesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_podFailurePolicy_rulesLayout->addWidget(field_spec_podFailurePolicy_rulesRows);

        field_spec_podFailurePolicy_rulesEmpty = new QCheckBox(field_spec_podFailurePolicy_rules);
        field_spec_podFailurePolicy_rulesEmpty->setObjectName("field_spec_podFailurePolicy_rulesEmpty");

        field_spec_podFailurePolicy_rulesLayout->addWidget(field_spec_podFailurePolicy_rulesEmpty);


        section1ContentLayout->addWidget(field_spec_podFailurePolicy_rules, 10, 0, 1, 2);

        field_spec_successPolicy_rules = new QGroupBox(section1Content);
        field_spec_successPolicy_rules->setObjectName("field_spec_successPolicy_rules");
        field_spec_successPolicy_rulesLayout = new QVBoxLayout(field_spec_successPolicy_rules);
        field_spec_successPolicy_rulesLayout->setObjectName("field_spec_successPolicy_rulesLayout");
        field_spec_successPolicy_rulesAdd = new QPushButton(field_spec_successPolicy_rules);
        field_spec_successPolicy_rulesAdd->setObjectName("field_spec_successPolicy_rulesAdd");

        field_spec_successPolicy_rulesLayout->addWidget(field_spec_successPolicy_rulesAdd);

        field_spec_successPolicy_rulesRows = new QWidget(field_spec_successPolicy_rules);
        field_spec_successPolicy_rulesRows->setObjectName("field_spec_successPolicy_rulesRows");
        field_spec_successPolicy_rulesRowsLayout = new QVBoxLayout(field_spec_successPolicy_rulesRows);
        field_spec_successPolicy_rulesRowsLayout->setObjectName("field_spec_successPolicy_rulesRowsLayout");
        field_spec_successPolicy_rulesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_successPolicy_rulesLayout->addWidget(field_spec_successPolicy_rulesRows);

        field_spec_successPolicy_rulesEmpty = new QCheckBox(field_spec_successPolicy_rules);
        field_spec_successPolicy_rulesEmpty->setObjectName("field_spec_successPolicy_rulesEmpty");

        field_spec_successPolicy_rulesLayout->addWidget(field_spec_successPolicy_rulesEmpty);


        section1ContentLayout->addWidget(field_spec_successPolicy_rules, 11, 0, 1, 2);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 12, 0, 1, 2);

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


        retranslateUi(JobConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(JobConfig);
    } // setupUi

    void retranslateUi(QWidget *JobConfig)
    {
        hideResource->setText(QCoreApplication::translate("JobConfig", "Job", nullptr));
        nameLabel->setText(QCoreApplication::translate("JobConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("JobConfig", "Namespace:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("JobConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("JobConfig", "batch/v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("JobConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("JobConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("JobConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("JobConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("JobConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("JobConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("JobConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("JobConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("JobConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("JobConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("JobConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("JobConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("JobConfig", "Metadata", nullptr));
        field_spec_parallelismLabel->setText(QCoreApplication::translate("JobConfig", "Parallelism", nullptr));
        field_spec_parallelism->setPlaceholderText(QCoreApplication::translate("JobConfig", "1", nullptr));
        field_spec_completionsLabel->setText(QCoreApplication::translate("JobConfig", "Completions", nullptr));
        field_spec_completions->setPlaceholderText(QCoreApplication::translate("JobConfig", "1", nullptr));
        field_spec_backoffLimitLabel->setText(QCoreApplication::translate("JobConfig", "Backoff limit", nullptr));
        field_spec_backoffLimit->setPlaceholderText(QCoreApplication::translate("JobConfig", "3", nullptr));
        field_spec_activeDeadlineSecondsLabel->setText(QCoreApplication::translate("JobConfig", "Active deadline (s)", nullptr));
        field_spec_activeDeadlineSeconds->setPlaceholderText(QCoreApplication::translate("JobConfig", "600", nullptr));
        field_spec_ttlSecondsAfterFinishedLabel->setText(QCoreApplication::translate("JobConfig", "TTL after finished (s)", nullptr));
        field_spec_ttlSecondsAfterFinished->setPlaceholderText(QCoreApplication::translate("JobConfig", "300", nullptr));
        field_spec_completionModeLabel->setText(QCoreApplication::translate("JobConfig", "Completion mode", nullptr));
        field_spec_completionMode->setItemText(0, QCoreApplication::translate("JobConfig", "(unset)", nullptr));
        field_spec_completionMode->setItemText(1, QCoreApplication::translate("JobConfig", "NonIndexed", nullptr));
        field_spec_completionMode->setItemText(2, QCoreApplication::translate("JobConfig", "Indexed", nullptr));

        field_spec_manualSelector->setText(QCoreApplication::translate("JobConfig", "Manual selector", nullptr));
        field_spec_backoffLimitPerIndexLabel->setText(QCoreApplication::translate("JobConfig", "Backoff limit per index", nullptr));
        field_spec_maxFailedIndexesLabel->setText(QCoreApplication::translate("JobConfig", "Maximum failed indexes", nullptr));
        field_spec_podReplacementPolicyLabel->setText(QCoreApplication::translate("JobConfig", "Pod replacement policy", nullptr));
        field_spec_podReplacementPolicy->setItemText(0, QCoreApplication::translate("JobConfig", "(unset)", nullptr));
        field_spec_podReplacementPolicy->setItemText(1, QCoreApplication::translate("JobConfig", "TerminatingOrFailed", nullptr));
        field_spec_podReplacementPolicy->setItemText(2, QCoreApplication::translate("JobConfig", "Failed", nullptr));

        field_spec_podFailurePolicy_rules->setTitle(QCoreApplication::translate("JobConfig", "Pod failure policy / rules", nullptr));
        field_spec_podFailurePolicy_rulesAdd->setText(QCoreApplication::translate("JobConfig", "Add rules", nullptr));
        field_spec_podFailurePolicy_rulesEmpty->setText(QCoreApplication::translate("JobConfig", "Include empty collection", nullptr));
        field_spec_successPolicy_rules->setTitle(QCoreApplication::translate("JobConfig", "Success policy / rules", nullptr));
        field_spec_successPolicy_rulesAdd->setText(QCoreApplication::translate("JobConfig", "Add rules", nullptr));
        field_spec_successPolicy_rulesEmpty->setText(QCoreApplication::translate("JobConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("JobConfig", "Spec", nullptr));
        field_spec_selector_matchLabels->setTitle(QCoreApplication::translate("JobConfig", "Match labels", nullptr));
        field_spec_selector_matchLabelsAdd->setText(QCoreApplication::translate("JobConfig", "Add match label", nullptr));
        field_spec_selector_matchLabelsEmpty->setText(QCoreApplication::translate("JobConfig", "Include empty collection", nullptr));
        field_spec_selector_matchExpressions->setTitle(QCoreApplication::translate("JobConfig", "Match expressions", nullptr));
        field_spec_selector_matchExpressionsAdd->setText(QCoreApplication::translate("JobConfig", "Add match expression", nullptr));
        field_spec_selector_matchExpressionsEmpty->setText(QCoreApplication::translate("JobConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("JobConfig", "Selector", nullptr));
        BaddPod->setText(QCoreApplication::translate("JobConfig", "Add Pod", nullptr));
        (void)JobConfig;
    } // retranslateUi

};

namespace Ui {
    class JobConfig: public Ui_JobConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_JOBCONFIG_H
