/********************************************************************************
** Form generated from reading UI file 'rooms_window.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ROOMS_WINDOW_H
#define UI_ROOMS_WINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_RoomsWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QWidget *contentWidget;
    QVBoxLayout *verticalLayout_2;
    QWidget *headerWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *appTitle;
    QSpacerItem *horizontalSpacer;
    QPushButton *homeButton;
    QPushButton *roomsButton;
    QPushButton *accountButton;
    QHBoxLayout *horizontalLayout_2;
    QVBoxLayout *verticalLayout_3;
    QLabel *titleLabel;
    QLabel *subtitleLabel;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *createRoomButton;
    QSpacerItem *verticalSpacer;
    QScrollArea *roomsScrollArea;
    QWidget *scrollAreaWidgetContents;

    void setupUi(QMainWindow *RoomsWindow)
    {
        if (RoomsWindow->objectName().isEmpty())
            RoomsWindow->setObjectName("RoomsWindow");
        RoomsWindow->resize(789, 443);
        RoomsWindow->setStyleSheet(QString::fromUtf8("\n"
"* {\n"
"    font-family: \"Inter\", \"Segoe UI\", sans-serif;\n"
"}\n"
"\n"
"QMainWindow {\n"
"    background-color: #ffffff;\n"
"}\n"
"\n"
"QWidget#headerWidget {\n"
"    background-color: #ffffff;\n"
"    border-bottom: 1px solid #e0e0e0;\n"
"}\n"
"\n"
"QLabel#appTitle {\n"
"    font-size: 18px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"    padding: 16px 0px;\n"
"}\n"
"\n"
"QPushButton#homeButton, QPushButton#roomsButton, QPushButton#accountButton {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"    border-bottom: 3px solid transparent;\n"
"    color: #666666;\n"
"    font-size: 15px;\n"
"    font-weight: 500;\n"
"    padding: 12px 24px;\n"
"}\n"
"\n"
"QPushButton#homeButton:hover, QPushButton#roomsButton:hover, QPushButton#accountButton:hover {\n"
"    color: #000000;\n"
"    background-color: #f5f5f5;\n"
"}\n"
"\n"
"QPushButton#homeButton:checked, QPushButton#roomsButton:checked, QPushButton#accountButton:checked {\n"
"    color: #000000;\n"
"    border-bottom: 3px solid "
                        "#000000;\n"
"    font-weight: 600;\n"
"}\n"
"\n"
"QPushButton#userButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    border-radius: 4px;\n"
"    padding: 10px 18px;\n"
"    font-size: 14px;\n"
"    font-weight: 500;\n"
"}\n"
"\n"
"QPushButton#userButton:hover {\n"
"    background-color: #2c2c2c;\n"
"}\n"
"\n"
"QLabel#titleLabel {\n"
"    font-size: 32px;\n"
"    font-weight: 500;\n"
"    color: #000000;\n"
"}\n"
"\n"
"QLabel#subtitleLabel {\n"
"    font-size: 16px;\n"
"    color: #666666;\n"
"    font-weight: 400;\n"
"}\n"
"\n"
"QPushButton#createRoomButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    padding: 12px 24px;\n"
"    font-size: 16px;\n"
"    font-weight: 500;\n"
"}\n"
"\n"
"QPushButton#createRoomButton:hover {\n"
"    background-color: #333333;\n"
"}\n"
"\n"
"/* Room Cards */\n"
"QFrame#roomCard {\n"
"    background-color: #ffffff;\n"
"    border: 1px solid #d4d4d4;\n"
"}\n"
"\n"
"QLabel#roomName {\n"
"    "
                        "font-size: 18px;\n"
