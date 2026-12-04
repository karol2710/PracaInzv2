/********************************************************************************
** Form generated from reading UI file 'login.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGIN_H
#define UI_LOGIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_LogIn
{
public:
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLineEdit *UsernameInput;
    QLineEdit *PasswordInput;
    QPushButton *Blogin;

    void setupUi(QDialog *LogIn)
    {
        if (LogIn->objectName().isEmpty())
            LogIn->setObjectName("LogIn");
        LogIn->resize(400, 230);
        label = new QLabel(LogIn);
        label->setObjectName("label");
        label->setGeometry(QRect(165, 20, 70, 33));
        QFont font;
        font.setPointSize(19);
        label->setFont(font);
        label_2 = new QLabel(LogIn);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(40, 80, 70, 24));
        QFont font1;
        font1.setPointSize(11);
        label_2->setFont(font1);
        label_3 = new QLabel(LogIn);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(40, 120, 70, 24));
        label_3->setFont(font1);
        UsernameInput = new QLineEdit(LogIn);
        UsernameInput->setObjectName("UsernameInput");
        UsernameInput->setGeometry(QRect(110, 80, 250, 24));
        PasswordInput = new QLineEdit(LogIn);
        PasswordInput->setObjectName("PasswordInput");
        PasswordInput->setGeometry(QRect(110, 120, 250, 24));
        Blogin = new QPushButton(LogIn);
        Blogin->setObjectName("Blogin");
        Blogin->setGeometry(QRect(160, 170, 80, 24));

        retranslateUi(LogIn);

        QMetaObject::connectSlotsByName(LogIn);
    } // setupUi

    void retranslateUi(QDialog *LogIn)
    {
        LogIn->setWindowTitle(QCoreApplication::translate("LogIn", "Demo App Log In", nullptr));
        label->setText(QCoreApplication::translate("LogIn", "Log In", nullptr));
        label_2->setText(QCoreApplication::translate("LogIn", "Username:", nullptr));
        label_3->setText(QCoreApplication::translate("LogIn", "Password:", nullptr));
        UsernameInput->setText(QString());
        PasswordInput->setText(QString());
        Blogin->setText(QCoreApplication::translate("LogIn", "Log In", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LogIn: public Ui_LogIn {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGIN_H
