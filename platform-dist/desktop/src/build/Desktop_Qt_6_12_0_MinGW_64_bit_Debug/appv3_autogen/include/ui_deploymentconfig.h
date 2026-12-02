/********************************************************************************
** Form generated from reading UI file 'deploymentconfig.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DEPLOYMENTCONFIG_H
#define UI_DEPLOYMENTCONFIG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QToolBox>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_deploymentconfig
{
public:
    QVBoxLayout *verticalLayout;
    QToolButton *hidePod;
    QWidget *deployWidget;
    QGridLayout *gridLayout;
    QToolBox *toolBox;
    QWidget *Metadata;
    QGridLayout *gridLayout_2;
    QLabel *label;
    QLineEdit *metaName;
    QLabel *label_3;
    QLineEdit *metaDeletionGrace;
    QLabel *label_43;
    QLineEdit *metaNamespace;
    QPushButton *BaddAnnotation;
    QPushButton *Baddlabel;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_2;
    QVBoxLayout *annVertical;
    QLabel *label_4;
    QVBoxLayout *labVertical;
    QFrame *line;
    QLabel *label_5;
    QLabel *label_6;
    QLineEdit *metaOwnerName;
    QLabel *label_7;
    QLineEdit *metaOwnerKind;
    QLabel *label_8;
    QLineEdit *metaOwnerUID;
    QLabel *label_10;
    QLineEdit *metaOwnerAPIver;
    QCheckBox *metaOwnerController;
    QCheckBox *metaOwnerBlockOwner;
    QWidget *Spec;
    QGridLayout *gridLayout_3;
    QComboBox *stratType;
    QLabel *label_13;
    QLabel *label_18;
    QLineEdit *specMinRdy;
    QLineEdit *specMaxUn;
    QLabel *label_9;
    QLineEdit *specProgDead;
    QScrollArea *scrollArea_2;
    QWidget *scrollAreaWidgetContents_2;
    QGridLayout *gridLayout_5;
    QVBoxLayout *selecVer;
    QLabel *label_12;
    QLineEdit *specMaxSurge;
    QLabel *label_14;
    QPushButton *BaddMatchLab;
    QLineEdit *specRepl;
    QLabel *label_15;
    QLabel *label_16;
    QLabel *label_17;
    QLabel *label_11;
    QPushButton *BaddMatchExp;
    QLineEdit *specRevision;
    QPushButton *BaddPod;

    void setupUi(QWidget *deploymentconfig)
    {
        if (deploymentconfig->objectName().isEmpty())
            deploymentconfig->setObjectName("deploymentconfig");
        deploymentconfig->resize(540, 517);
        deploymentconfig->setMinimumSize(QSize(0, 0));
        deploymentconfig->setMaximumSize(QSize(540, 520));
        verticalLayout = new QVBoxLayout(deploymentconfig);
        verticalLayout->setObjectName("verticalLayout");
        hidePod = new QToolButton(deploymentconfig);
        hidePod->setObjectName("hidePod");
        hidePod->setMinimumSize(QSize(518, 0));
        hidePod->setMaximumSize(QSize(540, 16777215));

        verticalLayout->addWidget(hidePod);

        deployWidget = new QWidget(deploymentconfig);
        deployWidget->setObjectName("deployWidget");
        gridLayout = new QGridLayout(deployWidget);
        gridLayout->setObjectName("gridLayout");
        toolBox = new QToolBox(deployWidget);
        toolBox->setObjectName("toolBox");
        Metadata = new QWidget();
        Metadata->setObjectName("Metadata");
        Metadata->setGeometry(QRect(0, 0, 504, 392));
        gridLayout_2 = new QGridLayout(Metadata);
        gridLayout_2->setObjectName("gridLayout_2");
        label = new QLabel(Metadata);
        label->setObjectName("label");
        label->setMaximumSize(QSize(16777215, 24));

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        metaName = new QLineEdit(Metadata);
        metaName->setObjectName("metaName");

        gridLayout_2->addWidget(metaName, 0, 1, 1, 1);

        label_3 = new QLabel(Metadata);
        label_3->setObjectName("label_3");
        label_3->setMaximumSize(QSize(16777215, 24));

        gridLayout_2->addWidget(label_3, 0, 2, 1, 1);

        metaDeletionGrace = new QLineEdit(Metadata);
        metaDeletionGrace->setObjectName("metaDeletionGrace");

        gridLayout_2->addWidget(metaDeletionGrace, 0, 3, 1, 1);

        label_43 = new QLabel(Metadata);
        label_43->setObjectName("label_43");

        gridLayout_2->addWidget(label_43, 1, 0, 1, 1);

        metaNamespace = new QLineEdit(Metadata);
        metaNamespace->setObjectName("metaNamespace");

        gridLayout_2->addWidget(metaNamespace, 1, 1, 1, 1);

        BaddAnnotation = new QPushButton(Metadata);
        BaddAnnotation->setObjectName("BaddAnnotation");

        gridLayout_2->addWidget(BaddAnnotation, 2, 1, 1, 1);

        Baddlabel = new QPushButton(Metadata);
        Baddlabel->setObjectName("Baddlabel");

        gridLayout_2->addWidget(Baddlabel, 2, 3, 1, 1);

        scrollArea = new QScrollArea(Metadata);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 484, 169));
        verticalLayout_3 = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout_3->setObjectName("verticalLayout_3");
        label_2 = new QLabel(scrollAreaWidgetContents);
        label_2->setObjectName("label_2");
        label_2->setMaximumSize(QSize(16777215, 11));
        label_2->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_3->addWidget(label_2);

        annVertical = new QVBoxLayout();
        annVertical->setObjectName("annVertical");

        verticalLayout_3->addLayout(annVertical);

        label_4 = new QLabel(scrollAreaWidgetContents);
        label_4->setObjectName("label_4");
        label_4->setMaximumSize(QSize(16777215, 11));
        label_4->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_3->addWidget(label_4);

        labVertical = new QVBoxLayout();
        labVertical->setObjectName("labVertical");

        verticalLayout_3->addLayout(labVertical);

        scrollArea->setWidget(scrollAreaWidgetContents);

        gridLayout_2->addWidget(scrollArea, 3, 0, 1, 4);

        line = new QFrame(Metadata);
        line->setObjectName("line");
        line->setFrameShape(QFrame::Shape::HLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);

        gridLayout_2->addWidget(line, 4, 0, 1, 4);

        label_5 = new QLabel(Metadata);
        label_5->setObjectName("label_5");
        label_5->setMaximumSize(QSize(16777215, 11));
        label_5->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout_2->addWidget(label_5, 5, 0, 1, 4);

        label_6 = new QLabel(Metadata);
        label_6->setObjectName("label_6");
        label_6->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        gridLayout_2->addWidget(label_6, 6, 0, 1, 1);

        metaOwnerName = new QLineEdit(Metadata);
        metaOwnerName->setObjectName("metaOwnerName");

        gridLayout_2->addWidget(metaOwnerName, 6, 1, 1, 1);

        label_7 = new QLabel(Metadata);
        label_7->setObjectName("label_7");
        label_7->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        gridLayout_2->addWidget(label_7, 6, 2, 1, 1);

        metaOwnerKind = new QLineEdit(Metadata);
        metaOwnerKind->setObjectName("metaOwnerKind");

        gridLayout_2->addWidget(metaOwnerKind, 6, 3, 1, 1);

        label_8 = new QLabel(Metadata);
        label_8->setObjectName("label_8");
        label_8->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        gridLayout_2->addWidget(label_8, 7, 0, 1, 1);

        metaOwnerUID = new QLineEdit(Metadata);
        metaOwnerUID->setObjectName("metaOwnerUID");

        gridLayout_2->addWidget(metaOwnerUID, 7, 1, 1, 1);

        label_10 = new QLabel(Metadata);
        label_10->setObjectName("label_10");
        label_10->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        gridLayout_2->addWidget(label_10, 7, 2, 1, 1);

        metaOwnerAPIver = new QLineEdit(Metadata);
        metaOwnerAPIver->setObjectName("metaOwnerAPIver");

        gridLayout_2->addWidget(metaOwnerAPIver, 7, 3, 1, 1);

        metaOwnerController = new QCheckBox(Metadata);
        metaOwnerController->setObjectName("metaOwnerController");

        gridLayout_2->addWidget(metaOwnerController, 8, 0, 1, 2);

        metaOwnerBlockOwner = new QCheckBox(Metadata);
        metaOwnerBlockOwner->setObjectName("metaOwnerBlockOwner");

        gridLayout_2->addWidget(metaOwnerBlockOwner, 8, 2, 1, 2);

        toolBox->addItem(Metadata, QString::fromUtf8("Metadata"));
        Spec = new QWidget();
        Spec->setObjectName("Spec");
        Spec->setGeometry(QRect(0, 0, 504, 392));
        gridLayout_3 = new QGridLayout(Spec);
        gridLayout_3->setObjectName("gridLayout_3");
        stratType = new QComboBox(Spec);
        stratType->addItem(QString());
        stratType->addItem(QString());
        stratType->setObjectName("stratType");

        gridLayout_3->addWidget(stratType, 6, 2, 1, 1);

        label_13 = new QLabel(Spec);
        label_13->setObjectName("label_13");

        gridLayout_3->addWidget(label_13, 1, 3, 1, 1);

        label_18 = new QLabel(Spec);
        label_18->setObjectName("label_18");

        gridLayout_3->addWidget(label_18, 7, 0, 1, 1);

        specMinRdy = new QLineEdit(Spec);
        specMinRdy->setObjectName("specMinRdy");

        gridLayout_3->addWidget(specMinRdy, 0, 2, 1, 1);

        specMaxUn = new QLineEdit(Spec);
        specMaxUn->setObjectName("specMaxUn");

        gridLayout_3->addWidget(specMaxUn, 7, 2, 1, 1);

        label_9 = new QLabel(Spec);
        label_9->setObjectName("label_9");

        gridLayout_3->addWidget(label_9, 0, 0, 1, 1);

        specProgDead = new QLineEdit(Spec);
        specProgDead->setObjectName("specProgDead");

        gridLayout_3->addWidget(specProgDead, 0, 5, 1, 1);

        scrollArea_2 = new QScrollArea(Spec);
        scrollArea_2->setObjectName("scrollArea_2");
        scrollArea_2->setWidgetResizable(true);
        scrollAreaWidgetContents_2 = new QWidget();
        scrollAreaWidgetContents_2->setObjectName("scrollAreaWidgetContents_2");
        scrollAreaWidgetContents_2->setGeometry(QRect(0, 0, 484, 148));
        gridLayout_5 = new QGridLayout(scrollAreaWidgetContents_2);
        gridLayout_5->setObjectName("gridLayout_5");
        selecVer = new QVBoxLayout();
        selecVer->setObjectName("selecVer");

        gridLayout_5->addLayout(selecVer, 0, 0, 1, 1);

        scrollArea_2->setWidget(scrollAreaWidgetContents_2);

        gridLayout_3->addWidget(scrollArea_2, 4, 0, 1, 6);

        label_12 = new QLabel(Spec);
        label_12->setObjectName("label_12");

        gridLayout_3->addWidget(label_12, 1, 0, 1, 1);

        specMaxSurge = new QLineEdit(Spec);
        specMaxSurge->setObjectName("specMaxSurge");

        gridLayout_3->addWidget(specMaxSurge, 6, 5, 1, 1);

        label_14 = new QLabel(Spec);
        label_14->setObjectName("label_14");
        label_14->setMaximumSize(QSize(16777215, 24));
        label_14->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout_3->addWidget(label_14, 2, 0, 1, 6);

        BaddMatchLab = new QPushButton(Spec);
        BaddMatchLab->setObjectName("BaddMatchLab");

        gridLayout_3->addWidget(BaddMatchLab, 3, 5, 1, 1);

        specRepl = new QLineEdit(Spec);
        specRepl->setObjectName("specRepl");

        gridLayout_3->addWidget(specRepl, 1, 2, 1, 1);

        label_15 = new QLabel(Spec);
        label_15->setObjectName("label_15");
        label_15->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout_3->addWidget(label_15, 5, 0, 1, 6);

        label_16 = new QLabel(Spec);
        label_16->setObjectName("label_16");

        gridLayout_3->addWidget(label_16, 6, 0, 1, 1);

        label_17 = new QLabel(Spec);
        label_17->setObjectName("label_17");

        gridLayout_3->addWidget(label_17, 6, 3, 1, 1);

        label_11 = new QLabel(Spec);
        label_11->setObjectName("label_11");

        gridLayout_3->addWidget(label_11, 0, 3, 1, 1);

        BaddMatchExp = new QPushButton(Spec);
        BaddMatchExp->setObjectName("BaddMatchExp");

        gridLayout_3->addWidget(BaddMatchExp, 3, 3, 1, 1);

        specRevision = new QLineEdit(Spec);
        specRevision->setObjectName("specRevision");

        gridLayout_3->addWidget(specRevision, 1, 5, 1, 1);

        BaddPod = new QPushButton(Spec);
        BaddPod->setObjectName("BaddPod");

        gridLayout_3->addWidget(BaddPod, 8, 0, 1, 6);

        toolBox->addItem(Spec, QString::fromUtf8("Spec"));

        gridLayout->addWidget(toolBox, 0, 0, 1, 1);


        verticalLayout->addWidget(deployWidget);


        retranslateUi(deploymentconfig);

        toolBox->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(deploymentconfig);
    } // setupUi

    void retranslateUi(QWidget *deploymentconfig)
    {
        deploymentconfig->setWindowTitle(QCoreApplication::translate("deploymentconfig", "Form", nullptr));
        hidePod->setText(QCoreApplication::translate("deploymentconfig", "Deployment", nullptr));
        label->setText(QCoreApplication::translate("deploymentconfig", "Name:", nullptr));
        label_3->setText(QCoreApplication::translate("deploymentconfig", "Deletion grace period (s):", nullptr));
        label_43->setText(QCoreApplication::translate("deploymentconfig", "Namespace:", nullptr));
        BaddAnnotation->setText(QCoreApplication::translate("deploymentconfig", "Add annotation", nullptr));
        Baddlabel->setText(QCoreApplication::translate("deploymentconfig", "Add label", nullptr));
        label_2->setText(QCoreApplication::translate("deploymentconfig", "Annotations:", nullptr));
        label_4->setText(QCoreApplication::translate("deploymentconfig", "Labels:", nullptr));
        label_5->setText(QCoreApplication::translate("deploymentconfig", "Owner reference:", nullptr));
        label_6->setText(QCoreApplication::translate("deploymentconfig", "Name:", nullptr));
        label_7->setText(QCoreApplication::translate("deploymentconfig", "Kind:", nullptr));
        label_8->setText(QCoreApplication::translate("deploymentconfig", "UID:", nullptr));
        label_10->setText(QCoreApplication::translate("deploymentconfig", "APIVersion:", nullptr));
        metaOwnerController->setText(QCoreApplication::translate("deploymentconfig", "controller", nullptr));
        metaOwnerBlockOwner->setText(QCoreApplication::translate("deploymentconfig", "Block owner deletion", nullptr));
        toolBox->setItemText(toolBox->indexOf(Metadata), QCoreApplication::translate("deploymentconfig", "Metadata", nullptr));
        stratType->setItemText(0, QCoreApplication::translate("deploymentconfig", "Recreate", nullptr));
        stratType->setItemText(1, QCoreApplication::translate("deploymentconfig", "RollingUpdate", nullptr));

        label_13->setText(QCoreApplication::translate("deploymentconfig", "Revision history limit", nullptr));
        label_18->setText(QCoreApplication::translate("deploymentconfig", "Max unavailable:", nullptr));
        label_9->setText(QCoreApplication::translate("deploymentconfig", "Min ready (s):", nullptr));
        label_12->setText(QCoreApplication::translate("deploymentconfig", "Replicas:", nullptr));
        label_14->setText(QCoreApplication::translate("deploymentconfig", "Selector", nullptr));
        BaddMatchLab->setText(QCoreApplication::translate("deploymentconfig", "Add match label", nullptr));
        label_15->setText(QCoreApplication::translate("deploymentconfig", "Strategy", nullptr));
        label_16->setText(QCoreApplication::translate("deploymentconfig", "Type:", nullptr));
        label_17->setText(QCoreApplication::translate("deploymentconfig", "Max surge:", nullptr));
        label_11->setText(QCoreApplication::translate("deploymentconfig", "Progress deadline (s):", nullptr));
        BaddMatchExp->setText(QCoreApplication::translate("deploymentconfig", "Add match expression", nullptr));
        BaddPod->setText(QCoreApplication::translate("deploymentconfig", "Add Pod", nullptr));
        toolBox->setItemText(toolBox->indexOf(Spec), QCoreApplication::translate("deploymentconfig", "Spec", nullptr));
    } // retranslateUi

};

namespace Ui {
    class deploymentconfig: public Ui_deploymentconfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DEPLOYMENTCONFIG_H
