/********************************************************************************
** Form generated from reading UI file 'grpcrouteconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GRPCROUTECONFIG_H
#define UI_GRPCROUTECONFIG_H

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

class Ui_GRPCRouteConfig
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
    QLabel *field_gatewayNameDisplayLabel;
    QLineEdit *field_gatewayNameDisplay;
    QLabel *field_gatewayNamespaceDisplayLabel;
    QLineEdit *field_gatewayNamespaceDisplay;
    QLabel *field_gatewaySectionNameLabel;
    QLineEdit *field_gatewaySectionName;
    QGroupBox *field_spec_hostnames;
    QVBoxLayout *field_spec_hostnamesLayout;
    QPushButton *field_spec_hostnamesAdd;
    QWidget *field_spec_hostnamesRows;
    QVBoxLayout *field_spec_hostnamesRowsLayout;
    QCheckBox *field_spec_hostnamesEmpty;
    QSpacerItem *spacer1;
    QWidget *section2Page;
    QVBoxLayout *section2Layout;
    QScrollArea *section2Scroll;
    QWidget *section2Content;
    QGridLayout *section2ContentLayout;
    QGroupBox *field_spec_rules;
    QVBoxLayout *field_spec_rulesLayout;
    QPushButton *field_spec_rulesAdd;
    QWidget *field_spec_rulesRows;
    QVBoxLayout *field_spec_rulesRowsLayout;
    QCheckBox *field_spec_rulesEmpty;
    QSpacerItem *spacer2;

    void setupUi(QWidget *GRPCRouteConfig)
    {
        if (GRPCRouteConfig->objectName().isEmpty())
            GRPCRouteConfig->setObjectName("GRPCRouteConfig");
        GRPCRouteConfig->resize(540, 520);
        GRPCRouteConfig->setMaximumSize(QSize(540, 16777215));
        verticalLayout = new QVBoxLayout(GRPCRouteConfig);
        verticalLayout->setObjectName("verticalLayout");
        hideResource = new QToolButton(GRPCRouteConfig);
        hideResource->setObjectName("hideResource");

        verticalLayout->addWidget(hideResource);

        resourceWidget = new QWidget(GRPCRouteConfig);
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
        field_gatewayNameDisplayLabel = new QLabel(section1Content);
        field_gatewayNameDisplayLabel->setObjectName("field_gatewayNameDisplayLabel");
        field_gatewayNameDisplayLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_gatewayNameDisplayLabel, 0, 0, 1, 1);

        field_gatewayNameDisplay = new QLineEdit(section1Content);
        field_gatewayNameDisplay->setObjectName("field_gatewayNameDisplay");
        field_gatewayNameDisplay->setReadOnly(true);

        section1ContentLayout->addWidget(field_gatewayNameDisplay, 0, 1, 1, 1);

        field_gatewayNamespaceDisplayLabel = new QLabel(section1Content);
        field_gatewayNamespaceDisplayLabel->setObjectName("field_gatewayNamespaceDisplayLabel");
        field_gatewayNamespaceDisplayLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_gatewayNamespaceDisplayLabel, 1, 0, 1, 1);

        field_gatewayNamespaceDisplay = new QLineEdit(section1Content);
        field_gatewayNamespaceDisplay->setObjectName("field_gatewayNamespaceDisplay");
        field_gatewayNamespaceDisplay->setReadOnly(true);

        section1ContentLayout->addWidget(field_gatewayNamespaceDisplay, 1, 1, 1, 1);

        field_gatewaySectionNameLabel = new QLabel(section1Content);
        field_gatewaySectionNameLabel->setObjectName("field_gatewaySectionNameLabel");
        field_gatewaySectionNameLabel->setWordWrap(true);

        section1ContentLayout->addWidget(field_gatewaySectionNameLabel, 2, 0, 1, 1);

        field_gatewaySectionName = new QLineEdit(section1Content);
        field_gatewaySectionName->setObjectName("field_gatewaySectionName");

        section1ContentLayout->addWidget(field_gatewaySectionName, 2, 1, 1, 1);

        field_spec_hostnames = new QGroupBox(section1Content);
        field_spec_hostnames->setObjectName("field_spec_hostnames");
        field_spec_hostnamesLayout = new QVBoxLayout(field_spec_hostnames);
        field_spec_hostnamesLayout->setObjectName("field_spec_hostnamesLayout");
        field_spec_hostnamesAdd = new QPushButton(field_spec_hostnames);
        field_spec_hostnamesAdd->setObjectName("field_spec_hostnamesAdd");

        field_spec_hostnamesLayout->addWidget(field_spec_hostnamesAdd);

        field_spec_hostnamesRows = new QWidget(field_spec_hostnames);
        field_spec_hostnamesRows->setObjectName("field_spec_hostnamesRows");
        field_spec_hostnamesRowsLayout = new QVBoxLayout(field_spec_hostnamesRows);
        field_spec_hostnamesRowsLayout->setObjectName("field_spec_hostnamesRowsLayout");
        field_spec_hostnamesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_hostnamesLayout->addWidget(field_spec_hostnamesRows);

        field_spec_hostnamesEmpty = new QCheckBox(field_spec_hostnames);
        field_spec_hostnamesEmpty->setObjectName("field_spec_hostnamesEmpty");

        field_spec_hostnamesLayout->addWidget(field_spec_hostnamesEmpty);


        section1ContentLayout->addWidget(field_spec_hostnames, 3, 0, 1, 2);

        spacer1 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section1ContentLayout->addItem(spacer1, 4, 0, 1, 2);

        section1Scroll->setWidget(section1Content);

        section1Layout->addWidget(section1Scroll);

        toolBox->addItem(section1Page, QString::fromUtf8("Gateway"));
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
        field_spec_rules = new QGroupBox(section2Content);
        field_spec_rules->setObjectName("field_spec_rules");
        field_spec_rulesLayout = new QVBoxLayout(field_spec_rules);
        field_spec_rulesLayout->setObjectName("field_spec_rulesLayout");
        field_spec_rulesAdd = new QPushButton(field_spec_rules);
        field_spec_rulesAdd->setObjectName("field_spec_rulesAdd");

        field_spec_rulesLayout->addWidget(field_spec_rulesAdd);

        field_spec_rulesRows = new QWidget(field_spec_rules);
        field_spec_rulesRows->setObjectName("field_spec_rulesRows");
        field_spec_rulesRowsLayout = new QVBoxLayout(field_spec_rulesRows);
        field_spec_rulesRowsLayout->setObjectName("field_spec_rulesRowsLayout");
        field_spec_rulesRowsLayout->setContentsMargins(0, 0, 0, 0);

        field_spec_rulesLayout->addWidget(field_spec_rulesRows);

        field_spec_rulesEmpty = new QCheckBox(field_spec_rules);
        field_spec_rulesEmpty->setObjectName("field_spec_rulesEmpty");

        field_spec_rulesLayout->addWidget(field_spec_rulesEmpty);


        section2ContentLayout->addWidget(field_spec_rules, 0, 0, 1, 2);

        spacer2 = new QSpacerItem(0, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        section2ContentLayout->addItem(spacer2, 1, 0, 1, 2);

        section2Scroll->setWidget(section2Content);

        section2Layout->addWidget(section2Scroll);

        toolBox->addItem(section2Page, QString::fromUtf8("Rules"));

        bodyLayout->addWidget(toolBox);


        verticalLayout->addWidget(resourceWidget);


        retranslateUi(GRPCRouteConfig);

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(GRPCRouteConfig);
    } // setupUi

    void retranslateUi(QWidget *GRPCRouteConfig)
    {
        hideResource->setText(QCoreApplication::translate("GRPCRouteConfig", "GRPCRoute", nullptr));
        nameLabel->setText(QCoreApplication::translate("GRPCRouteConfig", "Name:", nullptr));
        namespaceLabel->setText(QCoreApplication::translate("GRPCRouteConfig", "Namespace:", nullptr));
        field_apiVersionDisplayLabel->setText(QCoreApplication::translate("GRPCRouteConfig", "API version:", nullptr));
        field_apiVersionDisplay->setText(QCoreApplication::translate("GRPCRouteConfig", "gateway.networking.k8s.io/v1", nullptr));
        field_deletionGraceDisplayLabel->setText(QCoreApplication::translate("GRPCRouteConfig", "Deletion grace period (s):", nullptr));
        field_deletionGraceDisplay->setPlaceholderText(QCoreApplication::translate("GRPCRouteConfig", "Server-managed", nullptr));
#if QT_CONFIG(tooltip)
        field_deletionGraceDisplay->setToolTip(QCoreApplication::translate("GRPCRouteConfig", "Set by Kubernetes when deleting a resource; not a CREATE field.", nullptr));
#endif // QT_CONFIG(tooltip)
        field_annotations->setTitle(QCoreApplication::translate("GRPCRouteConfig", "Annotations", nullptr));
        field_annotationsAdd->setText(QCoreApplication::translate("GRPCRouteConfig", "Add annotation", nullptr));
        field_annotationsEmpty->setText(QCoreApplication::translate("GRPCRouteConfig", "Include empty collection", nullptr));
        field_labels->setTitle(QCoreApplication::translate("GRPCRouteConfig", "Labels", nullptr));
        field_labelsAdd->setText(QCoreApplication::translate("GRPCRouteConfig", "Add label", nullptr));
        field_labelsEmpty->setText(QCoreApplication::translate("GRPCRouteConfig", "Include empty collection", nullptr));
        field_ownerReferences->setTitle(QCoreApplication::translate("GRPCRouteConfig", "Owner references", nullptr));
        field_ownerReferencesAdd->setText(QCoreApplication::translate("GRPCRouteConfig", "Add owner reference", nullptr));
        field_ownerReferencesEmpty->setText(QCoreApplication::translate("GRPCRouteConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(metaPage), QCoreApplication::translate("GRPCRouteConfig", "Metadata", nullptr));
        field_gatewayNameDisplayLabel->setText(QCoreApplication::translate("GRPCRouteConfig", "Gateway name:", nullptr));
        field_gatewayNameDisplay->setText(QCoreApplication::translate("GRPCRouteConfig", "platform-gateway", nullptr));
        field_gatewayNamespaceDisplayLabel->setText(QCoreApplication::translate("GRPCRouteConfig", "Gateway namespace:", nullptr));
        field_gatewayNamespaceDisplay->setText(QCoreApplication::translate("GRPCRouteConfig", "envoy-gateway-system", nullptr));
        field_gatewaySectionNameLabel->setText(QCoreApplication::translate("GRPCRouteConfig", "Listener section name (optional):", nullptr));
        field_gatewaySectionName->setPlaceholderText(QCoreApplication::translate("GRPCRouteConfig", "e.g. https or client listener", nullptr));
        field_spec_hostnames->setTitle(QCoreApplication::translate("GRPCRouteConfig", "Hostnames", nullptr));
        field_spec_hostnamesAdd->setText(QCoreApplication::translate("GRPCRouteConfig", "Add hostname", nullptr));
        field_spec_hostnamesEmpty->setText(QCoreApplication::translate("GRPCRouteConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section1Page), QCoreApplication::translate("GRPCRouteConfig", "Gateway", nullptr));
        field_spec_rules->setTitle(QCoreApplication::translate("GRPCRouteConfig", "HTTP rules", nullptr));
        field_spec_rulesAdd->setText(QCoreApplication::translate("GRPCRouteConfig", "Add rule", nullptr));
        field_spec_rulesEmpty->setText(QCoreApplication::translate("GRPCRouteConfig", "Include empty collection", nullptr));
        toolBox->setItemText(toolBox->indexOf(section2Page), QCoreApplication::translate("GRPCRouteConfig", "Rules", nullptr));
        (void)GRPCRouteConfig;
    } // retranslateUi

};

namespace Ui {
    class GRPCRouteConfig: public Ui_GRPCRouteConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GRPCROUTECONFIG_H
