/********************************************************************************
** Form generated from reading UI file 'home_window.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOME_WINDOW_H
#define UI_HOME_WINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_HomeWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QWidget *headerWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *appTitle;
    QSpacerItem *horizontalSpacer;
    QPushButton *homeButton;
    QPushButton *roomsButton;
    QPushButton *accountButton;
    QWidget *contentWidget;
    QVBoxLayout *verticalLayout_2;
    QWidget *searchContainer;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *itemsModeButton;
    QPushButton *roomsModeButton;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *advancedButton;
    QHBoxLayout *horizontalLayout_4;
    QLineEdit *searchInput;
    QPushButton *searchButton;
    QWidget *advancedFiltersWidget;
    QHBoxLayout *horizontalLayout_5;
    QVBoxLayout *verticalLayout_4;
    QLabel *timeFilterLabel;
    QCheckBox *upcomingCheck;
    QCheckBox *liveCheck;
    QCheckBox *endedCheck;
    QVBoxLayout *verticalLayout_5;
    QLabel *statusFilterLabel;
    QCheckBox *publicCheck;
    QCheckBox *privateCheck;
    QSpacerItem *horizontalSpacer_5;
    QHBoxLayout *horizontalLayout_3;
    QLabel *sectionTitle;
    QSpacerItem *horizontalSpacer_4;
    QLabel *resultCount;
    QScrollArea *resultsScrollArea;
    QWidget *scrollAreaWidgetContents;

    void setupUi(QMainWindow *HomeWindow)
    {
        if (HomeWindow->objectName().isEmpty())
            HomeWindow->setObjectName("HomeWindow");
        HomeWindow->resize(1400, 900);
        HomeWindow->setStyleSheet(QString::fromUtf8("\n"
"* {\n"
"    font-family: \"Segoe UI\", Arial, sans-serif;\n"
"}\n"
"\n"
"QMainWindow {\n"
"    background-color: #ffffff;\n"
"}\n"
"\n"
"/* Navigation Bar */\n"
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
"    bord"
                        "er-bottom: 3px solid #000000;\n"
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
"/* Search Section */\n"
"QWidget#searchContainer {\n"
"    background-color: #ffffff;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 8px;\n"
"}\n"
"\n"
"QPushButton#itemsModeButton, QPushButton#roomsModeButton {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"    border-bottom: 2px solid transparent;\n"
"    color: #666666;\n"
"    font-size: 15px;\n"
"    font-weight: 500;\n"
"    padding: 10px 16px;\n"
"}\n"
"\n"
"QPushButton#itemsModeButton:hover, QPushButton#roomsModeButton:hover {\n"
"    color: #000000;\n"
"    background-color: #f5f5f5;\n"
"}\n"
"\n"
"QPushButton#itemsModeButton:checked, QPushButton#roo"
                        "msModeButton:checked {\n"
"    color: #000000;\n"
"    border-bottom: 2px solid #000000;\n"
"    background-color: transparent;\n"
"}\n"
"\n"
"QPushButton#advancedButton {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"    color: #000000;\n"
"    font-size: 14px;\n"
"    font-weight: 500;\n"
"    padding: 8px 12px;\n"
"}\n"
"\n"
"QPushButton#advancedButton:hover {\n"
"    background-color: #f5f5f5;\n"
"    border-radius: 4px;\n"
"}\n"
"\n"
"QPushButton#searchButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 12px 32px;\n"
"    font-size: 15px;\n"
"    font-weight: 600;\n"
"}\n"
"\n"
"QPushButton#searchButton:hover {\n"
"    background-color: #2c2c2c;\n"
"}\n"
"\n"
"QLineEdit#searchInput {\n"
"    background-color: #fafafa;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 6px;\n"
"    padding: 14px 16px;\n"
"    font-size: 15px;\n"
"    color: #000000;\n"
"}\n"
"\n"
"QLineEdit#searchInput:focus {\n"
" "
                        "   border: 2px solid #000000;\n"
