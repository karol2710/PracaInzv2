/********************************************************************************
** Form generated from reading UI file 'serviceconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SERVICECONFIG_H
#define UI_SERVICECONFIG_H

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

class Ui_ServiceConfig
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
    QLabel *field_spec_typeLabel;
    QComboBox *field_spec_type;
    QGroupBox *field_spec_selector;
    QVBoxLayout *field_spec_selectorLayout;
    QPushButton *field_spec_selectorAdd;
    QWidget *field_spec_selectorRows;
    QVBoxLayout *field_spec_selectorRowsLayout;
    QCheckBox *field_spec_selectorEmpty;
    QLabel *field_spec_clusterIPLabel;
    QLineEdit *field_spec_clusterIP;
    QLabel *field_spec_externalNameLabel;
    QLineEdit *field_spec_externalName;
    QLabel *field_spec_sessionAffinityLabel;
    QComboBox *field_spec_sessionAffinity;
    QLabel *field_spec_sessionAffinityConfig_clientIP_timeoutSecondsLabel;
    QLineEdit *field_spec_sessionAffinityConfig_clientIP_timeoutSeconds;
    QCheckBox *field_spec_publishNotReadyAddresses;
    QLabel *field_spec_trafficDistributionLabel;
    QLineEdit *field_spec_trafficDistribution;
    QSpacerItem *spacer1;
    QWidget *section2Page;
    QVBoxLayout *section2Layout;
    QScrollArea *section2Scroll;
    QWidget *section2Content;
    QGridLayout *section2ContentLayout;
    QGroupBox *field_spec_ports;
    QVBoxLayout *field_spec_portsLayout;
    QPushButton *field_spec_portsAdd;
    QWidget *field_spec_portsRows;
    QVBoxLayout *field_spec_portsRowsLayout;
    QCheckBox *field_spec_portsEmpty;
    QSpacerItem *spacer2;

    void setupUi(QWidget *ServiceConfig)
    {
        if (ServiceConfig->objectName().isEmpty())
            ServiceConfig->setObjectName("ServiceConfig");
        ServiceConfig->resize(540, 520);
        ServiceConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(ServiceConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(ServiceConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(ServiceConfig);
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
        field_spec_typeLabel = new QLabel(section1Content);
        field_spec_typeLabel->setObjectName("field_spec_typeLabel");
        field_spec_typeLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_typeLabel, 0, 0, 1, 1);

        field_spec_type = new QComboBox(section1Content);
        field_spec_type->addItem(QString());
        field_spec_type->addItem(QString());
        field_spec_type->addItem(QString());
        field_spec_type->addItem(QString());
        field_spec_type->addItem(QString());
        field_spec_type->setObjectName("field_spec_type");

        section1ContentLayout->addWidget(field_spec_type, 0, 1, 1, 1);

        field_spec_selector = new QGroupBox(section1Content);
        field_spec_selector->setObjectName("field_spec_selector");
        field_spec_selectorLayout = new QVBoxLayout(field_spec_selector);
        field_spec_selectorLayout->setObjectName("field_spec_selectorLayout");
        field_spec_selectorAdd = new QPushButton(field_spec_selector);
        field_spec_selectorAdd->setObjectName("field_spec_selectorAdd");

        field_spec_selectorLayout->addWidget(field_spec_selectorAdd);

        field_spec_selectorRows = new QWidget(field_spec_selector);
        field_spec_selectorRows->setObjectName("field_spec_selectorRows");
        field_spec_selectorRowsLayout = new QVBoxLayout(field_spec_selectorRows);
        field_spec_selectorRowsLayout->setObjectName("field_spec_selectorRowsLayout");
        field_spec_selectorRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_selectorLayout->addWidget(field_spec_selectorRows);

        field_spec_selectorEmpty = new QCheckBox(field_spec_selector);
        field_spec_selectorEmpty->setObjectName("field_spec_selectorEmpty");

        field_spec_selectorLayout->addWidget(field_spec_selectorEmpty);


        section1ContentLayout->addWidget(field_spec_selector, 1, 0, 1, 2);

        field_spec_clusterIPLabel = new QLabel(section1Content);
        field_spec_clusterIPLabel->setObjectName("field_spec_clusterIPLabel");
        field_spec_clusterIPLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_clusterIPLabel, 2, 0, 1, 1);

        field_spec_clusterIP = new QLineEdit(section1Content);
        field_spec_clusterIP->setObjectName("field_spec_clusterIP");

        section1ContentLayout->addWidget(field_spec_clusterIP, 2, 1, 1, 1);

        field_spec_externalNameLabel = new QLabel(section1Content);
        field_spec_externalNameLabel->setObjectName("field_spec_externalNameLabel");
        field_spec_externalNameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_externalNameLabel, 3, 0, 1, 1);

        field_spec_externalName = new QLineEdit(section1Content);
        field_spec_externalName->setObjectName("field_spec_externalName");

        section1ContentLayout->addWidget(field_spec_externalName, 3, 1, 1, 1);

        field_spec_sessionAffinityLabel = new QLabel(section1Content);
        field_spec_sessionAffinityLabel->setObjectName("field_spec_sessionAffinityLabel");
        field_spec_sessionAffinityLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_sessionAffinityLabel, 4, 0, 1, 1);

        field_spec_sessionAffinity = new QComboBox(section1Content);
        field_spec_sessionAffinity->addItem(QString());
        field_spec_sessionAffinity->addItem(QString());
        field_spec_sessionAffinity->addItem(QString());
        field_spec_sessionAffinity->setObjectName("field_spec_sessionAffinity");

        section1ContentLayout->addWidget(field_spec_sessionAffinity, 4, 1, 1, 1);

        field_spec_sessionAffinityConfig_clientIP_timeoutSecondsLabel = new QLabel(section1Content);
        field_spec_sessionAffinityConfig_clientIP_timeoutSecondsLabel->setObjectName("field_spec_sessionAffinityConfig_clientIP_timeoutSecondsLabel");
        field_spec_sessionAffinityConfig_clientIP_timeoutSecondsLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_sessionAffinityConfig_clientIP_timeoutSecondsLabel, 5, 0, 1, 1);

        field_spec_sessionAffinityConfig_clientIP_timeoutSeconds = new QLineEdit(section1Content);
        field_spec_sessionAffinityConfig_clientIP_timeoutSeconds->setObjectName("field_spec_sessionAffinityConfig_clientIP_timeoutSeconds");

        section1ContentLayout->addWidget(field_spec_sessionAffinityConfig_clientIP_timeoutSeconds, 5, 1, 1, 1);

        field_spec_publishNotReadyAddresses = new QCheckBox(section1Content);
        field_spec_publishNotReadyAddresses->setObjectName("field_spec_publishNotReadyAddresses");
        field_spec_publishNotReadyAddresses->setTristate(true);

        section1ContentLayout->addWidget(field_spec_publishNotReadyAddresses, 6, 0, 1, 2);

        field_spec_trafficDistributionLabel = new QLabel(section1Content);
        field_spec_trafficDistributionLabel->setObjectName("field_spec_trafficDistributionLabel");
        field_spec_trafficDistributionLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_spec_trafficDistributionLabel, 7, 0, 1, 1);

        field_spec_trafficDistribution = new QLineEdit(section1Content);
        field_spec_trafficDistribution->setObjectName("field_spec_trafficDistribution");

        section1ContentLayout->addWidget(field_spec_trafficDistribution, 7, 1, 1, 1);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 8, 0, 1, 2);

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
        field_spec_ports = new QGroupBox(section2Content);
        field_spec_ports->setObjectName("field_spec_ports");
        field_spec_portsLayout = new QVBoxLayout(field_spec_ports);
        field_spec_portsLayout->setObjectName("field_spec_portsLayout");
        field_spec_portsAdd = new QPushButton(field_spec_ports);
        field_spec_portsAdd->setObjectName("field_spec_portsAdd");

        field_spec_portsLayout->addWidget(field_spec_portsAdd);

        field_spec_portsRows = new QWidget(field_spec_ports);
        field_spec_portsRows->setObjectName("field_spec_portsRows");
        field_spec_portsRowsLayout = new QVBoxLayout(field_spec_portsRows);
        field_spec_portsRowsLayout->setObjectName("field_spec_portsRowsLayout");
        field_spec_portsRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_portsLayout->addWidget(field_spec_portsRows);

        field_spec_portsEmpty = new QCheckBox(field_spec_ports);
        field_spec_portsEmpty->setObjectName("field_spec_portsEmpty");

        field_spec_portsLayout->addWidget(field_spec_portsEmpty);


        section2ContentLayout->addWidget(field_spec_ports, 0, 0, 1, 2);

        spacer2 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section2ContentLayout->addItem(spacer2, 1, 0, 1, 2);

        section2Scroll->setWidget(section2Content);

        section2Layout->addWidget(section2Scroll);

        toolBox->addItem(section2Page, QString::fromUtf8("Ports"));

        bodyLayout->addWidget(toolBox);


        verticalLayout->addWidget(resourceWidget);


        retranslateUi(ServiceConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(ServiceConfig);
    } // setupUi

    void retranslateUi(QWidget *ServiceConfig)
    {
        hideResource->setText(QCoreApplication::translate("ServiceConfig", "Service", nullptr));
        nameLabel->setText(QCoreApplication::translate("ServiceConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("ServiceConfig", "Namespace:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("ServiceConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("ServiceConfig", "v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("ServiceConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("ServiceConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("ServiceConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("ServiceConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("ServiceConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("ServiceConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("ServiceConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("ServiceConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("ServiceConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("ServiceConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("ServiceConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("ServiceConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("ServiceConfig", "Metadata", nullptr));
        field_spec_typeLabel->setText(QCoreApplication::translate("ServiceConfig", "Service type", nullptr));
        field_spec_type->setItemText(0, QCoreApplication::translate("ServiceConfig", "(unset)", nullptr));
        field_spec_type->setItemText(1, QCoreApplication::translate("ServiceConfig", "ClusterIP", nullptr));
        field_spec_type->setItemText(2, QCoreApplication::translate("ServiceConfig", "NodePort", nullptr));
        field_spec_type->setItemText(3, QCoreApplication::translate("ServiceConfig", "LoadBalancer", nullptr));
        field_spec_type->setItemText(4, QCoreApplication::translate("ServiceConfig", "ExternalName", nullptr));

        field_spec_selector->setTitle(QCoreApplication::translate("ServiceConfig", "Selector labels", nullptr));
        field_spec_selectorAdd->setText(QCoreApplication::translate("ServiceConfig", "Add Selector labels", nullptr));
        field_spec_selectorEmpty->setText(QCoreApplication::translate("ServiceConfig", "Include empty collection", nullptr));
        field_spec_clusterIPLabel->setText(QCoreApplication::translate("ServiceConfig", "Cluster IP", nullptr));
        field_spec_clusterIP->setPlaceholderText(QCoreApplication::translate("ServiceConfig", "None for headless", nullptr));
        field_spec_externalNameLabel->setText(QCoreApplication::translate("ServiceConfig", "External name", nullptr));
        field_spec_externalName->setPlaceholderText(QCoreApplication::translate("ServiceConfig", "example.test", nullptr));
        field_spec_sessionAffinityLabel->setText(QCoreApplication::translate("ServiceConfig", "Session affinity", nullptr));
        field_spec_sessionAffinity->setItemText(0, QCoreApplication::translate("ServiceConfig", "(unset)", nullptr));
        field_spec_sessionAffinity->setItemText(1, QCoreApplication::translate("ServiceConfig", "None", nullptr));
        field_spec_sessionAffinity->setItemText(2, QCoreApplication::translate("ServiceConfig", "ClientIP", nullptr));

        field_spec_sessionAffinityConfig_clientIP_timeoutSecondsLabel->setText(QCoreApplication::translate("ServiceConfig", "Session affinity config / clientIP / timeoutSeconds", nullptr));
        field_spec_publishNotReadyAddresses->setText(QCoreApplication::translate("ServiceConfig", "Publish not-ready addresses", nullptr));
        field_spec_trafficDistributionLabel->setText(QCoreApplication::translate("ServiceConfig", "Traffic distribution", nullptr));
        field_spec_trafficDistribution->setPlaceholderText(QCoreApplication::translate("ServiceConfig", "PreferSameZone", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("ServiceConfig", "Spec", nullptr));
        field_spec_ports->setTitle(QCoreApplication::translate("ServiceConfig", "Ports", nullptr));
        field_spec_portsAdd->setText(QCoreApplication::translate("ServiceConfig", "Add port", nullptr));
        field_spec_portsEmpty->setText(QCoreApplication::translate("ServiceConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("ServiceConfig", "Ports", nullptr));
        (void)ServiceConfig;
    } // retranslateUi

};

namespace Ui {
    class ServiceConfig: public Ui_ServiceConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SERVICECONFIG_H