"    font-weight: 500;\n"
"    color: #000000;\n"
"}\n"
"\n"
"QLabel#roomStatus {\n"
"    font-size: 14px;\n"
"    color: #666666;\n"
"}\n"
"\n"
"QLabel#roomBadge {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    padding: 4px 12px;\n"
"    font-size: 12px;\n"
"    font-weight: 500;\n"
"}\n"
"\n"
"QLabel#roomInfo {\n"
"    font-size: 14px;\n"
"    color: #666666;\n"
"}\n"
"\n"
"QPushButton#manageButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    padding: 10px 20px;\n"
"    font-size: 14px;\n"
"    font-weight: 500;\n"
"}\n"
"\n"
"QPushButton#manageButton:hover {\n"
"    background-color: #333333;\n"
"}\n"
"\n"
"QScrollArea {\n"
"    border: none;\n"
"    background-color: #ffffff;\n"
"}\n"
"\n"
"QScrollArea > QWidget > QWidget {\n"
"    background-color: #ffffff;\n"
"}\n"
"\n"
"QWidget#contentWidget {\n"
"    background-color: #ffffff;\n"
"}\n"
"   "));
        centralwidget = new QWidget(RoomsWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        contentWidget = new QWidget(centralwidget);
        contentWidget->setObjectName("contentWidget");
        verticalLayout_2 = new QVBoxLayout(contentWidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(48, 32, 48, 32);
        headerWidget = new QWidget(contentWidget);
        headerWidget->setObjectName("headerWidget");
        headerWidget->setMinimumSize(QSize(0, 64));
        headerWidget->setMaximumSize(QSize(16777215, 64));
        horizontalLayout = new QHBoxLayout(headerWidget);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(24, 0, 24, 0);
        appTitle = new QLabel(headerWidget);
        appTitle->setObjectName("appTitle");

        horizontalLayout->addWidget(appTitle);

        horizontalSpacer = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        homeButton = new QPushButton(headerWidget);
        homeButton->setObjectName("homeButton");
        homeButton->setCheckable(true);

        horizontalLayout->addWidget(homeButton);

        roomsButton = new QPushButton(headerWidget);
        roomsButton->setObjectName("roomsButton");
        roomsButton->setCheckable(true);
        roomsButton->setChecked(true);

        horizontalLayout->addWidget(roomsButton);

        accountButton = new QPushButton(headerWidget);
        accountButton->setObjectName("accountButton");
        accountButton->setCheckable(true);

        horizontalLayout->addWidget(accountButton);


        verticalLayout_2->addWidget(headerWidget);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setSpacing(8);
        verticalLayout_3->setObjectName("verticalLayout_3");
        titleLabel = new QLabel(contentWidget);
        titleLabel->setObjectName("titleLabel");

        verticalLayout_3->addWidget(titleLabel);

        subtitleLabel = new QLabel(contentWidget);
        subtitleLabel->setObjectName("subtitleLabel");

        verticalLayout_3->addWidget(subtitleLabel);


        horizontalLayout_2->addLayout(verticalLayout_3);

        horizontalSpacer_3 = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);

        createRoomButton = new QPushButton(contentWidget);
        createRoomButton->setObjectName("createRoomButton");

        horizontalLayout_2->addWidget(createRoomButton);


        verticalLayout_2->addLayout(horizontalLayout_2);

        verticalSpacer = new QSpacerItem(20, 32, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        verticalLayout_2->addItem(verticalSpacer);

        roomsScrollArea = new QScrollArea(contentWidget);
        roomsScrollArea->setObjectName("roomsScrollArea");
        roomsScrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 693, 188));
        scrollAreaWidgetContents->setStyleSheet(QString::fromUtf8("QWidget#scrollAreaWidgetContents {\n"
"    background-color: #ffffff;\n"
"}"));
        roomsScrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout_2->addWidget(roomsScrollArea);


        verticalLayout->addWidget(contentWidget);

        RoomsWindow->setCentralWidget(centralwidget);

        retranslateUi(RoomsWindow);

        QMetaObject::connectSlotsByName(RoomsWindow);
    } // setupUi

    void retranslateUi(QMainWindow *RoomsWindow)
    {
        RoomsWindow->setWindowTitle(QCoreApplication::translate("RoomsWindow", "Auction Application - My Rooms", nullptr));
        appTitle->setText(QCoreApplication::translate("RoomsWindow", "Auction Application", nullptr));
        homeButton->setText(QCoreApplication::translate("RoomsWindow", "Home", nullptr));
        roomsButton->setText(QCoreApplication::translate("RoomsWindow", "Rooms", nullptr));
        accountButton->setText(QCoreApplication::translate("RoomsWindow", "Account", nullptr));
        titleLabel->setText(QCoreApplication::translate("RoomsWindow", "My Rooms", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("RoomsWindow", "Manage your auction rooms", nullptr));
        createRoomButton->setText(QCoreApplication::translate("RoomsWindow", "+ Create Room", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RoomsWindow: public Ui_RoomsWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ROOMS_WINDOW_H