"    background-color: #ffffff;\n"
"    padding: 13px 15px;\n"
"}\n"
"\n"
"/* Advanced Filters */\n"
"QWidget#advancedFiltersWidget {\n"
"    background-color: #fafafa;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 6px;\n"
"}\n"
"\n"
"QLabel#filterLabel {\n"
"    color: #000000;\n"
"    font-size: 13px;\n"
"    font-weight: 600;\n"
"}\n"
"\n"
"QCheckBox {\n"
"    color: #000000;\n"
"    font-size: 14px;\n"
"    spacing: 8px;\n"
"}\n"
"\n"
"QCheckBox::indicator {\n"
"    width: 18px;\n"
"    height: 18px;\n"
"    border-radius: 3px;\n"
"    border: 2px solid #bdbdbd;\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"    background-color: #000000;\n"
"    border-color: #000000;\n"
"}\n"
"\n"
"/* Content Area */\n"
"QLabel#sectionTitle {\n"
"    font-size: 24px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"}\n"
"\n"
"QLabel#resultCount {\n"
"    font-size: 14px;\n"
"    color: #757575;\n"
"}\n"
"\n"
"/* Scroll Area */\n"
"QScrollArea {\n"
"    border: none;\n"
""
                        "    background-color: #ffffff;\n"
