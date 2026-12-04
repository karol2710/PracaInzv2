/********************************************************************************
** Form generated from reading UI file 'replicasetconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REPLICASETCONFIG_H
#define UI_REPLICASETCONFIG_H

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

class Ui_ReplicaSetConfig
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

    void setupUi(QWidget *ReplicaSetConfig)
    {
        if (ReplicaSetConfig->objectName().isEmpty())
            ReplicaSetConfig->setObjectName("ReplicaSetConfig");
        ReplicaSetConfig->resize(540, 520);
        ReplicaSetConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(ReplicaSetConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(ReplicaSetConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(ReplicaSetConfig);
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

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 2, 0, 1, 2);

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


        retranslateUi(ReplicaSetConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(ReplicaSetConfig);
    } // setupUi

    void retranslateUi(QWidget *ReplicaSetConfig)
    {
        hideResource->setText(QCoreApplication::translate("ReplicaSetConfig", "ReplicaSet", nullptr));
        nameLabel->setText(QCoreApplication::translate("ReplicaSetConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("ReplicaSetConfig", "Namespace:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("ReplicaSetConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("ReplicaSetConfig", "apps/v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("ReplicaSetConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("ReplicaSetConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("ReplicaSetConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("ReplicaSetConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("ReplicaSetConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("ReplicaSetConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("ReplicaSetConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("ReplicaSetConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("ReplicaSetConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("ReplicaSetConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("ReplicaSetConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("ReplicaSetConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("ReplicaSetConfig", "Metadata", nullptr));
        field_spec_replicasLabel->setText(QCoreApplication::translate("ReplicaSetConfig", "Replicas", nullptr));
        field_spec_replicas->setPlaceholderText(QCoreApplication::translate("ReplicaSetConfig", "2", nullptr));
        field_spec_minReadySecondsLabel->setText(QCoreApplication::translate("ReplicaSetConfig", "Minimum ready (s)", nullptr));
        field_spec_minReadySeconds->setPlaceholderText(QCoreApplication::translate("ReplicaSetConfig", "0", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("ReplicaSetConfig", "Spec", nullptr));
        field_spec_selector_matchLabels->setTitle(QCoreApplication::translate("ReplicaSetConfig", "Match labels", nullptr));
        field_spec_selector_matchLabelsAdd->setText(QCoreApplication::translate("ReplicaSetConfig", "Add match label", nullptr));
        field_spec_selector_matchLabelsEmpty->setText(QCoreApplication::translate("ReplicaSetConfig", "Include empty collection", nullptr));
        field_spec_selector_matchExpressions->setTitle(QCoreApplication::translate("ReplicaSetConfig", "Match expressions", nullptr));
        field_spec_selector_matchExpressionsAdd->setText(QCoreApplication::translate("ReplicaSetConfig", "Add match expression", nullptr));
        field_spec_selector_matchExpressionsEmpty->setText(QCoreApplication::translate("ReplicaSetConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("ReplicaSetConfig", "Selector", nullptr));
        BaddPod->setText(QCoreApplication::translate("ReplicaSetConfig", "Add Pod", nullptr));
        (void)ReplicaSetConfig;
    } // retranslateUi

};

namespace Ui {
    class ReplicaSetConfig: public Ui_ReplicaSetConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REPLICASETCONFIG_H
