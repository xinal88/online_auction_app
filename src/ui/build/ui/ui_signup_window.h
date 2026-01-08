/********************************************************************************
** Form generated from reading UI file 'signup_window.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SIGNUP_WINDOW_H
#define UI_SIGNUP_WINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SignUpWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QSpacerItem *verticalSpacer_top;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_left;
    QWidget *signupContainer;
    QVBoxLayout *verticalLayout_2;
    QLabel *titleLabel;
    QLabel *subtitleLabel;
    QSpacerItem *verticalSpacer_2;
    QLabel *emailLabel;
    QLineEdit *emailLineEdit;
    QSpacerItem *verticalSpacer_3;
    QLabel *passwordLabel;
    QLineEdit *passwordLineEdit;
    QSpacerItem *verticalSpacer_4;
    QLabel *confirmPasswordLabel;
    QLineEdit *confirmPasswordLineEdit;
    QSpacerItem *verticalSpacer_5;
    QLabel *sectionLabel;
    QSpacerItem *verticalSpacer_6;
    QLabel *bankAccountLabel;
    QLineEdit *bankAccountLineEdit;
    QSpacerItem *verticalSpacer_7;
    QLabel *bankNameLabel;
    QLineEdit *bankNameLineEdit;
    QSpacerItem *verticalSpacer_8;
    QPushButton *signUpButton;
    QSpacerItem *verticalSpacer_9;
    QLabel *signInLabel;
    QSpacerItem *horizontalSpacer_right;
    QSpacerItem *verticalSpacer_bottom;

    void setupUi(QMainWindow *SignUpWindow)
    {
        if (SignUpWindow->objectName().isEmpty())
            SignUpWindow->setObjectName("SignUpWindow");
        SignUpWindow->resize(1024, 768);
        SignUpWindow->setStyleSheet(QString::fromUtf8("\n"
"QMainWindow {\n"
"    background-color: #ffffff;\n"
"}\n"
"QLabel#titleLabel {\n"
"    font-size: 32px;\n"
"    font-weight: bold;\n"
"    color: #000000;\n"
"}\n"
"QLabel#subtitleLabel {\n"
"    font-size: 14px;\n"
"    color: #666666;\n"
"}\n"
"QLabel#sectionLabel {\n"
"    font-size: 14px;\n"
"    color: #666666;\n"
"    font-weight: bold;\n"
"}\n"
"QLabel {\n"
"    color: #000000;\n"
"}\n"
"QLineEdit {\n"
"    padding: 12px;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 4px;\n"
"    font-size: 14px;\n"
"    background-color: #ffffff;\n"
"    color: #000000;\n"
"}\n"
"QLineEdit:focus {\n"
"    border: 1px solid #000000;\n"
"}\n"
"QPushButton#signUpButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    padding: 14px;\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"    border-radius: 4px;\n"
"}\n"
"QPushButton#signUpButton:hover {\n"
"    background-color: #333333;\n"
"}\n"
"   "));
        centralwidget = new QWidget(SignUpWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalSpacer_top = new QSpacerItem(20, 60, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer_top);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalSpacer_left = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_left);

        signupContainer = new QWidget(centralwidget);
        signupContainer->setObjectName("signupContainer");
        signupContainer->setMinimumSize(QSize(430, 0));
        signupContainer->setMaximumSize(QSize(430, 16777215));
        verticalLayout_2 = new QVBoxLayout(signupContainer);
        verticalLayout_2->setObjectName("verticalLayout_2");
        titleLabel = new QLabel(signupContainer);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(titleLabel);

        subtitleLabel = new QLabel(signupContainer);
        subtitleLabel->setObjectName("subtitleLabel");
        subtitleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(subtitleLabel);

        verticalSpacer_2 = new QSpacerItem(20, 30, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_2);

        emailLabel = new QLabel(signupContainer);
        emailLabel->setObjectName("emailLabel");

        verticalLayout_2->addWidget(emailLabel);

        emailLineEdit = new QLineEdit(signupContainer);
        emailLineEdit->setObjectName("emailLineEdit");

        verticalLayout_2->addWidget(emailLineEdit);

        verticalSpacer_3 = new QSpacerItem(20, 15, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_3);

        passwordLabel = new QLabel(signupContainer);
        passwordLabel->setObjectName("passwordLabel");

        verticalLayout_2->addWidget(passwordLabel);

        passwordLineEdit = new QLineEdit(signupContainer);
        passwordLineEdit->setObjectName("passwordLineEdit");
        passwordLineEdit->setEchoMode(QLineEdit::Password);

        verticalLayout_2->addWidget(passwordLineEdit);

        verticalSpacer_4 = new QSpacerItem(20, 15, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_4);

        confirmPasswordLabel = new QLabel(signupContainer);
        confirmPasswordLabel->setObjectName("confirmPasswordLabel");

        verticalLayout_2->addWidget(confirmPasswordLabel);

        confirmPasswordLineEdit = new QLineEdit(signupContainer);
        confirmPasswordLineEdit->setObjectName("confirmPasswordLineEdit");
        confirmPasswordLineEdit->setEchoMode(QLineEdit::Password);

        verticalLayout_2->addWidget(confirmPasswordLineEdit);

        verticalSpacer_5 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_5);

        sectionLabel = new QLabel(signupContainer);
        sectionLabel->setObjectName("sectionLabel");

        verticalLayout_2->addWidget(sectionLabel);

        verticalSpacer_6 = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_6);

        bankAccountLabel = new QLabel(signupContainer);
        bankAccountLabel->setObjectName("bankAccountLabel");

        verticalLayout_2->addWidget(bankAccountLabel);

        bankAccountLineEdit = new QLineEdit(signupContainer);
        bankAccountLineEdit->setObjectName("bankAccountLineEdit");

        verticalLayout_2->addWidget(bankAccountLineEdit);

        verticalSpacer_7 = new QSpacerItem(20, 15, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_7);

        bankNameLabel = new QLabel(signupContainer);
        bankNameLabel->setObjectName("bankNameLabel");

        verticalLayout_2->addWidget(bankNameLabel);

        bankNameLineEdit = new QLineEdit(signupContainer);
        bankNameLineEdit->setObjectName("bankNameLineEdit");

        verticalLayout_2->addWidget(bankNameLineEdit);

        verticalSpacer_8 = new QSpacerItem(20, 25, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_8);

        signUpButton = new QPushButton(signupContainer);
        signUpButton->setObjectName("signUpButton");

        verticalLayout_2->addWidget(signUpButton);

        verticalSpacer_9 = new QSpacerItem(20, 15, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_9);

        signInLabel = new QLabel(signupContainer);
        signInLabel->setObjectName("signInLabel");
        signInLabel->setAlignment(Qt::AlignCenter);
        signInLabel->setOpenExternalLinks(false);

        verticalLayout_2->addWidget(signInLabel);


        horizontalLayout->addWidget(signupContainer);

        horizontalSpacer_right = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_right);


        verticalLayout->addLayout(horizontalLayout);

        verticalSpacer_bottom = new QSpacerItem(20, 60, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer_bottom);

        SignUpWindow->setCentralWidget(centralwidget);

        retranslateUi(SignUpWindow);

        QMetaObject::connectSlotsByName(SignUpWindow);
    } // setupUi

    void retranslateUi(QMainWindow *SignUpWindow)
    {
        SignUpWindow->setWindowTitle(QCoreApplication::translate("SignUpWindow", "Auction Application - Sign Up", nullptr));
        titleLabel->setText(QCoreApplication::translate("SignUpWindow", "Auction Application", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("SignUpWindow", "Create your account", nullptr));
        emailLabel->setText(QCoreApplication::translate("SignUpWindow", "Email", nullptr));
        emailLineEdit->setPlaceholderText(QCoreApplication::translate("SignUpWindow", "Enter your email", nullptr));
        passwordLabel->setText(QCoreApplication::translate("SignUpWindow", "Password", nullptr));
        passwordLineEdit->setPlaceholderText(QCoreApplication::translate("SignUpWindow", "Create a password", nullptr));
        confirmPasswordLabel->setText(QCoreApplication::translate("SignUpWindow", "Confirm Password", nullptr));
        confirmPasswordLineEdit->setPlaceholderText(QCoreApplication::translate("SignUpWindow", "Confirm your password", nullptr));
        sectionLabel->setText(QCoreApplication::translate("SignUpWindow", "Banking Information", nullptr));
        bankAccountLabel->setText(QCoreApplication::translate("SignUpWindow", "Bank Account Number", nullptr));
        bankAccountLineEdit->setPlaceholderText(QCoreApplication::translate("SignUpWindow", "Enter account number", nullptr));
        bankNameLabel->setText(QCoreApplication::translate("SignUpWindow", "Bank Name", nullptr));
        bankNameLineEdit->setPlaceholderText(QCoreApplication::translate("SignUpWindow", "Enter bank name", nullptr));
        signUpButton->setText(QCoreApplication::translate("SignUpWindow", "Sign Up", nullptr));
        signInLabel->setText(QCoreApplication::translate("SignUpWindow", "Already have an account? <a href=\"#signin\" style=\"color: #000000; font-weight: bold;\">Sign In</a>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SignUpWindow: public Ui_SignUpWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SIGNUP_WINDOW_H