"}\n"
"\n"
"QScrollBar:vertical {\n"
"    border: none;\n"
"    background-color: #f5f5f5;\n"
"    width: 10px;\n"
"    border-radius: 5px;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical {\n"
"    background-color: #bdbdbd;\n"
"    min-height: 20px;\n"
"    border-radius: 5px;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical:hover {\n"
"    background-color: #9e9e9e;\n"
"}\n"
"\n"
"QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {\n"
"    height: 0px;\n"
"}\n"
"   "));
        centralwidget = new QWidget(HomeWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        headerWidget = new QWidget(centralwidget);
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
        homeButton->setChecked(true);

        horizontalLayout->addWidget(homeButton);

        roomsButton = new QPushButton(headerWidget);
        roomsButton->setObjectName("roomsButton");
        roomsButton->setCheckable(true);

        horizontalLayout->addWidget(roomsButton);

        accountButton = new QPushButton(headerWidget);
        accountButton->setObjectName("accountButton");
        accountButton->setCheckable(true);

        horizontalLayout->addWidget(accountButton);


        verticalLayout->addWidget(headerWidget);

        contentWidget = new QWidget(centralwidget);
        contentWidget->setObjectName("contentWidget");
        verticalLayout_2 = new QVBoxLayout(contentWidget);
        verticalLayout_2->setSpacing(32);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(64, 40, 64, 40);
        searchContainer = new QWidget(contentWidget);
        searchContainer->setObjectName("searchContainer");
        verticalLayout_3 = new QVBoxLayout(searchContainer);
        verticalLayout_3->setSpacing(20);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(32, 28, 32, 28);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(16);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        itemsModeButton = new QPushButton(searchContainer);
        itemsModeButton->setObjectName("itemsModeButton");
        itemsModeButton->setCheckable(true);
        itemsModeButton->setChecked(true);

        horizontalLayout_2->addWidget(itemsModeButton);

        roomsModeButton = new QPushButton(searchContainer);
        roomsModeButton->setObjectName("roomsModeButton");
        roomsModeButton->setCheckable(true);

        horizontalLayout_2->addWidget(roomsModeButton);

        horizontalSpacer_3 = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);

        advancedButton = new QPushButton(searchContainer);
        advancedButton->setObjectName("advancedButton");

        horizontalLayout_2->addWidget(advancedButton);


        verticalLayout_3->addLayout(horizontalLayout_2);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(16);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        searchInput = new QLineEdit(searchContainer);
        searchInput->setObjectName("searchInput");

        horizontalLayout_4->addWidget(searchInput);

        searchButton = new QPushButton(searchContainer);
        searchButton->setObjectName("searchButton");

        horizontalLayout_4->addWidget(searchButton);


        verticalLayout_3->addLayout(horizontalLayout_4);

        advancedFiltersWidget = new QWidget(searchContainer);
        advancedFiltersWidget->setObjectName("advancedFiltersWidget");
        advancedFiltersWidget->setVisible(false);
        horizontalLayout_5 = new QHBoxLayout(advancedFiltersWidget);
        horizontalLayout_5->setSpacing(48);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        horizontalLayout_5->setContentsMargins(20, 20, 20, 20);
        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setSpacing(12);
        verticalLayout_4->setObjectName("verticalLayout_4");
        timeFilterLabel = new QLabel(advancedFiltersWidget);
        timeFilterLabel->setObjectName("timeFilterLabel");
        timeFilterLabel->setStyleSheet(QString::fromUtf8("font-weight: 600; font-size: 13px;"));

        verticalLayout_4->addWidget(timeFilterLabel);

        upcomingCheck = new QCheckBox(advancedFiltersWidget);
        upcomingCheck->setObjectName("upcomingCheck");

        verticalLayout_4->addWidget(upcomingCheck);

        liveCheck = new QCheckBox(advancedFiltersWidget);
        liveCheck->setObjectName("liveCheck");

        verticalLayout_4->addWidget(liveCheck);

        endedCheck = new QCheckBox(advancedFiltersWidget);
        endedCheck->setObjectName("endedCheck");

        verticalLayout_4->addWidget(endedCheck);


        horizontalLayout_5->addLayout(verticalLayout_4);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setSpacing(12);
        verticalLayout_5->setObjectName("verticalLayout_5");
        statusFilterLabel = new QLabel(advancedFiltersWidget);
        statusFilterLabel->setObjectName("statusFilterLabel");
        statusFilterLabel->setStyleSheet(QString::fromUtf8("font-weight: 600; font-size: 13px;"));

        verticalLayout_5->addWidget(statusFilterLabel);

        publicCheck = new QCheckBox(advancedFiltersWidget);
        publicCheck->setObjectName("publicCheck");

        verticalLayout_5->addWidget(publicCheck);

        privateCheck = new QCheckBox(advancedFiltersWidget);
        privateCheck->setObjectName("privateCheck");

        verticalLayout_5->addWidget(privateCheck);


        horizontalLayout_5->addLayout(verticalLayout_5);

        horizontalSpacer_5 = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_5);


        verticalLayout_3->addWidget(advancedFiltersWidget);


        verticalLayout_2->addWidget(searchContainer);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(16);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        sectionTitle = new QLabel(contentWidget);
        sectionTitle->setObjectName("sectionTitle");

        horizontalLayout_3->addWidget(sectionTitle);

        horizontalSpacer_4 = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_4);

        resultCount = new QLabel(contentWidget);
        resultCount->setObjectName("resultCount");

        horizontalLayout_3->addWidget(resultCount);


        verticalLayout_2->addLayout(horizontalLayout_3);

        resultsScrollArea = new QScrollArea(contentWidget);
        resultsScrollArea->setObjectName("resultsScrollArea");
        resultsScrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 1264, 500));
        scrollAreaWidgetContents->setStyleSheet(QString::fromUtf8("QWidget#scrollAreaWidgetContents {\n"
"    background-color: #ffffff;\n"
"}"));
        resultsScrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout_2->addWidget(resultsScrollArea);


        verticalLayout->addWidget(contentWidget);

        HomeWindow->setCentralWidget(centralwidget);

        retranslateUi(HomeWindow);

        QMetaObject::connectSlotsByName(HomeWindow);
    } // setupUi

    void retranslateUi(QMainWindow *HomeWindow)
    {
        HomeWindow->setWindowTitle(QCoreApplication::translate("HomeWindow", "Auction Application - Home", nullptr));
        appTitle->setText(QCoreApplication::translate("HomeWindow", "Auction Application", nullptr));
        homeButton->setText(QCoreApplication::translate("HomeWindow", "Home", nullptr));
        roomsButton->setText(QCoreApplication::translate("HomeWindow", "Rooms", nullptr));
        accountButton->setText(QCoreApplication::translate("HomeWindow", "Account", nullptr));
        itemsModeButton->setText(QCoreApplication::translate("HomeWindow", "Search by Items", nullptr));
        roomsModeButton->setText(QCoreApplication::translate("HomeWindow", "Search by Rooms", nullptr));
        advancedButton->setText(QCoreApplication::translate("HomeWindow", "Advanced \342\226\274", nullptr));
        searchInput->setPlaceholderText(QCoreApplication::translate("HomeWindow", "Search for auction items...", nullptr));
        searchButton->setText(QCoreApplication::translate("HomeWindow", "Search", nullptr));
        timeFilterLabel->setText(QCoreApplication::translate("HomeWindow", "Auction Time", nullptr));
        upcomingCheck->setText(QCoreApplication::translate("HomeWindow", "Upcoming", nullptr));
        liveCheck->setText(QCoreApplication::translate("HomeWindow", "Live", nullptr));
        endedCheck->setText(QCoreApplication::translate("HomeWindow", "Ended", nullptr));
        statusFilterLabel->setText(QCoreApplication::translate("HomeWindow", "Room Status", nullptr));
        publicCheck->setText(QCoreApplication::translate("HomeWindow", "Public", nullptr));
        privateCheck->setText(QCoreApplication::translate("HomeWindow", "Private", nullptr));
        sectionTitle->setText(QCoreApplication::translate("HomeWindow", "Auction Items", nullptr));
        resultCount->setText(QCoreApplication::translate("HomeWindow", "0 items", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HomeWindow: public Ui_HomeWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOME_WINDOW_H
