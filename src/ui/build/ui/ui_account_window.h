/********************************************************************************
** Form generated from reading UI file 'account_window.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ACCOUNT_WINDOW_H
#define UI_ACCOUNT_WINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AccountWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QWidget *headerWidget;
    QVBoxLayout *verticalLayout_2;
    QWidget *navBar;
    QHBoxLayout *horizontalLayout;
    QLabel *appTitleLabel;
    QSpacerItem *horizontalSpacer;
    QPushButton *homeButton;
    QPushButton *roomsButton;
    QPushButton *accountButton;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout_3;
    QWidget *titleWidget;
    QVBoxLayout *verticalLayout_4;
    QLabel *titleLabel;
    QLabel *subtitleLabel;
    QWidget *balanceCard;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_2;
    QVBoxLayout *verticalLayout_6;
    QLabel *balanceTitleLabel;
    QLabel *balanceLabel;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *depositButton;
    QPushButton *redeemButton;
    QWidget *profileCard;
    QVBoxLayout *verticalLayout_7;
    QHBoxLayout *horizontalLayout_4;
    QLabel *profileTitleLabel;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *editProfileButton;
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout_8;
    QLabel *usernameTitleLabel;
    QLabel *usernameValueLabel;
    QVBoxLayout *verticalLayout_9;
    QLabel *emailTitleLabel;
    QLabel *emailValueLabel;
    QWidget *bankCard;
    QVBoxLayout *verticalLayout_10;
    QHBoxLayout *horizontalLayout_5;
    QLabel *bankTitleLabel;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *editBankButton;
    QGridLayout *gridLayout_2;
    QVBoxLayout *verticalLayout_11;
    QLabel *bankNameTitleLabel;
    QLabel *bankNameValueLabel;
    QVBoxLayout *verticalLayout_12;
    QLabel *accountNumberTitleLabel;
    QLabel *accountNumberValueLabel;
    QPushButton *viewHistoryButton;
    QSpacerItem *verticalSpacer;

    void setupUi(QMainWindow *AccountWindow)
    {
        if (AccountWindow->objectName().isEmpty())
            AccountWindow->setObjectName("AccountWindow");
        AccountWindow->resize(1400, 900);
        AccountWindow->setStyleSheet(QString::fromUtf8("QMainWindow {\n"
"    background-color: #ffffff;\n"
"}\n"
"QWidget {\n"
"    font-family: 'Segoe UI', Arial, sans-serif;\n"
"}"));
        centralwidget = new QWidget(AccountWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        headerWidget = new QWidget(centralwidget);
        headerWidget->setObjectName("headerWidget");
        headerWidget->setStyleSheet(QString::fromUtf8("QWidget#headerWidget {\n"
"    background-color: #ffffff;\n"
"    border-bottom: 1px solid #e0e0e0;\n"
"}\n"
"QWidget#navBar {\n"
"    background-color: #ffffff;\n"
"}\n"
"QPushButton#homeButton, QPushButton#roomsButton, QPushButton#accountButton {\n"
"    background-color: transparent;\n"
"    color: #666666;\n"
"    border: none;\n"
"    border-bottom: 3px solid transparent;\n"
"    padding: 12px 24px;\n"
"    font-size: 15px;\n"
"    font-weight: 500;\n"
"}\n"
"QPushButton#homeButton:hover, QPushButton#roomsButton:hover, QPushButton#accountButton:hover {\n"
"    background-color: #f5f5f5;\n"
"    color: #000000;\n"
"}\n"
"QPushButton#homeButton:checked, QPushButton#roomsButton:checked, QPushButton#accountButton:checked {\n"
"    color: #000000;\n"
"    border-bottom: 3px solid #000000;\n"
"    font-weight: 600;\n"
"}\n"
"QLabel#appTitleLabel {\n"
"    font-size: 18px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"    padding: 16px 0px;\n"
"}"));
        verticalLayout_2 = new QVBoxLayout(headerWidget);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        navBar = new QWidget(headerWidget);
        navBar->setObjectName("navBar");
        horizontalLayout = new QHBoxLayout(navBar);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(24, 0, 24, 0);
        appTitleLabel = new QLabel(navBar);
        appTitleLabel->setObjectName("appTitleLabel");

        horizontalLayout->addWidget(appTitleLabel);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        homeButton = new QPushButton(navBar);
        homeButton->setObjectName("homeButton");
        homeButton->setCheckable(true);
        homeButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(homeButton);

        roomsButton = new QPushButton(navBar);
        roomsButton->setObjectName("roomsButton");
        roomsButton->setCheckable(true);
        roomsButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(roomsButton);

        accountButton = new QPushButton(navBar);
        accountButton->setObjectName("accountButton");
        accountButton->setCheckable(true);
        accountButton->setChecked(true);
        accountButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout->addWidget(accountButton);


        verticalLayout_2->addWidget(navBar);


        verticalLayout->addWidget(headerWidget);

        scrollArea = new QScrollArea(centralwidget);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setWidgetResizable(true);
        scrollArea->setStyleSheet(QString::fromUtf8("QScrollArea {\n"
"    border: none;\n"
"    background-color: #ffffff;\n"
"}"));
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 1400, 838));
        scrollAreaWidgetContents->setStyleSheet(QString::fromUtf8("QWidget#scrollAreaWidgetContents {\n"
"    background-color: #ffffff;\n"
"}"));
        verticalLayout_3 = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout_3->setSpacing(24);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(48, 32, 48, 32);
        titleWidget = new QWidget(scrollAreaWidgetContents);
        titleWidget->setObjectName("titleWidget");
        titleWidget->setStyleSheet(QString::fromUtf8("QWidget#titleWidget {\n"
"    background-color: transparent;\n"
"}\n"
"QLabel#titleLabel {\n"
"    font-size: 32px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"}\n"
"QLabel#subtitleLabel {\n"
"    font-size: 14px;\n"
"    color: #666666;\n"
"}"));
        verticalLayout_4 = new QVBoxLayout(titleWidget);
        verticalLayout_4->setSpacing(8);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(0, 0, 0, 0);
        titleLabel = new QLabel(titleWidget);
        titleLabel->setObjectName("titleLabel");

        verticalLayout_4->addWidget(titleLabel);

        subtitleLabel = new QLabel(titleWidget);
        subtitleLabel->setObjectName("subtitleLabel");

        verticalLayout_4->addWidget(subtitleLabel);


        verticalLayout_3->addWidget(titleWidget);

        balanceCard = new QWidget(scrollAreaWidgetContents);
        balanceCard->setObjectName("balanceCard");
        balanceCard->setMaximumSize(QSize(900, 16777215));
        balanceCard->setStyleSheet(QString::fromUtf8("QWidget#balanceCard {\n"
"    background-color: #ffffff;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 4px;\n"
"    padding: 32px;\n"
"}\n"
"QLabel#balanceTitleLabel {\n"
"    font-size: 13px;\n"
"    color: #666666;\n"
"}\n"
"QLabel#balanceLabel {\n"
"    font-size: 36px;\n"
"    font-weight: 700;\n"
"    color: #000000;\n"
"}\n"
"QPushButton {\n"
"    background-color: #ffffff;\n"
"    color: #000000;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 4px;\n"
"    padding: 12px 24px;\n"
"    font-size: 15px;\n"
"    font-weight: 600;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #f5f5f5;\n"
"    border-color: #000000;\n"
"}"));
        verticalLayout_5 = new QVBoxLayout(balanceCard);
        verticalLayout_5->setSpacing(24);
        verticalLayout_5->setObjectName("verticalLayout_5");
        verticalLayout_5->setContentsMargins(32, 32, 32, 32);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setSpacing(8);
        verticalLayout_6->setObjectName("verticalLayout_6");
        balanceTitleLabel = new QLabel(balanceCard);
        balanceTitleLabel->setObjectName("balanceTitleLabel");

        verticalLayout_6->addWidget(balanceTitleLabel);

        balanceLabel = new QLabel(balanceCard);
        balanceLabel->setObjectName("balanceLabel");

        verticalLayout_6->addWidget(balanceLabel);


        horizontalLayout_2->addLayout(verticalLayout_6);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(12);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        depositButton = new QPushButton(balanceCard);
        depositButton->setObjectName("depositButton");
        depositButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_3->addWidget(depositButton);

        redeemButton = new QPushButton(balanceCard);
        redeemButton->setObjectName("redeemButton");
        redeemButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_3->addWidget(redeemButton);


        horizontalLayout_2->addLayout(horizontalLayout_3);


        verticalLayout_5->addLayout(horizontalLayout_2);


        verticalLayout_3->addWidget(balanceCard);

        profileCard = new QWidget(scrollAreaWidgetContents);
        profileCard->setObjectName("profileCard");
        profileCard->setMaximumSize(QSize(900, 16777215));
        profileCard->setStyleSheet(QString::fromUtf8("QWidget#profileCard {\n"
"    background-color: #ffffff;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 4px;\n"
"}\n"
"QLabel#profileTitleLabel {\n"
"    font-size: 18px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"}\n"
"QLabel {\n"
"    font-size: 14px;\n"
"    color: #000000;\n"
"}\n"
"QLabel[class=\"fieldLabel\"] {\n"
"    font-size: 13px;\n"
"    color: #666666;\n"
"}\n"
"QPushButton#editProfileButton {\n"
"    background-color: transparent;\n"
"    color: #666666;\n"
"    border: none;\n"
"    padding: 4px 8px;\n"
"    font-size: 13px;\n"
"}\n"
"QPushButton#editProfileButton:hover {\n"
"    color: #000000;\n"
"    background-color: #f5f5f5;\n"
"}"));
        verticalLayout_7 = new QVBoxLayout(profileCard);
        verticalLayout_7->setSpacing(24);
        verticalLayout_7->setObjectName("verticalLayout_7");
        verticalLayout_7->setContentsMargins(32, 32, 32, 32);
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        profileTitleLabel = new QLabel(profileCard);
        profileTitleLabel->setObjectName("profileTitleLabel");

        horizontalLayout_4->addWidget(profileTitleLabel);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_3);

        editProfileButton = new QPushButton(profileCard);
        editProfileButton->setObjectName("editProfileButton");
        editProfileButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_4->addWidget(editProfileButton);


        verticalLayout_7->addLayout(horizontalLayout_4);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        gridLayout->setHorizontalSpacing(48);
        gridLayout->setVerticalSpacing(16);
        verticalLayout_8 = new QVBoxLayout();
        verticalLayout_8->setSpacing(4);
        verticalLayout_8->setObjectName("verticalLayout_8");
        usernameTitleLabel = new QLabel(profileCard);
        usernameTitleLabel->setObjectName("usernameTitleLabel");
        usernameTitleLabel->setStyleSheet(QString::fromUtf8("font-size: 13px; color: #666666;"));

        verticalLayout_8->addWidget(usernameTitleLabel);

        usernameValueLabel = new QLabel(profileCard);
        usernameValueLabel->setObjectName("usernameValueLabel");

        verticalLayout_8->addWidget(usernameValueLabel);


        gridLayout->addLayout(verticalLayout_8, 0, 0, 1, 1);

        verticalLayout_9 = new QVBoxLayout();
        verticalLayout_9->setSpacing(4);
        verticalLayout_9->setObjectName("verticalLayout_9");
        emailTitleLabel = new QLabel(profileCard);
        emailTitleLabel->setObjectName("emailTitleLabel");
        emailTitleLabel->setStyleSheet(QString::fromUtf8("font-size: 13px; color: #666666;"));

        verticalLayout_9->addWidget(emailTitleLabel);

        emailValueLabel = new QLabel(profileCard);
        emailValueLabel->setObjectName("emailValueLabel");

        verticalLayout_9->addWidget(emailValueLabel);


        gridLayout->addLayout(verticalLayout_9, 0, 1, 1, 1);


        verticalLayout_7->addLayout(gridLayout);


        verticalLayout_3->addWidget(profileCard);

        bankCard = new QWidget(scrollAreaWidgetContents);
        bankCard->setObjectName("bankCard");
        bankCard->setMaximumSize(QSize(900, 16777215));
        bankCard->setStyleSheet(QString::fromUtf8("QWidget#bankCard {\n"
"    background-color: #ffffff;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 4px;\n"
"}\n"
"QLabel#bankTitleLabel {\n"
"    font-size: 18px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"}\n"
"QLabel {\n"
"    font-size: 14px;\n"
"    color: #000000;\n"
"}\n"
"QPushButton#editBankButton {\n"
"    background-color: transparent;\n"
"    color: #666666;\n"
"    border: none;\n"
"    padding: 4px 8px;\n"
"    font-size: 13px;\n"
"}\n"
"QPushButton#editBankButton:hover {\n"
"    color: #000000;\n"
"    background-color: #f5f5f5;\n"
"}"));
        verticalLayout_10 = new QVBoxLayout(bankCard);
        verticalLayout_10->setSpacing(24);
        verticalLayout_10->setObjectName("verticalLayout_10");
        verticalLayout_10->setContentsMargins(32, 32, 32, 32);
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        bankTitleLabel = new QLabel(bankCard);
        bankTitleLabel->setObjectName("bankTitleLabel");

        horizontalLayout_5->addWidget(bankTitleLabel);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_4);

        editBankButton = new QPushButton(bankCard);
        editBankButton->setObjectName("editBankButton");
        editBankButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_5->addWidget(editBankButton);


        verticalLayout_10->addLayout(horizontalLayout_5);

        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName("gridLayout_2");
        gridLayout_2->setHorizontalSpacing(48);
        gridLayout_2->setVerticalSpacing(16);
        verticalLayout_11 = new QVBoxLayout();
        verticalLayout_11->setSpacing(4);
        verticalLayout_11->setObjectName("verticalLayout_11");
        bankNameTitleLabel = new QLabel(bankCard);
        bankNameTitleLabel->setObjectName("bankNameTitleLabel");
        bankNameTitleLabel->setStyleSheet(QString::fromUtf8("font-size: 13px; color: #666666;"));

        verticalLayout_11->addWidget(bankNameTitleLabel);

        bankNameValueLabel = new QLabel(bankCard);
        bankNameValueLabel->setObjectName("bankNameValueLabel");

        verticalLayout_11->addWidget(bankNameValueLabel);


        gridLayout_2->addLayout(verticalLayout_11, 0, 0, 1, 1);

        verticalLayout_12 = new QVBoxLayout();
        verticalLayout_12->setSpacing(4);
        verticalLayout_12->setObjectName("verticalLayout_12");
        accountNumberTitleLabel = new QLabel(bankCard);
        accountNumberTitleLabel->setObjectName("accountNumberTitleLabel");
        accountNumberTitleLabel->setStyleSheet(QString::fromUtf8("font-size: 13px; color: #666666;"));

        verticalLayout_12->addWidget(accountNumberTitleLabel);

        accountNumberValueLabel = new QLabel(bankCard);
        accountNumberValueLabel->setObjectName("accountNumberValueLabel");

        verticalLayout_12->addWidget(accountNumberValueLabel);


        gridLayout_2->addLayout(verticalLayout_12, 0, 1, 1, 1);


        verticalLayout_10->addLayout(gridLayout_2);


        verticalLayout_3->addWidget(bankCard);

        viewHistoryButton = new QPushButton(scrollAreaWidgetContents);
        viewHistoryButton->setObjectName("viewHistoryButton");
        viewHistoryButton->setMaximumSize(QSize(900, 16777215));
        viewHistoryButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #ffffff;\n"
"    color: #000000;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 4px;\n"
"    padding: 16px;\n"
"    font-size: 15px;\n"
"    font-weight: 600;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #f5f5f5;\n"
"    border-color: #000000;\n"
"}"));
        viewHistoryButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        verticalLayout_3->addWidget(viewHistoryButton);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer);

        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout->addWidget(scrollArea);

        AccountWindow->setCentralWidget(centralwidget);

        retranslateUi(AccountWindow);

        QMetaObject::connectSlotsByName(AccountWindow);
    } // setupUi

    void retranslateUi(QMainWindow *AccountWindow)
    {
        AccountWindow->setWindowTitle(QCoreApplication::translate("AccountWindow", "Auction Application - Account", nullptr));
        appTitleLabel->setText(QCoreApplication::translate("AccountWindow", "Auction Application", nullptr));
        homeButton->setText(QCoreApplication::translate("AccountWindow", "Home", nullptr));
        roomsButton->setText(QCoreApplication::translate("AccountWindow", "Rooms", nullptr));
        accountButton->setText(QCoreApplication::translate("AccountWindow", "Account", nullptr));
        titleLabel->setText(QCoreApplication::translate("AccountWindow", "Account", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("AccountWindow", "Manage your profile and finances", nullptr));
        balanceTitleLabel->setText(QCoreApplication::translate("AccountWindow", "Account Balance", nullptr));
        balanceLabel->setText(QCoreApplication::translate("AccountWindow", "$ 10,000", nullptr));
        depositButton->setText(QCoreApplication::translate("AccountWindow", "Deposit", nullptr));
        redeemButton->setText(QCoreApplication::translate("AccountWindow", "Redeem", nullptr));
        profileTitleLabel->setText(QCoreApplication::translate("AccountWindow", "Profile Information", nullptr));
        editProfileButton->setText(QCoreApplication::translate("AccountWindow", "\342\232\231 Edit", nullptr));
        usernameTitleLabel->setText(QCoreApplication::translate("AccountWindow", "Username", nullptr));
        usernameValueLabel->setText(QCoreApplication::translate("AccountWindow", "DemoUser", nullptr));
        emailTitleLabel->setText(QCoreApplication::translate("AccountWindow", "Email", nullptr));
        emailValueLabel->setText(QCoreApplication::translate("AccountWindow", "dangquy.bui88@gmail.com", nullptr));
        bankTitleLabel->setText(QCoreApplication::translate("AccountWindow", "Banking Information", nullptr));
        editBankButton->setText(QCoreApplication::translate("AccountWindow", "\342\232\231 Edit", nullptr));
        bankNameTitleLabel->setText(QCoreApplication::translate("AccountWindow", "Bank Name", nullptr));
        bankNameValueLabel->setText(QCoreApplication::translate("AccountWindow", "Chase Bank", nullptr));
        accountNumberTitleLabel->setText(QCoreApplication::translate("AccountWindow", "Account Number", nullptr));
        accountNumberValueLabel->setText(QCoreApplication::translate("AccountWindow", "****1234", nullptr));
        viewHistoryButton->setText(QCoreApplication::translate("AccountWindow", "View History", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AccountWindow: public Ui_AccountWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ACCOUNT_WINDOW_H
