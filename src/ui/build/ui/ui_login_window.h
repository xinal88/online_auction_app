/********************************************************************************
** Form generated from reading UI file 'login_window.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGIN_WINDOW_H
#define UI_LOGIN_WINDOW_H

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

class Ui_LoginWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QSpacerItem *verticalSpacer_top;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_left;
    QWidget *loginContainer;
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
    QPushButton *signInButton;
    QSpacerItem *verticalSpacer_5;
    QLabel *signUpLabel;
    QSpacerItem *horizontalSpacer_right;
    QSpacerItem *verticalSpacer_bottom;

    void setupUi(QMainWindow *LoginWindow)
    {
        if (LoginWindow->objectName().isEmpty())
            LoginWindow->setObjectName("LoginWindow");
        LoginWindow->resize(1024, 768);
        LoginWindow->setStyleSheet(QString::fromUtf8("\n"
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
"QPushButton#signInButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    padding: 14px;\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"    border-radius: 4px;\n"
"}\n"
"QPushButton#signInButton:hover {\n"
"    background-color: #333333;\n"
"}\n"
"QPushButton#signInButton:pressed {\n"
"    background-color: #555555;\n"
"}\n"
"QLabel#signUpLabel {\n"
"    color: #666666;\n"
"    font-size: 14px;\n"
"}\n"
"QLabel#signUpLin"
                        "k {\n"
"    color: #000000;\n"
"    font-size: 14px;\n"
"    font-weight: bold;\n"
"    text-decoration: underline;\n"
"}\n"
"   "));
        centralwidget = new QWidget(LoginWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalSpacer_top = new QSpacerItem(20, 100, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer_top);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalSpacer_left = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_left);

        loginContainer = new QWidget(centralwidget);
        loginContainer->setObjectName("loginContainer");
        loginContainer->setMinimumSize(QSize(430, 0));
        loginContainer->setMaximumSize(QSize(430, 16777215));
        verticalLayout_2 = new QVBoxLayout(loginContainer);
        verticalLayout_2->setObjectName("verticalLayout_2");
        titleLabel = new QLabel(loginContainer);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(titleLabel);

        subtitleLabel = new QLabel(loginContainer);
        subtitleLabel->setObjectName("subtitleLabel");
        subtitleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(subtitleLabel);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_2);

        emailLabel = new QLabel(loginContainer);
        emailLabel->setObjectName("emailLabel");

        verticalLayout_2->addWidget(emailLabel);

        emailLineEdit = new QLineEdit(loginContainer);
        emailLineEdit->setObjectName("emailLineEdit");

        verticalLayout_2->addWidget(emailLineEdit);

        verticalSpacer_3 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_3);

        passwordLabel = new QLabel(loginContainer);
        passwordLabel->setObjectName("passwordLabel");

        verticalLayout_2->addWidget(passwordLabel);

        passwordLineEdit = new QLineEdit(loginContainer);
        passwordLineEdit->setObjectName("passwordLineEdit");
        passwordLineEdit->setEchoMode(QLineEdit::Password);

        verticalLayout_2->addWidget(passwordLineEdit);

        verticalSpacer_4 = new QSpacerItem(20, 30, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_4);

        signInButton = new QPushButton(loginContainer);
        signInButton->setObjectName("signInButton");

        verticalLayout_2->addWidget(signInButton);

        verticalSpacer_5 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_5);

        signUpLabel = new QLabel(loginContainer);
        signUpLabel->setObjectName("signUpLabel");
        signUpLabel->setAlignment(Qt::AlignCenter);
        signUpLabel->setOpenExternalLinks(false);

        verticalLayout_2->addWidget(signUpLabel);


        horizontalLayout->addWidget(loginContainer);

        horizontalSpacer_right = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_right);


        verticalLayout->addLayout(horizontalLayout);

        verticalSpacer_bottom = new QSpacerItem(20, 100, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer_bottom);

        LoginWindow->setCentralWidget(centralwidget);

        retranslateUi(LoginWindow);

        QMetaObject::connectSlotsByName(LoginWindow);
    } // setupUi

    void retranslateUi(QMainWindow *LoginWindow)
    {
        LoginWindow->setWindowTitle(QCoreApplication::translate("LoginWindow", "Auction Application - Sign In", nullptr));
        titleLabel->setText(QCoreApplication::translate("LoginWindow", "Auction Application", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("LoginWindow", "Sign in to your account", nullptr));
        emailLabel->setText(QCoreApplication::translate("LoginWindow", "Email", nullptr));
        emailLineEdit->setPlaceholderText(QCoreApplication::translate("LoginWindow", "Enter your email", nullptr));
        passwordLabel->setText(QCoreApplication::translate("LoginWindow", "Password", nullptr));
        passwordLineEdit->setPlaceholderText(QCoreApplication::translate("LoginWindow", "Enter your password", nullptr));
        signInButton->setText(QCoreApplication::translate("LoginWindow", "Sign In", nullptr));
        signUpLabel->setText(QCoreApplication::translate("LoginWindow", "Don't have an account? <a href=\"#signup\" style=\"color: #000000; font-weight: bold;\">Sign Up</a>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginWindow: public Ui_LoginWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGIN_WINDOW_H
