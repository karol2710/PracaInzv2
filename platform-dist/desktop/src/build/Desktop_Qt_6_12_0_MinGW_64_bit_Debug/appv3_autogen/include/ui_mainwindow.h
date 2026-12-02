/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionLog_Out;
    QAction *actionSettings;
    QAction *actionExit;
    QAction *actionKubernetes_API;
    QAction *actionRefresh;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QTabWidget *adminManage;
    QWidget *clientCreation;
    QGroupBox *clientBasic;
    QLabel *label_5;
    QLabel *label_4;
    QLabel *label_3;
    QLineEdit *email;
    QLabel *label_15;
    QLineEdit *tel1;
    QLineEdit *tel2;
    QLineEdit *tel3;
    QLabel *label_6;
    QLineEdit *businessNumber;
    QLabel *label;
    QLineEdit *clientName;
    QLineEdit *Mpostal;
    QLabel *label_21;
    QLabel *label_20;
    QLabel *label_14;
    QLabel *label_19;
    QLineEdit *Papartment;
    QLabel *label_9;
    QLineEdit *Pstreet;
    QLabel *label_12;
    QLabel *label_8;
    QLabel *label_2;
    QLineEdit *Mbuilding;
    QLineEdit *Mstreet;
    QLabel *label_13;
    QLineEdit *Mcity;
    QLabel *label_17;
    QLineEdit *Mname;
    QLineEdit *Mapartment;
    QLineEdit *Ppostal;
    QLineEdit *Pcity;
    QLineEdit *Pbuilding;
    QLabel *label_16;
    QLabel *label_10;
    QLabel *label_7;
    QLineEdit *Mcountry;
    QLineEdit *Pcountry;
    QLabel *label_11;
    QLabel *label_18;
    QGroupBox *groupBox;
    QLabel *label_22;
    QLineEdit *namespace_2;
    QLabel *label_23;
    QLabel *label_24;
    QLineEdit *CPULimit;
    QLineEdit *memoryLimit;
    QLabel *label_25;
    QLabel *label_26;
    QLineEdit *PVLimit;
    QLineEdit *storageLimit;
    QLabel *label_35;
    QLineEdit *namespace_3;
    QLabel *label_28;
    QLineEdit *rateLimit;
    QLabel *creationSuccess;
    QPushButton *createClient;
    QGroupBox *groupBox_2;
    QLabel *label_37;
    QLineEdit *helmRepoAddress;
    QLineEdit *helmRepoVer;
    QLineEdit *helmRepoName;
    QLabel *label_36;
    QLabel *label_34;
    QCheckBox *helmCheck;
    QCheckBox *HcommandVal;
    QCheckBox *HYAMLval;
    QFrame *frame;
    QGridLayout *gridLayout_2;
    QLineEdit *YAMLURL;
    QLineEdit *YAMLfilepath;
    QLabel *label_39;
    QLabel *label_38;
    QPushButton *browseYAMLfile;
    QScrollArea *HkeyvaluesArea;
    QWidget *scrollAreaWidgetContents_2;
    QVBoxLayout *verticalLayout;
    QVBoxLayout *verticalLayoutValues;
    QPushButton *BaddkeyvaluesHelm;
    QScrollArea *scrollArea_2;
    QWidget *scrollAreaWidgetContents_3;
    QGridLayout *gridLayout_5;
    QGridLayout *scannedGrid;
    QWidget *resourceCreation;
    QGridLayout *gridLayout_3;
    QPushButton *BrefreshNamespaces;
    QPushButton *BaddResource;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QGridLayout *gridLayout;
    QGridLayout *deployGrid;
    QPushButton *Bdeploy;
    QLabel *label_29;
    QComboBox *choseRes;
    QLabel *label_27;
    QComboBox *namespacesCombo;
    QWidget *tab;
    QVBoxLayout *clientManagementLayout;
    QHBoxLayout *clientManagementToolbar;
    QLabel *label_47;
    QComboBox *clientsManageCombo;
    QPushButton *BreloadCMan;
    QPushButton *BeditClientInfo;
    QSpacerItem *clientManagementSpacer;
    QPushButton *BdeleteClient;
    QGridLayout *clientResGrid;
    QTreeWidget *clientResourcesTree;
    QLabel *clientManagementStatus;
    QWidget *userManagement;
    QScrollArea *scrollArea_3;
    QWidget *scrollAreaWidgetContents_4;
    QGridLayout *gridLayout_6;
    QGridLayout *adminGrid;
    QLabel *label_30;
    QWidget *widget;
    QLabel *label_31;
    QLabel *label_33;
    QLabel *label_40;
    QLabel *label_41;
    QPushButton *BadminCreate;
    QLineEdit *adminLogin;
    QLineEdit *adminPassword;
    QLineEdit *adminPasswordCOnf;
    QWidget *widget_2;
    QLabel *label_42;
    QComboBox *adminListDelete;
    QPushButton *BadminDelete;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *modAdminGrid;
    QLabel *label_43;
    QComboBox *adminListMod;
    QMenuBar *menubar;
    QMenu *menuUser;
    QMenu *menuhelp;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1333, 693);
        MainWindow->setMinimumSize(QSize(0, 0));
        actionLog_Out = new QAction(MainWindow);
        actionLog_Out->setObjectName("actionLog_Out");
        actionSettings = new QAction(MainWindow);
        actionSettings->setObjectName("actionSettings");
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName("actionExit");
        actionKubernetes_API = new QAction(MainWindow);
        actionKubernetes_API->setObjectName("actionKubernetes_API");
        actionRefresh = new QAction(MainWindow);
        actionRefresh->setObjectName("actionRefresh");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        adminManage = new QTabWidget(centralwidget);
        adminManage->setObjectName("adminManage");
        adminManage->setMinimumSize(QSize(0, 0));
        clientCreation = new QWidget();
        clientCreation->setObjectName("clientCreation");
        clientCreation->setMinimumSize(QSize(740, 600));
        clientBasic = new QGroupBox(clientCreation);
        clientBasic->setObjectName("clientBasic");
        clientBasic->setEnabled(true);
        clientBasic->setGeometry(QRect(10, 10, 720, 380));
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(clientBasic->sizePolicy().hasHeightForWidth());
        clientBasic->setSizePolicy(sizePolicy);
        clientBasic->setMinimumSize(QSize(720, 380));
        clientBasic->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignTop);
        clientBasic->setCheckable(false);
        label_5 = new QLabel(clientBasic);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(370, 90, 61, 24));
        QFont font;
        font.setPointSize(11);
        label_5->setFont(font);
        label_4 = new QLabel(clientBasic);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(370, 60, 61, 24));
        label_4->setFont(font);
        label_3 = new QLabel(clientBasic);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(370, 30, 61, 24));
        label_3->setFont(font);
        email = new QLineEdit(clientBasic);
        email->setObjectName("email");
        email->setGeometry(QRect(120, 90, 221, 24));
        label_15 = new QLabel(clientBasic);
        label_15->setObjectName("label_15");
        label_15->setGeometry(QRect(20, 60, 181, 24));
        label_15->setFont(font);
        tel1 = new QLineEdit(clientBasic);
        tel1->setObjectName("tel1");
        tel1->setGeometry(QRect(440, 30, 261, 24));
        tel2 = new QLineEdit(clientBasic);
        tel2->setObjectName("tel2");
        tel2->setGeometry(QRect(440, 60, 261, 24));
        tel3 = new QLineEdit(clientBasic);
        tel3->setObjectName("tel3");
        tel3->setGeometry(QRect(440, 90, 261, 24));
        label_6 = new QLabel(clientBasic);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(20, 90, 101, 24));
        label_6->setFont(font);
        businessNumber = new QLineEdit(clientBasic);
        businessNumber->setObjectName("businessNumber");
        businessNumber->setGeometry(QRect(200, 60, 141, 24));
        label = new QLabel(clientBasic);
        label->setObjectName("label");
        label->setGeometry(QRect(20, 30, 91, 24));
        label->setFont(font);
        clientName = new QLineEdit(clientBasic);
        clientName->setObjectName("clientName");
        clientName->setGeometry(QRect(110, 30, 231, 24));
        Mpostal = new QLineEdit(clientBasic);
        Mpostal->setObjectName("Mpostal");
        Mpostal->setGeometry(QRect(480, 340, 191, 24));
        label_21 = new QLabel(clientBasic);
        label_21->setObjectName("label_21");
        label_21->setGeometry(QRect(40, 280, 141, 24));
        label_21->setFont(font);
        label_20 = new QLabel(clientBasic);
        label_20->setObjectName("label_20");
        label_20->setGeometry(QRect(40, 160, 61, 24));
        label_20->setFont(font);
        label_14 = new QLabel(clientBasic);
        label_14->setObjectName("label_14");
        label_14->setGeometry(QRect(40, 220, 51, 24));
        label_14->setFont(font);
        label_19 = new QLabel(clientBasic);
        label_19->setObjectName("label_19");
        label_19->setGeometry(QRect(40, 250, 121, 24));
        label_19->setFont(font);
        Papartment = new QLineEdit(clientBasic);
        Papartment->setObjectName("Papartment");
        Papartment->setGeometry(QRect(180, 280, 141, 24));
        label_9 = new QLabel(clientBasic);
        label_9->setObjectName("label_9");
        label_9->setGeometry(QRect(390, 250, 51, 24));
        label_9->setFont(font);
        Pstreet = new QLineEdit(clientBasic);
        Pstreet->setObjectName("Pstreet");
        Pstreet->setGeometry(QRect(90, 220, 231, 24));
        label_12 = new QLabel(clientBasic);
        label_12->setObjectName("label_12");
        label_12->setGeometry(QRect(390, 160, 101, 24));
        label_12->setFont(font);
        label_8 = new QLabel(clientBasic);
        label_8->setObjectName("label_8");
        label_8->setGeometry(QRect(390, 220, 31, 24));
        label_8->setFont(font);
        label_2 = new QLabel(clientBasic);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(370, 130, 121, 24));
        label_2->setFont(font);
        Mbuilding = new QLineEdit(clientBasic);
        Mbuilding->setObjectName("Mbuilding");
        Mbuilding->setGeometry(QRect(510, 280, 161, 24));
        Mstreet = new QLineEdit(clientBasic);
        Mstreet->setObjectName("Mstreet");
        Mstreet->setGeometry(QRect(440, 250, 231, 24));
        label_13 = new QLabel(clientBasic);
        label_13->setObjectName("label_13");
        label_13->setGeometry(QRect(390, 340, 81, 24));
        label_13->setFont(font);
        Mcity = new QLineEdit(clientBasic);
        Mcity->setObjectName("Mcity");
        Mcity->setGeometry(QRect(420, 220, 251, 24));
        label_17 = new QLabel(clientBasic);
        label_17->setObjectName("label_17");
        label_17->setGeometry(QRect(20, 130, 121, 24));
        label_17->setFont(font);
        Mname = new QLineEdit(clientBasic);
        Mname->setObjectName("Mname");
        Mname->setGeometry(QRect(490, 160, 181, 24));
        Mapartment = new QLineEdit(clientBasic);
        Mapartment->setObjectName("Mapartment");
        Mapartment->setGeometry(QRect(530, 310, 141, 24));
        Ppostal = new QLineEdit(clientBasic);
        Ppostal->setObjectName("Ppostal");
        Ppostal->setGeometry(QRect(130, 310, 191, 24));
        Pcity = new QLineEdit(clientBasic);
        Pcity->setObjectName("Pcity");
        Pcity->setGeometry(QRect(70, 190, 251, 24));
        Pbuilding = new QLineEdit(clientBasic);
        Pbuilding->setObjectName("Pbuilding");
        Pbuilding->setGeometry(QRect(160, 250, 161, 24));
        label_16 = new QLabel(clientBasic);
        label_16->setObjectName("label_16");
        label_16->setGeometry(QRect(40, 190, 31, 24));
        label_16->setFont(font);
        label_10 = new QLabel(clientBasic);
        label_10->setObjectName("label_10");
        label_10->setGeometry(QRect(390, 280, 121, 24));
        label_10->setFont(font);
        label_7 = new QLabel(clientBasic);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(390, 190, 61, 24));
        label_7->setFont(font);
        Mcountry = new QLineEdit(clientBasic);
        Mcountry->setObjectName("Mcountry");
        Mcountry->setGeometry(QRect(450, 190, 221, 24));
        Pcountry = new QLineEdit(clientBasic);
        Pcountry->setObjectName("Pcountry");
        Pcountry->setGeometry(QRect(100, 160, 221, 24));
        label_11 = new QLabel(clientBasic);
        label_11->setObjectName("label_11");
        label_11->setGeometry(QRect(390, 310, 141, 24));
        label_11->setFont(font);
        label_18 = new QLabel(clientBasic);
        label_18->setObjectName("label_18");
        label_18->setGeometry(QRect(40, 310, 81, 24));
        label_18->setFont(font);
        groupBox = new QGroupBox(clientCreation);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(10, 400, 720, 121));
        sizePolicy.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy);
        groupBox->setMinimumSize(QSize(720, 100));
        groupBox->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignTop);
        label_22 = new QLabel(groupBox);
        label_22->setObjectName("label_22");
        label_22->setGeometry(QRect(10, 30, 81, 20));
        label_22->setFont(font);
        namespace_2 = new QLineEdit(groupBox);
        namespace_2->setObjectName("namespace_2");
        namespace_2->setGeometry(QRect(100, 30, 181, 24));
        label_23 = new QLabel(groupBox);
        label_23->setObjectName("label_23");
        label_23->setGeometry(QRect(530, 30, 115, 20));
        label_23->setFont(font);
        label_24 = new QLabel(groupBox);
        label_24->setObjectName("label_24");
        label_24->setGeometry(QRect(292, 31, 132, 20));
        label_24->setFont(font);
        CPULimit = new QLineEdit(groupBox);
        CPULimit->setObjectName("CPULimit");
        CPULimit->setGeometry(QRect(650, 30, 51, 24));
        memoryLimit = new QLineEdit(groupBox);
        memoryLimit->setObjectName("memoryLimit");
        memoryLimit->setGeometry(QRect(430, 30, 91, 24));
        label_25 = new QLabel(groupBox);
        label_25->setObjectName("label_25");
        label_25->setGeometry(QRect(10, 60, 191, 20));
        label_25->setFont(font);
        label_26 = new QLabel(groupBox);
        label_26->setObjectName("label_26");
        label_26->setGeometry(QRect(360, 60, 131, 20));
        label_26->setFont(font);
        PVLimit = new QLineEdit(groupBox);
        PVLimit->setObjectName("PVLimit");
        PVLimit->setGeometry(QRect(210, 60, 141, 24));
        storageLimit = new QLineEdit(groupBox);
        storageLimit->setObjectName("storageLimit");
        storageLimit->setGeometry(QRect(490, 60, 211, 24));
        label_35 = new QLabel(groupBox);
        label_35->setObjectName("label_35");
        label_35->setGeometry(QRect(10, 90, 101, 20));
        label_35->setFont(font);
        namespace_3 = new QLineEdit(groupBox);
        namespace_3->setObjectName("namespace_3");
        namespace_3->setGeometry(QRect(120, 90, 231, 24));
        label_28 = new QLabel(groupBox);
        label_28->setObjectName("label_28");
        label_28->setGeometry(QRect(360, 90, 121, 20));
        label_28->setFont(font);
        rateLimit = new QLineEdit(groupBox);
        rateLimit->setObjectName("rateLimit");
        rateLimit->setGeometry(QRect(480, 90, 221, 24));
        creationSuccess = new QLabel(clientCreation);
        creationSuccess->setObjectName("creationSuccess");
        creationSuccess->setEnabled(true);
        creationSuccess->setGeometry(QRect(70, 530, 130, 20));
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(creationSuccess->sizePolicy().hasHeightForWidth());
        creationSuccess->setSizePolicy(sizePolicy1);
        creationSuccess->setMaximumSize(QSize(130, 24));
        QPalette palette;
        QBrush brush(QColor(0, 170, 0, 255));
        brush.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::WindowText, brush);
        QBrush brush1(QColor(255, 255, 255, 255));
        brush1.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Button, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Light, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Midlight, brush1);
        QBrush brush2(QColor(127, 127, 127, 255));
        brush2.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Dark, brush2);
        QBrush brush3(QColor(170, 170, 170, 255));
        brush3.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Mid, brush3);
        QBrush brush4(QColor(0, 0, 0, 255));
        brush4.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Text, brush4);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::BrightText, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::ButtonText, brush4);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Base, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Window, brush1);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Shadow, brush4);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::AlternateBase, brush1);
        QBrush brush5(QColor(255, 255, 220, 255));
        brush5.setStyle(Qt::BrushStyle::SolidPattern);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::ToolTipBase, brush5);
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::ToolTipText, brush4);
        QBrush brush6(QColor(0, 0, 0, 127));
        brush6.setStyle(Qt::BrushStyle::SolidPattern);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::PlaceholderText, brush6);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette.setBrush(QPalette::ColorGroup::Active, QPalette::ColorRole::Accent, brush1);
