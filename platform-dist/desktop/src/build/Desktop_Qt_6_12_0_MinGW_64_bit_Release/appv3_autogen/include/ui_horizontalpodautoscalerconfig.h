/********************************************************************************
** Form generated from reading UI file 'horizontalpodautoscalerconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HORIZONTALPODAUTOSCALERCONFIG_H
#define UI_HORIZONTALPODAUTOSCALERCONFIG_H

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

class Ui_HorizontalPodAutoscalerConfig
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
    QGroupBox *field_labels;
    QVBoxLayout *field_labelsLayout;
    QPushButton *field_labelsAdd;
    QWidget *field_labelsRows;
    QVBoxLayout *field_labelsRowsLayout;
    QCheckBox *field_labelsEmpty;
    QGroupBox *field_annotations;
    QVBoxLayout *field_annotationsLayout;
    QPushButton *field_annotationsAdd;
    QWidget *field_annotationsRows;
    QVBoxLayout *field_annotationsRowsLayout;
    QCheckBox *field_annotationsEmpty;
    QGroupBox *field_ownerReferences;
    QVBoxLayout *field_ownerReferencesLayout;
    QPushButton *field_ownerReferencesAdd;
    QWidget *field_ownerReferencesRows;
    QVBoxLayout *field_ownerReferencesRowsLayout;
    QCheckBox *field_ownerReferencesEmpty;
    QGroupBox *field_finalizers;
    QVBoxLayout *field_finalizersLayout;
    QPushButton *field_finalizersAdd;
    QWidget *field_finalizersRows;
    QVBoxLayout *field_finalizersRowsLayout;
    QCheckBox *field_finalizersEmpty;
    QSpacerItem *spacer0;
    QWidget *section1Page;
    QVBoxLayout *section1Layout;
    QScrollArea *section1Scroll;
    QWidget *section1Content;
    QGridLayout *section1ContentLayout;
    QLabel *field_spec_scaleTargetRef_apiVersionLabel;
    QLineEdit *field_spec_scaleTargetRef_apiVersion;
    QLabel *field_spec_scaleTargetRef_kindLabel;
    QLineEdit *field_spec_scaleTargetRef_kind;
    QLabel *field_spec_scaleTargetRef_nameLabel;
    QLineEdit *field_spec_scaleTargetRef_name;
    QLabel *field_spec_minReplicasLabel;
    QLineEdit *field_spec_minReplicas;
    QLabel *field_spec_maxReplicasLabel;
    QLineEdit *field_spec_maxReplicas;
    QSpacerItem *spacer1;
    QWidget *section2Page;
    QVBoxLayout *section2Layout;
    QScrollArea *section2Scroll;
    QWidget *section2Content;
    QGridLayout *section2ContentLayout;
    QGroupBox *field_spec_metrics;
    QVBoxLayout *field_spec_metricsLayout;
    QPushButton *field_spec_metricsAdd;
    QWidget *field_spec_metricsRows;
    QVBoxLayout *field_spec_metricsRowsLayout;
    QCheckBox *field_spec_metricsEmpty;
    QSpacerItem *spacer2;
    QWidget *section3Page;
    QVBoxLayout *section3Layout;
    QScrollArea *section3Scroll;
    QWidget *section3Content;
    QGridLayout *section3ContentLayout;
    QLabel *field_spec_behavior_scaleUp_stabilizationWindowSecondsLabel;
    QLineEdit *field_spec_behavior_scaleUp_stabilizationWindowSeconds;
    QLabel *field_spec_behavior_scaleUp_selectPolicyLabel;
    QComboBox *field_spec_behavior_scaleUp_selectPolicy;
    QGroupBox *field_spec_behavior_scaleUp_policies;
    QVBoxLayout *field_spec_behavior_scaleUp_policiesLayout;
    QPushButton *field_spec_behavior_scaleUp_policiesAdd;
    QWidget *field_spec_behavior_scaleUp_policiesRows;
    QVBoxLayout *field_spec_behavior_scaleUp_policiesRowsLayout;
    QCheckBox *field_spec_behavior_scaleUp_policiesEmpty;
    QLabel *field_spec_behavior_scaleDown_stabilizationWindowSecondsLabel;
    QLineEdit *field_spec_behavior_scaleDown_stabilizationWindowSeconds;
    QLabel *field_spec_behavior_scaleDown_selectPolicyLabel;
    QComboBox *field_spec_behavior_scaleDown_selectPolicy;
    QGroupBox *field_spec_behavior_scaleDown_policies;
    QVBoxLayout *field_spec_behavior_scaleDown_policiesLayout;
    QPushButton *field_spec_behavior_scaleDown_policiesAdd;
    QWidget *field_spec_behavior_scaleDown_policiesRows;
    QVBoxLayout *field_spec_behavior_scaleDown_policiesRowsLayout;
    QCheckBox *field_spec_behavior_scaleDown_policiesEmpty;
    QSpacerItem *spacer3;

    void setupUi(QWidget *HorizontalPodAutoscalerConfig)
    {
        if (HorizontalPodAutoscalerConfig->objectName().isEmpty())
            HorizontalPodAutoscalerConfig->setObjectName("HorizontalPodAutoscalerConfig");
        HorizontalPodAutoscalerConfig->resize(540, 520);
        HorizontalPodAutoscalerConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(HorizontalPodAutoscalerConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(HorizontalPodAutoscalerConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(HorizontalPodAutoscalerConfig);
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


        metaContentLayout->addWidget(field_labels, 2, 0, 1, 2);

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


        metaContentLayout->addWidget(field_annotations, 3, 0, 1, 2);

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


        metaContentLayout->addWidget(field_ownerReferences, 4, 0, 1, 2);

        field_finalizers = new QGroupBox(metaContent);
        field_finalizers->setObjectName("field_finalizers");
        field_finalizersLayout = new QVBoxLayout(field_finalizers);
        field_finalizersLayout->setObjectName("field_finalizersLayout");
        field_finalizersAdd = new QPushButton(field_finalizers);
        field_finalizersAdd->setObjectName("field_finalizersAdd");

        field_finalizersLayout->addWidget(field_finalizersAdd);

        field_finalizersRows = new QWidget(field_finalizers);
        field_finalizersRows->setObjectName("field_finalizersRows");
        field_finalizersRowsLayout = new QVBoxLayout(field_finalizersRows);
        field_finalizersRowsLayout->setObjectName("field_finalizersRowsLayout");
        field_finalizersRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_finalizersLayout->addWidget(field_finalizersRows);

        field_finalizersEmpty = new QCheckBox(field_finalizers);
        field_finalizersEmpty->setObjectName("field_finalizersEmpty");

        field_finalizersLayout->addWidget(field_finalizersEmpty);


        metaContentLayout->addWidget(field_finalizers, 5, 0, 1, 2);

        spacer0 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        metaContentLayout->addItem(spacer0, 6, 0, 1, 2);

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
        field_spec_scaleTargetRef_apiVersionLabel = new QLabel(section1Content);
        field_spec_scaleTargetRef_apiVersionLabel->setObjectName("field_spec_scaleTargetRef_apiVersionLabel");
        field_spec_scaleTargetRef_apiVersionLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_scaleTargetRef_apiVersionLabel, 0, 0, 1, 1);

        field_spec_scaleTargetRef_apiVersion = new QLineEdit(section1Content);
        field_spec_scaleTargetRef_apiVersion->setObjectName("field_spec_scaleTargetRef_apiVersion");

        section1ContentLayout->addWidget(field_spec_scaleTargetRef_apiVersion, 0, 1, 1, 1);

        field_spec_scaleTargetRef_kindLabel = new QLabel(section1Content);
        field_spec_scaleTargetRef_kindLabel->setObjectName("field_spec_scaleTargetRef_kindLabel");
        field_spec_scaleTargetRef_kindLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_scaleTargetRef_kindLabel, 1, 0, 1, 1);

        field_spec_scaleTargetRef_kind = new QLineEdit(section1Content);
        field_spec_scaleTargetRef_kind->setObjectName("field_spec_scaleTargetRef_kind");

        section1ContentLayout->addWidget(field_spec_scaleTargetRef_kind, 1, 1, 1, 1);

        field_spec_scaleTargetRef_nameLabel = new QLabel(section1Content);
        field_spec_scaleTargetRef_nameLabel->setObjectName("field_spec_scaleTargetRef_nameLabel");
        field_spec_scaleTargetRef_nameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_scaleTargetRef_nameLabel, 2, 0, 1, 1);

        field_spec_scaleTargetRef_name = new QLineEdit(section1Content);
        field_spec_scaleTargetRef_name->setObjectName("field_spec_scaleTargetRef_name");

        section1ContentLayout->addWidget(field_spec_scaleTargetRef_name, 2, 1, 1, 1);

        field_spec_minReplicasLabel = new QLabel(section1Content);
        field_spec_minReplicasLabel->setObjectName("field_spec_minReplicasLabel");
        field_spec_minReplicasLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_minReplicasLabel, 3, 0, 1, 1);

        field_spec_minReplicas = new QLineEdit(section1Content);
        field_spec_minReplicas->setObjectName("field_spec_minReplicas");

        section1ContentLayout->addWidget(field_spec_minReplicas, 3, 1, 1, 1);

        field_spec_maxReplicasLabel = new QLabel(section1Content);
        field_spec_maxReplicasLabel->setObjectName("field_spec_maxReplicasLabel");
        field_spec_maxReplicasLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_maxReplicasLabel, 4, 0, 1, 1);

        field_spec_maxReplicas = new QLineEdit(section1Content);
        field_spec_maxReplicas->setObjectName("field_spec_maxReplicas");

        section1ContentLayout->addWidget(field_spec_maxReplicas, 4, 1, 1, 1);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 5, 0, 1, 2);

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
        field_spec_metrics = new QGroupBox(section2Content);
        field_spec_metrics->setObjectName("field_spec_metrics");
        field_spec_metricsLayout = new QVBoxLayout(field_spec_metrics);
        field_spec_metricsLayout->setObjectName("field_spec_metricsLayout");
        field_spec_metricsAdd = new QPushButton(field_spec_metrics);
        field_spec_metricsAdd->setObjectName("field_spec_metricsAdd");

        field_spec_metricsLayout->addWidget(field_spec_metricsAdd);

        field_spec_metricsRows = new QWidget(field_spec_metrics);
        field_spec_metricsRows->setObjectName("field_spec_metricsRows");
        field_spec_metricsRowsLayout = new QVBoxLayout(field_spec_metricsRows);
        field_spec_metricsRowsLayout->setObjectName("field_spec_metricsRowsLayout");
        field_spec_metricsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_metricsLayout->addWidget(field_spec_metricsRows);

        field_spec_metricsEmpty = new QCheckBox(field_spec_metrics);
        field_spec_metricsEmpty->setObjectName("field_spec_metricsEmpty");

        field_spec_metricsLayout->addWidget(field_spec_metricsEmpty);


        section2ContentLayout->addWidget(field_spec_metrics, 0, 0, 1, 2);

        spacer2 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section2ContentLayout->addItem(spacer2, 1, 0, 1, 2);

        section2Scroll->setWidget(section2Content);

        section2Layout->addWidget(section2Scroll);

        toolBox->addItem(section2Page, QString::fromUtf8("Metrics"));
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
        field_spec_behavior_scaleUp_stabilizationWindowSecondsLabel = new QLabel(section3Content);
        field_spec_behavior_scaleUp_stabilizationWindowSecondsLabel->setObjectName("field_spec_behavior_scaleUp_stabilizationWindowSecondsLabel");
        field_spec_behavior_scaleUp_stabilizationWindowSecondsLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_behavior_scaleUp_stabilizationWindowSecondsLabel, 0, 0, 1, 1);

        field_spec_behavior_scaleUp_stabilizationWindowSeconds = new QLineEdit(section3Content);
        field_spec_behavior_scaleUp_stabilizationWindowSeconds->setObjectName("field_spec_behavior_scaleUp_stabilizationWindowSeconds");

        section3ContentLayout->addWidget(field_spec_behavior_scaleUp_stabilizationWindowSeconds, 0, 1, 1, 1);

        field_spec_behavior_scaleUp_selectPolicyLabel = new QLabel(section3Content);
        field_spec_behavior_scaleUp_selectPolicyLabel->setObjectName("field_spec_behavior_scaleUp_selectPolicyLabel");
        field_spec_behavior_scaleUp_selectPolicyLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_behavior_scaleUp_selectPolicyLabel, 1, 0, 1, 1);

        field_spec_behavior_scaleUp_selectPolicy = new QComboBox(section3Content);
        field_spec_behavior_scaleUp_selectPolicy->addItem(QString());
        field_spec_behavior_scaleUp_selectPolicy->addItem(QString());
        field_spec_behavior_scaleUp_selectPolicy->addItem(QString());
        field_spec_behavior_scaleUp_selectPolicy->addItem(QString());
        field_spec_behavior_scaleUp_selectPolicy->setObjectName("field_spec_behavior_scaleUp_selectPolicy");

        section3ContentLayout->addWidget(field_spec_behavior_scaleUp_selectPolicy, 1, 1, 1, 1);

        field_spec_behavior_scaleUp_policies = new QGroupBox(section3Content);
        field_spec_behavior_scaleUp_policies->setObjectName("field_spec_behavior_scaleUp_policies");
        field_spec_behavior_scaleUp_policiesLayout = new QVBoxLayout(field_spec_behavior_scaleUp_policies);
        field_spec_behavior_scaleUp_policiesLayout->setObjectName("field_spec_behavior_scaleUp_policiesLayout");
        field_spec_behavior_scaleUp_policiesAdd = new QPushButton(field_spec_behavior_scaleUp_policies);
        field_spec_behavior_scaleUp_policiesAdd->setObjectName("field_spec_behavior_scaleUp_policiesAdd");

        field_spec_behavior_scaleUp_policiesLayout->addWidget(field_spec_behavior_scaleUp_policiesAdd);

        field_spec_behavior_scaleUp_policiesRows = new QWidget(field_spec_behavior_scaleUp_policies);
        field_spec_behavior_scaleUp_policiesRows->setObjectName("field_spec_behavior_scaleUp_policiesRows");
        field_spec_behavior_scaleUp_policiesRowsLayout = new QVBoxLayout(field_spec_behavior_scaleUp_policiesRows);
        field_spec_behavior_scaleUp_policiesRowsLayout->setObjectName("field_spec_behavior_scaleUp_policiesRowsLayout");
        field_spec_behavior_scaleUp_policiesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_behavior_scaleUp_policiesLayout->addWidget(field_spec_behavior_scaleUp_policiesRows);

        field_spec_behavior_scaleUp_policiesEmpty = new QCheckBox(field_spec_behavior_scaleUp_policies);
        field_spec_behavior_scaleUp_policiesEmpty->setObjectName("field_spec_behavior_scaleUp_policiesEmpty");

        field_spec_behavior_scaleUp_policiesLayout->addWidget(field_spec_behavior_scaleUp_policiesEmpty);


        section3ContentLayout->addWidget(field_spec_behavior_scaleUp_policies, 2, 0, 1, 2);

        field_spec_behavior_scaleDown_stabilizationWindowSecondsLabel = new QLabel(section3Content);
        field_spec_behavior_scaleDown_stabilizationWindowSecondsLabel->setObjectName("field_spec_behavior_scaleDown_stabilizationWindowSecondsLabel");
        field_spec_behavior_scaleDown_stabilizationWindowSecondsLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_behavior_scaleDown_stabilizationWindowSecondsLabel, 3, 0, 1, 1);

        field_spec_behavior_scaleDown_stabilizationWindowSeconds = new QLineEdit(section3Content);
        field_spec_behavior_scaleDown_stabilizationWindowSeconds->setObjectName("field_spec_behavior_scaleDown_stabilizationWindowSeconds");

        section3ContentLayout->addWidget(field_spec_behavior_scaleDown_stabilizationWindowSeconds, 3, 1, 1, 1);

        field_spec_behavior_scaleDown_selectPolicyLabel = new QLabel(section3Content);
        field_spec_behavior_scaleDown_selectPolicyLabel->setObjectName("field_spec_behavior_scaleDown_selectPolicyLabel");
        field_spec_behavior_scaleDown_selectPolicyLabel->setWordWrap(true);

        section3ContentLayout->addWidget(field_spec_behavior_scaleDown_selectPolicyLabel, 4, 0, 1, 1);

        field_spec_behavior_scaleDown_selectPolicy = new QComboBox(section3Content);
        field_spec_behavior_scaleDown_selectPolicy->addItem(QString());
        field_spec_behavior_scaleDown_selectPolicy->addItem(QString());
        field_spec_behavior_scaleDown_selectPolicy->addItem(QString());
        field_spec_behavior_scaleDown_selectPolicy->addItem(QString());
        field_spec_behavior_scaleDown_selectPolicy->setObjectName("field_spec_behavior_scaleDown_selectPolicy");

        section3ContentLayout->addWidget(field_spec_behavior_scaleDown_selectPolicy, 4, 1, 1, 1);

        field_spec_behavior_scaleDown_policies = new QGroupBox(section3Content);
        field_spec_behavior_scaleDown_policies->setObjectName("field_spec_behavior_scaleDown_policies");
        field_spec_behavior_scaleDown_policiesLayout = new QVBoxLayout(field_spec_behavior_scaleDown_policies);
        field_spec_behavior_scaleDown_policiesLayout->setObjectName("field_spec_behavior_scaleDown_policiesLayout");
        field_spec_behavior_scaleDown_policiesAdd = new QPushButton(field_spec_behavior_scaleDown_policies);
        field_spec_behavior_scaleDown_policiesAdd->setObjectName("field_spec_behavior_scaleDown_policiesAdd");

        field_spec_behavior_scaleDown_policiesLayout->addWidget(field_spec_behavior_scaleDown_policiesAdd);

        field_spec_behavior_scaleDown_policiesRows = new QWidget(field_spec_behavior_scaleDown_policies);
        field_spec_behavior_scaleDown_policiesRows->setObjectName("field_spec_behavior_scaleDown_policiesRows");
        field_spec_behavior_scaleDown_policiesRowsLayout = new QVBoxLayout(field_spec_behavior_scaleDown_policiesRows);
        field_spec_behavior_scaleDown_policiesRowsLayout->setObjectName("field_spec_behavior_scaleDown_policiesRowsLayout");
        field_spec_behavior_scaleDown_policiesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_behavior_scaleDown_policiesLayout->addWidget(field_spec_behavior_scaleDown_policiesRows);

        field_spec_behavior_scaleDown_policiesEmpty = new QCheckBox(field_spec_behavior_scaleDown_policies);
        field_spec_behavior_scaleDown_policiesEmpty->setObjectName("field_spec_behavior_scaleDown_policiesEmpty");

        field_spec_behavior_scaleDown_policiesLayout->addWidget(field_spec_behavior_scaleDown_policiesEmpty);


        section3ContentLayout->addWidget(field_spec_behavior_scaleDown_policies, 5, 0, 1, 2);

        spacer3 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section3ContentLayout->addItem(spacer3, 6, 0, 1, 2);

        section3Scroll->setWidget(section3Content);

        section3Layout->addWidget(section3Scroll);

        toolBox->addItem(section3Page, QString::fromUtf8("Scaling behavior"));

        bodyLayout->addWidget(toolBox);


        verticalLayout->addWidget(resourceWidget);


        retranslateUi(HorizontalPodAutoscalerConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(HorizontalPodAutoscalerConfig);
    } // setupUi

    void retranslateUi(QWidget *HorizontalPodAutoscalerConfig)
    {
        hideResource->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "HorizontalPodAutoscaler", nullptr));
        nameLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Namespace:", nullptr));
        field_labels->setTitle(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Include empty collection", nullptr));
        field_annotations->setTitle(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Include empty collection", nullptr));
        field_finalizers->setTitle(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Finalizers", nullptr));
        field_finalizersAdd->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Add finalizer", nullptr));
        field_finalizersEmpty->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Metadata", nullptr));
        field_spec_scaleTargetRef_apiVersionLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Target API version", nullptr));
        field_spec_scaleTargetRef_apiVersion->setPlaceholderText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "apps/v1", nullptr));
        field_spec_scaleTargetRef_kindLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Target kind", nullptr));
        field_spec_scaleTargetRef_kind->setPlaceholderText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Deployment", nullptr));
        field_spec_scaleTargetRef_nameLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Target name", nullptr));
        field_spec_scaleTargetRef_name->setPlaceholderText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "example", nullptr));
        field_spec_minReplicasLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Minimum replicas", nullptr));
        field_spec_minReplicas->setPlaceholderText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "1", nullptr));
        field_spec_maxReplicasLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Maximum replicas", nullptr));
        field_spec_maxReplicas->setPlaceholderText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "3", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Spec", nullptr));
        field_spec_metrics->setTitle(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Metrics", nullptr));
        field_spec_metricsAdd->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Add metric", nullptr));
        field_spec_metricsEmpty->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Metrics", nullptr));
        field_spec_behavior_scaleUp_stabilizationWindowSecondsLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Scale-up behavior / stabilizationWindowSeconds", nullptr));
        field_spec_behavior_scaleUp_selectPolicyLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Scale-up behavior / selectPolicy", nullptr));
        field_spec_behavior_scaleUp_selectPolicy->setItemText(0, QCoreApplication::translate("HorizontalPodAutoscalerConfig", "(unset)", nullptr));
        field_spec_behavior_scaleUp_selectPolicy->setItemText(1, QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Max", nullptr));
        field_spec_behavior_scaleUp_selectPolicy->setItemText(2, QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Min", nullptr));
        field_spec_behavior_scaleUp_selectPolicy->setItemText(3, QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Disabled", nullptr));

        field_spec_behavior_scaleUp_policies->setTitle(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Scale-up behavior / policies", nullptr));
        field_spec_behavior_scaleUp_policiesAdd->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Add policies", nullptr));
        field_spec_behavior_scaleUp_policiesEmpty->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Include empty collection", nullptr));
        field_spec_behavior_scaleDown_stabilizationWindowSecondsLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Scale-down behavior / stabilizationWindowSeconds", nullptr));
        field_spec_behavior_scaleDown_selectPolicyLabel->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Scale-down behavior / selectPolicy", nullptr));
        field_spec_behavior_scaleDown_selectPolicy->setItemText(0, QCoreApplication::translate("HorizontalPodAutoscalerConfig", "(unset)", nullptr));
        field_spec_behavior_scaleDown_selectPolicy->setItemText(1, QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Max", nullptr));
        field_spec_behavior_scaleDown_selectPolicy->setItemText(2, QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Min", nullptr));
        field_spec_behavior_scaleDown_selectPolicy->setItemText(3, QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Disabled", nullptr));

        field_spec_behavior_scaleDown_policies->setTitle(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Scale-down behavior / policies", nullptr));
        field_spec_behavior_scaleDown_policiesAdd->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Add policies", nullptr));
        field_spec_behavior_scaleDown_policiesEmpty->setText(QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section3Page), QCoreApplication::translate("HorizontalPodAutoscalerConfig", "Scaling behavior", nullptr));
        (void)HorizontalPodAutoscalerConfig;
    } // retranslateUi

};

namespace Ui {
    class HorizontalPodAutoscalerConfig: public Ui_HorizontalPodAutoscalerConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HORIZONTALPODAUTOSCALERCONFIG_H
