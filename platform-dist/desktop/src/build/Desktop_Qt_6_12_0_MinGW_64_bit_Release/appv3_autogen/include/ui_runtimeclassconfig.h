/********************************************************************************
** Form generated from reading UI file 'runtimeclassconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RUNTIMECLASSCONFIG_H
#define UI_RUNTIMECLASSCONFIG_H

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

class Ui_RuntimeClassConfig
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
    QLabel *field_handlerLabel;
    QLineEdit *field_handler;
    QLabel *field_overhead_podFixed_cpuLabel;
    QLineEdit *field_overhead_podFixed_cpu;
    QLabel *field_overhead_podFixed_memoryLabel;
    QLineEdit *field_overhead_podFixed_memory;
    QGroupBox *field_scheduling_tolerations;
    QVBoxLayout *field_scheduling_tolerationsLayout;
    QPushButton *field_scheduling_tolerationsAdd;
    QWidget *field_scheduling_tolerationsRows;
    QVBoxLayout *field_scheduling_tolerationsRowsLayout;
    QCheckBox *field_scheduling_tolerationsEmpty;
    QSpacerItem *spacer1;

    void setupUi(QWidget *RuntimeClassConfig)
    {
        if (RuntimeClassConfig->objectName().isEmpty())
            RuntimeClassConfig->setObjectName("RuntimeClassConfig");
        RuntimeClassConfig->resize(540, 520);
        RuntimeClassConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(RuntimeClassConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(RuntimeClassConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(RuntimeClassConfig);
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
        field_handlerLabel = new QLabel(section1Content);
        field_handlerLabel->setObjectName("field_handlerLabel");
        field_handlerLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_handlerLabel, 0, 0, 1, 1);

        field_handler = new QLineEdit(section1Content);
        field_handler->setObjectName("field_handler");

        section1ContentLayout->addWidget(field_handler, 0, 1, 1, 1);

        field_overhead_podFixed_cpuLabel = new QLabel(section1Content);
        field_overhead_podFixed_cpuLabel->setObjectName("field_overhead_podFixed_cpuLabel");
        field_overhead_podFixed_cpuLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_overhead_podFixed_cpuLabel, 1, 0, 1, 1);

        field_overhead_podFixed_cpu = new QLineEdit(section1Content);
        field_overhead_podFixed_cpu->setObjectName("field_overhead_podFixed_cpu");

        section1ContentLayout->addWidget(field_overhead_podFixed_cpu, 1, 1, 1, 1);

        field_overhead_podFixed_memoryLabel = new QLabel(section1Content);
        field_overhead_podFixed_memoryLabel->setObjectName("field_overhead_podFixed_memoryLabel");
        field_overhead_podFixed_memoryLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_overhead_podFixed_memoryLabel, 2, 0, 1, 1);

        field_overhead_podFixed_memory = new QLineEdit(section1Content);
        field_overhead_podFixed_memory->setObjectName("field_overhead_podFixed_memory");

        section1ContentLayout->addWidget(field_overhead_podFixed_memory, 2, 1, 1, 1);

        field_scheduling_tolerations = new QGroupBox(section1Content);
        field_scheduling_tolerations->setObjectName("field_scheduling_tolerations");
        field_scheduling_tolerationsLayout = new QVBoxLayout(field_scheduling_tolerations);
        field_scheduling_tolerationsLayout->setObjectName("field_scheduling_tolerationsLayout");
        field_scheduling_tolerationsAdd = new QPushButton(field_scheduling_tolerations);
        field_scheduling_tolerationsAdd->setObjectName("field_scheduling_tolerationsAdd");

        field_scheduling_tolerationsLayout->addWidget(field_scheduling_tolerationsAdd);

        field_scheduling_tolerationsRows = new QWidget(field_scheduling_tolerations);
        field_scheduling_tolerationsRows->setObjectName("field_scheduling_tolerationsRows");
        field_scheduling_tolerationsRowsLayout = new QVBoxLayout(field_scheduling_tolerationsRows);
        field_scheduling_tolerationsRowsLayout->setObjectName("field_scheduling_tolerationsRowsLayout");
        field_scheduling_tolerationsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_scheduling_tolerationsLayout->addWidget(field_scheduling_tolerationsRows);

        field_scheduling_tolerationsEmpty = new QCheckBox(field_scheduling_tolerations);
        field_scheduling_tolerationsEmpty->setObjectName("field_scheduling_tolerationsEmpty");

        field_scheduling_tolerationsLayout->addWidget(field_scheduling_tolerationsEmpty);


        section1ContentLayout->addWidget(field_scheduling_tolerations, 3, 0, 1, 2);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 4, 0, 1, 2);

        section1Scroll->setWidget(section1Content);

        section1Layout->addWidget(section1Scroll);

        toolBox->addItem(section1Page, QString::fromUtf8("Spec"));

        bodyLayout->addWidget(toolBox);


        verticalLayout->addWidget(resourceWidget);


        retranslateUi(RuntimeClassConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(RuntimeClassConfig);
    } // setupUi

    void retranslateUi(QWidget *RuntimeClassConfig)
    {
        hideResource->setText(QCoreApplication::translate("RuntimeClassConfig", "RuntimeClass", nullptr));
        nameLabel->setText(QCoreApplication::translate("RuntimeClassConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("RuntimeClassConfig", "Scope:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("RuntimeClassConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("RuntimeClassConfig", "node.k8s.io/v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("RuntimeClassConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("RuntimeClassConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("RuntimeClassConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("RuntimeClassConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("RuntimeClassConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("RuntimeClassConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("RuntimeClassConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("RuntimeClassConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("RuntimeClassConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("RuntimeClassConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("RuntimeClassConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("RuntimeClassConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("RuntimeClassConfig", "Metadata", nullptr));
        field_handlerLabel->setText(QCoreApplication::translate("RuntimeClassConfig", "Runtime handler", nullptr));
        field_handler->setPlaceholderText(QCoreApplication::translate("RuntimeClassConfig", "runc", nullptr));
        field_overhead_podFixed_cpuLabel->setText(QCoreApplication::translate("RuntimeClassConfig", "Pod fixed / cpu", nullptr));
        field_overhead_podFixed_cpu->setPlaceholderText(QCoreApplication::translate("RuntimeClassConfig", "100m", nullptr));
        field_overhead_podFixed_memoryLabel->setText(QCoreApplication::translate("RuntimeClassConfig", "Pod fixed / memory", nullptr));
        field_overhead_podFixed_memory->setPlaceholderText(QCoreApplication::translate("RuntimeClassConfig", "64Mi", nullptr));
        field_scheduling_tolerations->setTitle(QCoreApplication::translate("RuntimeClassConfig", "Scheduling tolerations", nullptr));
        field_scheduling_tolerationsAdd->setText(QCoreApplication::translate("RuntimeClassConfig", "Add Scheduling tolerations", nullptr));
        field_scheduling_tolerationsEmpty->setText(QCoreApplication::translate("RuntimeClassConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("RuntimeClassConfig", "Spec", nullptr));
        (void)RuntimeClassConfig;
    } // retranslateUi

};

namespace Ui {
    class RuntimeClassConfig: public Ui_RuntimeClassConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RUNTIMECLASSCONFIG_H