#endif
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::WindowText, brush);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Button, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Light, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Midlight, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Dark, brush2);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Mid, brush3);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Text, brush4);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::BrightText, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::ButtonText, brush4);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Base, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Window, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Shadow, brush4);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::AlternateBase, brush1);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::ToolTipBase, brush5);
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::ToolTipText, brush4);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::PlaceholderText, brush6);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette.setBrush(QPalette::ColorGroup::Inactive, QPalette::ColorRole::Accent, brush1);
#endif
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::WindowText, brush2);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Button, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Light, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Midlight, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Dark, brush2);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Mid, brush3);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Text, brush2);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::BrightText, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::ButtonText, brush2);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Base, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Window, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Shadow, brush4);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::AlternateBase, brush1);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::ToolTipBase, brush5);
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::ToolTipText, brush4);
        QBrush brush7(QColor(127, 127, 127, 127));
        brush7.setStyle(Qt::BrushStyle::SolidPattern);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::PlaceholderText, brush7);
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        palette.setBrush(QPalette::ColorGroup::Disabled, QPalette::ColorRole::Accent, brush1);
#endif
        creationSuccess->setPalette(palette);
        QFont font1;
        font1.setPointSize(11);
        font1.setItalic(false);
        creationSuccess->setFont(font1);
        creationSuccess->setAlignment(Qt::AlignmentFlag::AlignCenter);
        createClient = new QPushButton(clientCreation);
        createClient->setObjectName("createClient");
        createClient->setGeometry(QRect(10, 530, 50, 24));
        createClient->setMaximumSize(QSize(50, 24));
        groupBox_2 = new QGroupBox(clientCreation);
        groupBox_2->setObjectName("groupBox_2");
        groupBox_2->setGeometry(QRect(740, 10, 561, 581));
        label_37 = new QLabel(groupBox_2);
        label_37->setObjectName("label_37");
        label_37->setGeometry(QRect(10, 110, 171, 24));
        label_37->setFont(font);
        helmRepoAddress = new QLineEdit(groupBox_2);
        helmRepoAddress->setObjectName("helmRepoAddress");
        helmRepoAddress->setGeometry(QRect(180, 50, 361, 24));
        helmRepoVer = new QLineEdit(groupBox_2);
        helmRepoVer->setObjectName("helmRepoVer");
        helmRepoVer->setGeometry(QRect(180, 110, 361, 24));
        helmRepoName = new QLineEdit(groupBox_2);
        helmRepoName->setObjectName("helmRepoName");
        helmRepoName->setGeometry(QRect(170, 80, 371, 24));
        label_36 = new QLabel(groupBox_2);
        label_36->setObjectName("label_36");
        label_36->setGeometry(QRect(10, 80, 151, 24));
        label_36->setFont(font);
        label_34 = new QLabel(groupBox_2);
        label_34->setObjectName("label_34");
        label_34->setGeometry(QRect(10, 50, 171, 24));
        label_34->setFont(font);
        helmCheck = new QCheckBox(groupBox_2);
        helmCheck->setObjectName("helmCheck");
        helmCheck->setGeometry(QRect(10, 30, 141, 21));
        helmCheck->setFont(font);
        HcommandVal = new QCheckBox(groupBox_2);
        HcommandVal->setObjectName("HcommandVal");
        HcommandVal->setGeometry(QRect(10, 320, 141, 21));
        HcommandVal->setFont(font);
        HYAMLval = new QCheckBox(groupBox_2);
        HYAMLval->setObjectName("HYAMLval");
        HYAMLval->setGeometry(QRect(160, 320, 111, 21));
        HYAMLval->setFont(font);
        frame = new QFrame(groupBox_2);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(10, 350, 541, 221));
        frame->setFrameShape(QFrame::Shape::NoFrame);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        gridLayout_2 = new QGridLayout(frame);
        gridLayout_2->setObjectName("gridLayout_2");
        YAMLURL = new QLineEdit(frame);
        YAMLURL->setObjectName("YAMLURL");

        gridLayout_2->addWidget(YAMLURL, 2, 1, 1, 1);

        YAMLfilepath = new QLineEdit(frame);
        YAMLfilepath->setObjectName("YAMLfilepath");

        gridLayout_2->addWidget(YAMLfilepath, 0, 1, 1, 1);

        label_39 = new QLabel(frame);
        label_39->setObjectName("label_39");
        label_39->setFont(font);

        gridLayout_2->addWidget(label_39, 0, 0, 1, 1);

        label_38 = new QLabel(frame);
        label_38->setObjectName("label_38");
        label_38->setFont(font);

        gridLayout_2->addWidget(label_38, 2, 0, 1, 1);

        browseYAMLfile = new QPushButton(frame);
        browseYAMLfile->setObjectName("browseYAMLfile");

        gridLayout_2->addWidget(browseYAMLfile, 0, 2, 1, 1);

        HkeyvaluesArea = new QScrollArea(frame);
        HkeyvaluesArea->setObjectName("HkeyvaluesArea");
        HkeyvaluesArea->setMinimumSize(QSize(331, 70));
        HkeyvaluesArea->setWidgetResizable(true);
        scrollAreaWidgetContents_2 = new QWidget();
        scrollAreaWidgetContents_2->setObjectName("scrollAreaWidgetContents_2");
        scrollAreaWidgetContents_2->setGeometry(QRect(0, 0, 521, 141));
        verticalLayout = new QVBoxLayout(scrollAreaWidgetContents_2);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayoutValues = new QVBoxLayout();
        verticalLayoutValues->setObjectName("verticalLayoutValues");
        BaddkeyvaluesHelm = new QPushButton(scrollAreaWidgetContents_2);
        BaddkeyvaluesHelm->setObjectName("BaddkeyvaluesHelm");
        BaddkeyvaluesHelm->setMaximumSize(QSize(70, 16777215));

        verticalLayoutValues->addWidget(BaddkeyvaluesHelm);


        verticalLayout->addLayout(verticalLayoutValues);

        HkeyvaluesArea->setWidget(scrollAreaWidgetContents_2);

        gridLayout_2->addWidget(HkeyvaluesArea, 3, 0, 1, 3);

        scrollArea_2 = new QScrollArea(groupBox_2);
        scrollArea_2->setObjectName("scrollArea_2");
        scrollArea_2->setGeometry(QRect(10, 140, 531, 171));
        scrollArea_2->setWidgetResizable(true);
        scrollAreaWidgetContents_3 = new QWidget();
        scrollAreaWidgetContents_3->setObjectName("scrollAreaWidgetContents_3");
        scrollAreaWidgetContents_3->setGeometry(QRect(0, 0, 529, 169));
        gridLayout_5 = new QGridLayout(scrollAreaWidgetContents_3);
        gridLayout_5->setObjectName("gridLayout_5");
        scannedGrid = new QGridLayout();
        scannedGrid->setObjectName("scannedGrid");

        gridLayout_5->addLayout(scannedGrid, 0, 0, 1, 1);

        scrollArea_2->setWidget(scrollAreaWidgetContents_3);
        adminManage->addTab(clientCreation, QString());
        resourceCreation = new QWidget();
        resourceCreation->setObjectName("resourceCreation");
        gridLayout_3 = new QGridLayout(resourceCreation);
        gridLayout_3->setObjectName("gridLayout_3");
        BrefreshNamespaces = new QPushButton(resourceCreation);
        BrefreshNamespaces->setObjectName("BrefreshNamespaces");

        gridLayout_3->addWidget(BrefreshNamespaces, 0, 6, 1, 1);

        BaddResource = new QPushButton(resourceCreation);
        BaddResource->setObjectName("BaddResource");
        BaddResource->setMaximumSize(QSize(50, 16777215));

        gridLayout_3->addWidget(BaddResource, 0, 2, 1, 1);

        scrollArea = new QScrollArea(resourceCreation);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setMinimumSize(QSize(1290, 0));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 1291, 552));
        gridLayout = new QGridLayout(scrollAreaWidgetContents);
        gridLayout->setObjectName("gridLayout");
        deployGrid = new QGridLayout();
        deployGrid->setObjectName("deployGrid");

        gridLayout->addLayout(deployGrid, 0, 0, 1, 1);

        scrollArea->setWidget(scrollAreaWidgetContents);

        gridLayout_3->addWidget(scrollArea, 1, 0, 1, 7);

        Bdeploy = new QPushButton(resourceCreation);
        Bdeploy->setObjectName("Bdeploy");
        Bdeploy->setMaximumSize(QSize(100, 16777215));

        gridLayout_3->addWidget(Bdeploy, 0, 5, 1, 1);

        label_29 = new QLabel(resourceCreation);
        label_29->setObjectName("label_29");
        label_29->setMaximumSize(QSize(125, 16777215));
        label_29->setFont(font);

        gridLayout_3->addWidget(label_29, 0, 3, 1, 1);

        choseRes = new QComboBox(resourceCreation);
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->addItem(QString());
        choseRes->setObjectName("choseRes");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Preferred);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(choseRes->sizePolicy().hasHeightForWidth());
        choseRes->setSizePolicy(sizePolicy2);
        choseRes->setMaximumSize(QSize(240, 16777215));
        choseRes->setSizeAdjustPolicy(QComboBox::SizeAdjustPolicy::AdjustToContents);

        gridLayout_3->addWidget(choseRes, 0, 1, 1, 1);

        label_27 = new QLabel(resourceCreation);
        label_27->setObjectName("label_27");
        label_27->setMaximumSize(QSize(120, 16777215));
        label_27->setFont(font);

        gridLayout_3->addWidget(label_27, 0, 0, 1, 1);

        namespacesCombo = new QComboBox(resourceCreation);
        namespacesCombo->setObjectName("namespacesCombo");
        namespacesCombo->setMaximumSize(QSize(200, 16777215));

        gridLayout_3->addWidget(namespacesCombo, 0, 4, 1, 1);

        adminManage->addTab(resourceCreation, QString());
        tab = new QWidget();
        tab->setObjectName("tab");
        clientManagementLayout = new QVBoxLayout(tab);
        clientManagementLayout->setObjectName("clientManagementLayout");
        clientManagementToolbar = new QHBoxLayout();
        clientManagementToolbar->setObjectName("clientManagementToolbar");
        label_47 = new QLabel(tab);
        label_47->setObjectName("label_47");

        clientManagementToolbar->addWidget(label_47);

        clientsManageCombo = new QComboBox(tab);
        clientsManageCombo->setObjectName("clientsManageCombo");
        clientsManageCombo->setMinimumSize(QSize(250, 0));

        clientManagementToolbar->addWidget(clientsManageCombo);

        BreloadCMan = new QPushButton(tab);
        BreloadCMan->setObjectName("BreloadCMan");

        clientManagementToolbar->addWidget(BreloadCMan);

        BeditClientInfo = new QPushButton(tab);
        BeditClientInfo->setObjectName("BeditClientInfo");

        clientManagementToolbar->addWidget(BeditClientInfo);

        clientManagementSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        clientManagementToolbar->addItem(clientManagementSpacer);

        BdeleteClient = new QPushButton(tab);
        BdeleteClient->setObjectName("BdeleteClient");
        BdeleteClient->setEnabled(false);

        clientManagementToolbar->addWidget(BdeleteClient);


        clientManagementLayout->addLayout(clientManagementToolbar);

        clientResGrid = new QGridLayout();
        clientResGrid->setObjectName("clientResGrid");
        clientResourcesTree = new QTreeWidget(tab);
        clientResourcesTree->setObjectName("clientResourcesTree");
        clientResourcesTree->setAlternatingRowColors(true);

        clientResGrid->addWidget(clientResourcesTree, 0, 0, 1, 1);

        clientManagementStatus = new QLabel(tab);
        clientManagementStatus->setObjectName("clientManagementStatus");
        clientManagementStatus->setWordWrap(true);

        clientResGrid->addWidget(clientManagementStatus, 1, 0, 1, 1);


        clientManagementLayout->addLayout(clientResGrid);

        adminManage->addTab(tab, QString());
        userManagement = new QWidget();
        userManagement->setObjectName("userManagement");
        scrollArea_3 = new QScrollArea(userManagement);
        scrollArea_3->setObjectName("scrollArea_3");
        scrollArea_3->setGeometry(QRect(10, 40, 321, 551));
        scrollArea_3->setWidgetResizable(true);
        scrollAreaWidgetContents_4 = new QWidget();
        scrollAreaWidgetContents_4->setObjectName("scrollAreaWidgetContents_4");
        scrollAreaWidgetContents_4->setGeometry(QRect(0, 0, 319, 549));
        gridLayout_6 = new QGridLayout(scrollAreaWidgetContents_4);
        gridLayout_6->setObjectName("gridLayout_6");
        adminGrid = new QGridLayout();
        adminGrid->setObjectName("adminGrid");

        gridLayout_6->addLayout(adminGrid, 0, 0, 1, 1);

        scrollArea_3->setWidget(scrollAreaWidgetContents_4);
        label_30 = new QLabel(userManagement);
        label_30->setObjectName("label_30");
        label_30->setGeometry(QRect(10, 10, 321, 21));
        label_30->setMaximumSize(QSize(16777215, 16777215));
        label_30->setFont(font);
        label_30->setAlignment(Qt::AlignmentFlag::AlignCenter);
        widget = new QWidget(userManagement);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(340, 10, 301, 181));
        label_31 = new QLabel(widget);
        label_31->setObjectName("label_31");
        label_31->setGeometry(QRect(10, 10, 281, 21));
        label_31->setMaximumSize(QSize(16777215, 16777215));
        label_31->setFont(font);
        label_31->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_33 = new QLabel(widget);
        label_33->setObjectName("label_33");
        label_33->setGeometry(QRect(10, 50, 51, 21));
        label_33->setMaximumSize(QSize(16777215, 16777215));
        label_33->setFont(font);
        label_33->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        label_40 = new QLabel(widget);
        label_40->setObjectName("label_40");
        label_40->setGeometry(QRect(10, 80, 71, 21));
        label_40->setMaximumSize(QSize(16777215, 16777215));
        label_40->setFont(font);
        label_40->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        label_41 = new QLabel(widget);
        label_41->setObjectName("label_41");
        label_41->setGeometry(QRect(10, 110, 131, 21));
        label_41->setMaximumSize(QSize(16777215, 16777215));
        label_41->setFont(font);
        label_41->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        BadminCreate = new QPushButton(widget);
        BadminCreate->setObjectName("BadminCreate");
        BadminCreate->setGeometry(QRect(110, 150, 80, 24));
        adminLogin = new QLineEdit(widget);
        adminLogin->setObjectName("adminLogin");
        adminLogin->setGeometry(QRect(60, 50, 231, 24));
        adminPassword = new QLineEdit(widget);
        adminPassword->setObjectName("adminPassword");
        adminPassword->setGeometry(QRect(82, 80, 211, 24));
        adminPasswordCOnf = new QLineEdit(widget);
        adminPasswordCOnf->setObjectName("adminPasswordCOnf");
        adminPasswordCOnf->setGeometry(QRect(142, 110, 151, 24));
        widget_2 = new QWidget(userManagement);
        widget_2->setObjectName("widget_2");
        widget_2->setGeometry(QRect(340, 200, 301, 101));
        label_42 = new QLabel(widget_2);
        label_42->setObjectName("label_42");
        label_42->setGeometry(QRect(10, 10, 281, 21));
        label_42->setMaximumSize(QSize(16777215, 16777215));
        label_42->setFont(font);
        label_42->setAlignment(Qt::AlignmentFlag::AlignCenter);
        adminListDelete = new QComboBox(widget_2);
        adminListDelete->setObjectName("adminListDelete");
        adminListDelete->setGeometry(QRect(10, 40, 281, 24));
        BadminDelete = new QPushButton(widget_2);
        BadminDelete->setObjectName("BadminDelete");
        BadminDelete->setGeometry(QRect(110, 70, 80, 24));
        verticalLayoutWidget = new QWidget(userManagement);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(340, 370, 301, 221));
        modAdminGrid = new QVBoxLayout(verticalLayoutWidget);
        modAdminGrid->setObjectName("modAdminGrid");
        modAdminGrid->setContentsMargins(0, 0, 0, 0);
        label_43 = new QLabel(userManagement);
        label_43->setObjectName("label_43");
        label_43->setGeometry(QRect(350, 310, 281, 21));
        label_43->setMaximumSize(QSize(16777215, 16777215));
        label_43->setFont(font);
        label_43->setAlignment(Qt::AlignmentFlag::AlignCenter);
        adminListMod = new QComboBox(userManagement);
        adminListMod->setObjectName("adminListMod");
        adminListMod->setGeometry(QRect(350, 340, 281, 24));
        adminManage->addTab(userManagement, QString());

        verticalLayout_2->addWidget(adminManage);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1333, 21));
        menuUser = new QMenu(menubar);
        menuUser->setObjectName("menuUser");
        menuhelp = new QMenu(menuUser);
        menuhelp->setObjectName("menuhelp");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuUser->menuAction());
        menuUser->addAction(actionRefresh);
        menuUser->addAction(actionLog_Out);
        menuUser->addAction(menuhelp->menuAction());
        menuUser->addAction(actionExit);
        menuhelp->addAction(actionKubernetes_API);

        retranslateUi(MainWindow);

        adminManage->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Demo App", nullptr));
        actionLog_Out->setText(QCoreApplication::translate("MainWindow", "Log Out", nullptr));
        actionSettings->setText(QCoreApplication::translate("MainWindow", "Settings", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "Exit", nullptr));
        actionKubernetes_API->setText(QCoreApplication::translate("MainWindow", "Kubernetes API", nullptr));
        actionRefresh->setText(QCoreApplication::translate("MainWindow", "Refresh", nullptr));
        clientBasic->setTitle(QCoreApplication::translate("MainWindow", "Client Basic Information", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Tel. Nr. 3:", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "Tel. Nr. 2:", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Tel. Nr. 1:", nullptr));
        label_15->setText(QCoreApplication::translate("MainWindow", "Business number (LEI/NIP):", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "Email address:", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Client name:", nullptr));
        label_21->setText(QCoreApplication::translate("MainWindow", "Apartment number:", nullptr));
        label_20->setText(QCoreApplication::translate("MainWindow", "Country:", nullptr));
        label_14->setText(QCoreApplication::translate("MainWindow", "Street:", nullptr));
        label_19->setText(QCoreApplication::translate("MainWindow", "Building number:", nullptr));
        label_9->setText(QCoreApplication::translate("MainWindow", "Street:", nullptr));
        label_12->setText(QCoreApplication::translate("MainWindow", "Mailing name:", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "City:", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Mailing Address:", nullptr));
        label_13->setText(QCoreApplication::translate("MainWindow", "Postal code:", nullptr));
        label_17->setText(QCoreApplication::translate("MainWindow", "Physical Address:", nullptr));
        label_16->setText(QCoreApplication::translate("MainWindow", "City:", nullptr));
        label_10->setText(QCoreApplication::translate("MainWindow", "Building number:", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "Country:", nullptr));
        label_11->setText(QCoreApplication::translate("MainWindow", "Apartment number:", nullptr));
        label_18->setText(QCoreApplication::translate("MainWindow", "Postal code:", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "Cluster Information", nullptr));
        label_22->setText(QCoreApplication::translate("MainWindow", "Namespace:", nullptr));
        label_23->setText(QCoreApplication::translate("MainWindow", "CPU limit (Cores):", nullptr));
        label_24->setText(QCoreApplication::translate("MainWindow", "Memory limit (Mbi):", nullptr));
        label_25->setText(QCoreApplication::translate("MainWindow", "Presistent Volume limit (GBi):", nullptr));
        label_26->setText(QCoreApplication::translate("MainWindow", "Storage limit (GBi):", nullptr));
        label_35->setText(QCoreApplication::translate("MainWindow", "Domain Name:", nullptr));
        label_28->setText(QCoreApplication::translate("MainWindow", "Rate Limit (req/s):", nullptr));
        creationSuccess->setText(QCoreApplication::translate("MainWindow", "Creation Successful!", nullptr));
        createClient->setText(QCoreApplication::translate("MainWindow", "Create", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("MainWindow", "Helm deploy with client creation", nullptr));
        label_37->setText(QCoreApplication::translate("MainWindow", "Helm repository version:", nullptr));
        label_36->setText(QCoreApplication::translate("MainWindow", "Helm repository name:", nullptr));
        label_34->setText(QCoreApplication::translate("MainWindow", "Helm repository address:", nullptr));
        helmCheck->setText(QCoreApplication::translate("MainWindow", "Use Helm deploy", nullptr));
        HcommandVal->setText(QCoreApplication::translate("MainWindow", "Command Values", nullptr));
        HYAMLval->setText(QCoreApplication::translate("MainWindow", "YAML Values", nullptr));
        label_39->setText(QCoreApplication::translate("MainWindow", "YAML file:", nullptr));
        label_38->setText(QCoreApplication::translate("MainWindow", "YAML URL:", nullptr));
        browseYAMLfile->setText(QCoreApplication::translate("MainWindow", "Browse", nullptr));
        BaddkeyvaluesHelm->setText(QCoreApplication::translate("MainWindow", "Add Value", nullptr));
        adminManage->setTabText(adminManage->indexOf(clientCreation), QCoreApplication::translate("MainWindow", "Client Creation", nullptr));
        BrefreshNamespaces->setText(QCoreApplication::translate("MainWindow", "Refresh namespaces", nullptr));
        BaddResource->setText(QCoreApplication::translate("MainWindow", "Add", nullptr));
        Bdeploy->setText(QCoreApplication::translate("MainWindow", "Deploy All", nullptr));
        label_29->setText(QCoreApplication::translate("MainWindow", "Namespace:", nullptr));
        choseRes->setItemText(0, QCoreApplication::translate("MainWindow", "Pod", nullptr));
        choseRes->setItemText(1, QCoreApplication::translate("MainWindow", "Deployment", nullptr));
        choseRes->setItemText(2, QCoreApplication::translate("MainWindow", "Job", nullptr));
        choseRes->setItemText(3, QCoreApplication::translate("MainWindow", "CronJob", nullptr));
        choseRes->setItemText(4, QCoreApplication::translate("MainWindow", "ReplicaSet", nullptr));
        choseRes->setItemText(5, QCoreApplication::translate("MainWindow", "StatefulSet", nullptr));
        choseRes->setItemText(6, QCoreApplication::translate("MainWindow", "ConfigMap", nullptr));
        choseRes->setItemText(7, QCoreApplication::translate("MainWindow", "GRPCRoute", nullptr));
        choseRes->setItemText(8, QCoreApplication::translate("MainWindow", "HTTPRoute", nullptr));
        choseRes->setItemText(9, QCoreApplication::translate("MainWindow", "LimitRange", nullptr));
        choseRes->setItemText(10, QCoreApplication::translate("MainWindow", "PersistentVolume", nullptr));
        choseRes->setItemText(11, QCoreApplication::translate("MainWindow", "PersistentVolumeClaim", nullptr));
        choseRes->setItemText(12, QCoreApplication::translate("MainWindow", "RuntimeClass", nullptr));
        choseRes->setItemText(13, QCoreApplication::translate("MainWindow", "Secret", nullptr));
        choseRes->setItemText(14, QCoreApplication::translate("MainWindow", "Service", nullptr));
        choseRes->setItemText(15, QCoreApplication::translate("MainWindow", "VolumeAttributesClass", nullptr));
        choseRes->setItemText(16, QCoreApplication::translate("MainWindow", "VerticalPodAutoscaler", nullptr));
        choseRes->setItemText(17, QCoreApplication::translate("MainWindow", "HorizontalPodAutoscaler", nullptr));

        label_27->setText(QCoreApplication::translate("MainWindow", "Creation Options:", nullptr));
        adminManage->setTabText(adminManage->indexOf(resourceCreation), QCoreApplication::translate("MainWindow", "Resource Creation", nullptr));
        label_47->setText(QCoreApplication::translate("MainWindow", "Client:", nullptr));
        BreloadCMan->setText(QCoreApplication::translate("MainWindow", "Reload", nullptr));
        BeditClientInfo->setText(QCoreApplication::translate("MainWindow", "Edit client data", nullptr));
        BdeleteClient->setText(QCoreApplication::translate("MainWindow", "Delete Client", nullptr));
        QTreeWidgetItem *___qtreewidgetitem = clientResourcesTree->headerItem();
        ___qtreewidgetitem->setText(4, QCoreApplication::translate("MainWindow", "Access", nullptr));
        ___qtreewidgetitem->setText(3, QCoreApplication::translate("MainWindow", "Created", nullptr));
        ___qtreewidgetitem->setText(2, QCoreApplication::translate("MainWindow", "Status", nullptr));
        ___qtreewidgetitem->setText(1, QCoreApplication::translate("MainWindow", "Kind", nullptr));
        ___qtreewidgetitem->setText(0, QCoreApplication::translate("MainWindow", "Resource / namespace", nullptr));
        clientManagementStatus->setText(QCoreApplication::translate("MainWindow", "Select a client.", nullptr));
        adminManage->setTabText(adminManage->indexOf(tab), QCoreApplication::translate("MainWindow", "Client Management", nullptr));
        label_30->setText(QCoreApplication::translate("MainWindow", "List of Admins", nullptr));
        label_31->setText(QCoreApplication::translate("MainWindow", "Admin Creation", nullptr));
        label_33->setText(QCoreApplication::translate("MainWindow", "Login:", nullptr));
        label_40->setText(QCoreApplication::translate("MainWindow", "Password:", nullptr));
        label_41->setText(QCoreApplication::translate("MainWindow", "Confirm Password:", nullptr));
        BadminCreate->setText(QCoreApplication::translate("MainWindow", "Create", nullptr));
        label_42->setText(QCoreApplication::translate("MainWindow", "Delete Admin", nullptr));
        BadminDelete->setText(QCoreApplication::translate("MainWindow", "Delete", nullptr));
        label_43->setText(QCoreApplication::translate("MainWindow", "Modify Admin", nullptr));
        adminManage->setTabText(adminManage->indexOf(userManagement), QCoreApplication::translate("MainWindow", "Admin Management", nullptr));
        menuUser->setTitle(QCoreApplication::translate("MainWindow", "User", nullptr));
        menuhelp->setTitle(QCoreApplication::translate("MainWindow", "help", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
