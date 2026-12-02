/********************************************************************************
** Form generated from reading UI file 'verticalpodautoscalerconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VERTICALPODAUTOSCALERCONFIG_H
#define UI_VERTICALPODAUTOSCALERCONFIG_H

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

class Ui_VerticalPodAutoscalerConfig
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
    QLabel *field_spec_targetRef_apiVersionLabel;
    QLineEdit *field_spec_targetRef_apiVersion;
    QLabel *field_spec_targetRef_kindLabel;
    QLineEdit *field_spec_targetRef_kind;
    QLabel *field_spec_targetRef_nameLabel;
    QLineEdit *field_spec_targetRef_name;
    QLabel *field_spec_updatePolicy_updateModeLabel;
    QComboBox *field_spec_updatePolicy_updateMode;
    QLabel *field_spec_updatePolicy_minReplicasLabel;
    QLineEdit *field_spec_updatePolicy_minReplicas;
    QGroupBox *field_spec_updatePolicy_evictionRequirements;
    QVBoxLayout *field_spec_updatePolicy_evictionRequirementsLayout;
    QPushButton *field_spec_updatePolicy_evictionRequirementsAdd;
    QWidget *field_spec_updatePolicy_evictionRequirementsRows;
    QVBoxLayout *field_spec_updatePolicy_evictionRequirementsRowsLayout;
    QCheckBox *field_spec_updatePolicy_evictionRequirementsEmpty;
    QGroupBox *field_spec_recommenders;
    QVBoxLayout *field_spec_recommendersLayout;
    QPushButton *field_spec_recommendersAdd;
    QWidget *field_spec_recommendersRows;
    QVBoxLayout *field_spec_recommendersRowsLayout;
    QCheckBox *field_spec_recommendersEmpty;
    QSpacerItem *spacer1;
    QWidget *section2Page;
    QVBoxLayout *section2Layout;
    QScrollArea *section2Scroll;
    QWidget *section2Content;
    QGridLayout *section2ContentLayout;
    QGroupBox *field_spec_resourcePolicy_containerPolicies;
    QVBoxLayout *field_spec_resourcePolicy_containerPoliciesLayout;
    QPushButton *field_spec_resourcePolicy_containerPoliciesAdd;
    QWidget *field_spec_resourcePolicy_containerPoliciesRows;
    QVBoxLayout *field_spec_resourcePolicy_containerPoliciesRowsLayout;
    QCheckBox *field_spec_resourcePolicy_containerPoliciesEmpty;
    QSpacerItem *spacer2;

    void setupUi(QWidget *VerticalPodAutoscalerConfig)
    {
        if (VerticalPodAutoscalerConfig->objectName().isEmpty())
            VerticalPodAutoscalerConfig->setObjectName("VerticalPodAutoscalerConfig");
        VerticalPodAutoscalerConfig->resize(540, 520);
        VerticalPodAutoscalerConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(VerticalPodAutoscalerConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(VerticalPodAutoscalerConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(VerticalPodAutoscalerConfig);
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
        field_spec_targetRef_apiVersionLabel = new QLabel(section1Content);
        field_spec_targetRef_apiVersionLabel->setObjectName("field_spec_targetRef_apiVersionLabel");
        field_spec_targetRef_apiVersionLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_targetRef_apiVersionLabel, 0, 0, 1, 1);

        field_spec_targetRef_apiVersion = new QLineEdit(section1Content);
        field_spec_targetRef_apiVersion->setObjectName("field_spec_targetRef_apiVersion");

        section1ContentLayout->addWidget(field_spec_targetRef_apiVersion, 0, 1, 1, 1);

        field_spec_targetRef_kindLabel = new QLabel(section1Content);
        field_spec_targetRef_kindLabel->setObjectName("field_spec_targetRef_kindLabel");
        field_spec_targetRef_kindLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_targetRef_kindLabel, 1, 0, 1, 1);

        field_spec_targetRef_kind = new QLineEdit(section1Content);
        field_spec_targetRef_kind->setObjectName("field_spec_targetRef_kind");

        section1ContentLayout->addWidget(field_spec_targetRef_kind, 1, 1, 1, 1);

        field_spec_targetRef_nameLabel = new QLabel(section1Content);
        field_spec_targetRef_nameLabel->setObjectName("field_spec_targetRef_nameLabel");
        field_spec_targetRef_nameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_targetRef_nameLabel, 2, 0, 1, 1);

        field_spec_targetRef_name = new QLineEdit(section1Content);
        field_spec_targetRef_name->setObjectName("field_spec_targetRef_name");

        section1ContentLayout->addWidget(field_spec_targetRef_name, 2, 1, 1, 1);

        field_spec_updatePolicy_updateModeLabel = new QLabel(section1Content);
        field_spec_updatePolicy_updateModeLabel->setObjectName("field_spec_updatePolicy_updateModeLabel");
        field_spec_updatePolicy_updateModeLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_updatePolicy_updateModeLabel, 3, 0, 1, 1);

        field_spec_updatePolicy_updateMode = new QComboBox(section1Content);
        field_spec_updatePolicy_updateMode->addItem(QString());
        field_spec_updatePolicy_updateMode->addItem(QString());
        field_spec_updatePolicy_updateMode->addItem(QString());
        field_spec_updatePolicy_updateMode->addItem(QString());
        field_spec_updatePolicy_updateMode->addItem(QString());
        field_spec_updatePolicy_updateMode->addItem(QString());
        field_spec_updatePolicy_updateMode->addItem(QString());
        field_spec_updatePolicy_updateMode->setObjectName("field_spec_updatePolicy_updateMode");

        section1ContentLayout->addWidget(field_spec_updatePolicy_updateMode, 3, 1, 1, 1);

        field_spec_updatePolicy_minReplicasLabel = new QLabel(section1Content);
        field_spec_updatePolicy_minReplicasLabel->setObjectName("field_spec_updatePolicy_minReplicasLabel");
        field_spec_updatePolicy_minReplicasLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_updatePolicy_minReplicasLabel, 4, 0, 1, 1);

        field_spec_updatePolicy_minReplicas = new QLineEdit(section1Content);
        field_spec_updatePolicy_minReplicas->setObjectName("field_spec_updatePolicy_minReplicas");

        section1ContentLayout->addWidget(field_spec_updatePolicy_minReplicas, 4, 1, 1, 1);

        field_spec_updatePolicy_evictionRequirements = new QGroupBox(section1Content);
        field_spec_updatePolicy_evictionRequirements->setObjectName("field_spec_updatePolicy_evictionRequirements");
        field_spec_updatePolicy_evictionRequirementsLayout = new QVBoxLayout(field_spec_updatePolicy_evictionRequirements);
        field_spec_updatePolicy_evictionRequirementsLayout->setObjectName("field_spec_updatePolicy_evictionRequirementsLayout");
        field_spec_updatePolicy_evictionRequirementsAdd = new QPushButton(field_spec_updatePolicy_evictionRequirements);
        field_spec_updatePolicy_evictionRequirementsAdd->setObjectName("field_spec_updatePolicy_evictionRequirementsAdd");

        field_spec_updatePolicy_evictionRequirementsLayout->addWidget(field_spec_updatePolicy_evictionRequirementsAdd);

        field_spec_updatePolicy_evictionRequirementsRows = new QWidget(field_spec_updatePolicy_evictionRequirements);
        field_spec_updatePolicy_evictionRequirementsRows->setObjectName("field_spec_updatePolicy_evictionRequirementsRows");
        field_spec_updatePolicy_evictionRequirementsRowsLayout = new QVBoxLayout(field_spec_updatePolicy_evictionRequirementsRows);
        field_spec_updatePolicy_evictionRequirementsRowsLayout->setObjectName("field_spec_updatePolicy_evictionRequirementsRowsLayout");
        field_spec_updatePolicy_evictionRequirementsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_updatePolicy_evictionRequirementsLayout->addWidget(field_spec_updatePolicy_evictionRequirementsRows);

        field_spec_updatePolicy_evictionRequirementsEmpty = new QCheckBox(field_spec_updatePolicy_evictionRequirements);
        field_spec_updatePolicy_evictionRequirementsEmpty->setObjectName("field_spec_updatePolicy_evictionRequirementsEmpty");

        field_spec_updatePolicy_evictionRequirementsLayout->addWidget(field_spec_updatePolicy_evictionRequirementsEmpty);


        section1ContentLayout->addWidget(field_spec_updatePolicy_evictionRequirements, 5, 0, 1, 2);

        field_spec_recommenders = new QGroupBox(section1Content);
        field_spec_recommenders->setObjectName("field_spec_recommenders");
        field_spec_recommendersLayout = new QVBoxLayout(field_spec_recommenders);
        field_spec_recommendersLayout->setObjectName("field_spec_recommendersLayout");
        field_spec_recommendersAdd = new QPushButton(field_spec_recommenders);
        field_spec_recommendersAdd->setObjectName("field_spec_recommendersAdd");

        field_spec_recommendersLayout->addWidget(field_spec_recommendersAdd);

        field_spec_recommendersRows = new QWidget(field_spec_recommenders);
        field_spec_recommendersRows->setObjectName("field_spec_recommendersRows");
        field_spec_recommendersRowsLayout = new QVBoxLayout(field_spec_recommendersRows);
        field_spec_recommendersRowsLayout->setObjectName("field_spec_recommendersRowsLayout");
        field_spec_recommendersRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_recommendersLayout->addWidget(field_spec_recommendersRows);

        field_spec_recommendersEmpty = new QCheckBox(field_spec_recommenders);
        field_spec_recommendersEmpty->setObjectName("field_spec_recommendersEmpty");

        field_spec_recommendersLayout->addWidget(field_spec_recommendersEmpty);


        section1ContentLayout->addWidget(field_spec_recommenders, 6, 0, 1, 2);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 7, 0, 1, 2);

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
        field_spec_resourcePolicy_containerPolicies = new QGroupBox(section2Content);
        field_spec_resourcePolicy_containerPolicies->setObjectName("field_spec_resourcePolicy_containerPolicies");
        field_spec_resourcePolicy_containerPoliciesLayout = new QVBoxLayout(field_spec_resourcePolicy_containerPolicies);
        field_spec_resourcePolicy_containerPoliciesLayout->setObjectName("field_spec_resourcePolicy_containerPoliciesLayout");
        field_spec_resourcePolicy_containerPoliciesAdd = new QPushButton(field_spec_resourcePolicy_containerPolicies);
        field_spec_resourcePolicy_containerPoliciesAdd->setObjectName("field_spec_resourcePolicy_containerPoliciesAdd");

        field_spec_resourcePolicy_containerPoliciesLayout->addWidget(field_spec_resourcePolicy_containerPoliciesAdd);

        field_spec_resourcePolicy_containerPoliciesRows = new QWidget(field_spec_resourcePolicy_containerPolicies);
        field_spec_resourcePolicy_containerPoliciesRows->setObjectName("field_spec_resourcePolicy_containerPoliciesRows");
        field_spec_resourcePolicy_containerPoliciesRowsLayout = new QVBoxLayout(field_spec_resourcePolicy_containerPoliciesRows);
        field_spec_resourcePolicy_containerPoliciesRowsLayout->setObjectName("field_spec_resourcePolicy_containerPoliciesRowsLayout");
        field_spec_resourcePolicy_containerPoliciesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_resourcePolicy_containerPoliciesLayout->addWidget(field_spec_resourcePolicy_containerPoliciesRows);

        field_spec_resourcePolicy_containerPoliciesEmpty = new QCheckBox(field_spec_resourcePolicy_containerPolicies);
        field_spec_resourcePolicy_containerPoliciesEmpty->setObjectName("field_spec_resourcePolicy_containerPoliciesEmpty");

        field_spec_resourcePolicy_containerPoliciesLayout->addWidget(field_spec_resourcePolicy_containerPoliciesEmpty);


        section2ContentLayout->addWidget(field_spec_resourcePolicy_containerPolicies, 0, 0, 1, 2);

        spacer2 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section2ContentLayout->addItem(spacer2, 1, 0, 1, 2);

        section2Scroll->setWidget(section2Content);

        section2Layout->addWidget(section2Scroll);

        toolBox->addItem(section2Page, QString::fromUtf8("Resource policy"));

        bodyLayout->addWidget(toolBox);


        verticalLayout->addWidget(resourceWidget);


        retranslateUi(VerticalPodAutoscalerConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(VerticalPodAutoscalerConfig);
    } // setupUi

    void retranslateUi(QWidget *VerticalPodAutoscalerConfig)
    {
        hideResource->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "VerticalPodAutoscaler", nullptr));
        nameLabel->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Namespace:", nullptr));
        field_labels->setTitle(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Include empty collection", nullptr));
        field_annotations->setTitle(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Include empty collection", nullptr));
        field_finalizers->setTitle(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Finalizers", nullptr));
        field_finalizersAdd->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Add finalizer", nullptr));
        field_finalizersEmpty->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("VerticalPodAutoscalerConfig", "Metadata", nullptr));
        field_spec_targetRef_apiVersionLabel->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Target API version", nullptr));
        field_spec_targetRef_apiVersion->setPlaceholderText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "apps/v1", nullptr));
        field_spec_targetRef_kindLabel->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Target kind", nullptr));
        field_spec_targetRef_kind->setPlaceholderText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Deployment", nullptr));
        field_spec_targetRef_nameLabel->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Target name", nullptr));
        field_spec_targetRef_name->setPlaceholderText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "example", nullptr));
        field_spec_updatePolicy_updateModeLabel->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Update mode", nullptr));
        field_spec_updatePolicy_updateMode->setItemText(0, QCoreApplication::translate("VerticalPodAutoscalerConfig", "(unset)", nullptr));
        field_spec_updatePolicy_updateMode->setItemText(1, QCoreApplication::translate("VerticalPodAutoscalerConfig", "Off", nullptr));
        field_spec_updatePolicy_updateMode->setItemText(2, QCoreApplication::translate("VerticalPodAutoscalerConfig", "Initial", nullptr));
        field_spec_updatePolicy_updateMode->setItemText(3, QCoreApplication::translate("VerticalPodAutoscalerConfig", "Recreate", nullptr));
        field_spec_updatePolicy_updateMode->setItemText(4, QCoreApplication::translate("VerticalPodAutoscalerConfig", "InPlaceOrRecreate", nullptr));
        field_spec_updatePolicy_updateMode->setItemText(5, QCoreApplication::translate("VerticalPodAutoscalerConfig", "InPlace", nullptr));
        field_spec_updatePolicy_updateMode->setItemText(6, QCoreApplication::translate("VerticalPodAutoscalerConfig", "Auto", nullptr));

        field_spec_updatePolicy_minReplicasLabel->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Minimum replicas", nullptr));
        field_spec_updatePolicy_evictionRequirements->setTitle(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Eviction requirements", nullptr));
        field_spec_updatePolicy_evictionRequirementsAdd->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Add Eviction requirements", nullptr));
        field_spec_updatePolicy_evictionRequirementsEmpty->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Include empty collection", nullptr));
        field_spec_recommenders->setTitle(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Recommenders", nullptr));
        field_spec_recommendersAdd->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Add Recommenders", nullptr));
        field_spec_recommendersEmpty->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("VerticalPodAutoscalerConfig", "Spec", nullptr));
        field_spec_resourcePolicy_containerPolicies->setTitle(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Container resource policies", nullptr));
        field_spec_resourcePolicy_containerPoliciesAdd->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Add Container resource policies", nullptr));
        field_spec_resourcePolicy_containerPoliciesEmpty->setText(QCoreApplication::translate("VerticalPodAutoscalerConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("VerticalPodAutoscalerConfig", "Resource policy", nullptr));
        (void)VerticalPodAutoscalerConfig;
    } // retranslateUi

};

namespace Ui {
    class VerticalPodAutoscalerConfig: public Ui_VerticalPodAutoscalerConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VERTICALPODAUTOSCALERCONFIG_H
