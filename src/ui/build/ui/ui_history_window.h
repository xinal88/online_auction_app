/********************************************************************************
** Form generated from reading UI file 'history_window.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HISTORY_WINDOW_H
#define UI_HISTORY_WINDOW_H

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

class Ui_HistoryWindow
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
    QWidget *filterWidget;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *allFilterButton;
    QPushButton *bidsFilterButton;
    QPushButton *roomsFilterButton;
    QPushButton *depositsFilterButton;
    QPushButton *redeemsFilterButton;
    QSpacerItem *horizontalSpacer_2;
    QWidget *historyContainer;

    void setupUi(QMainWindow *HistoryWindow)
    {
        if (HistoryWindow->objectName().isEmpty())
            HistoryWindow->setObjectName("HistoryWindow");
        HistoryWindow->resize(1400, 900);
        HistoryWindow->setStyleSheet(QString::fromUtf8("QMainWindow {\n"
"    background-color: #ffffff;\n"
"}\n"
"QWidget {\n"
"    font-family: 'Segoe UI', Arial, sans-serif;\n"
"}"));
        centralwidget = new QWidget(HistoryWindow);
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

        filterWidget = new QWidget(scrollAreaWidgetContents);
        filterWidget->setObjectName("filterWidget");
        filterWidget->setMaximumSize(QSize(900, 16777215));
        filterWidget->setStyleSheet(QString::fromUtf8("QWidget#filterWidget {\n"
"    background-color: transparent;\n"
"    border-bottom: 1px solid #e0e0e0;\n"
"    padding-bottom: 16px;\n"
"}\n"
"QPushButton {\n"
"    background-color: #ffffff;\n"
"    color: #000000;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 4px;\n"
"    padding: 10px 20px;\n"
"    font-size: 14px;\n"
"    font-weight: 500;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #f5f5f5;\n"
"}\n"
"QPushButton:checked {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border-color: #000000;\n"
"}"));
        horizontalLayout_2 = new QHBoxLayout(filterWidget);
        horizontalLayout_2->setSpacing(8);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 16);
        allFilterButton = new QPushButton(filterWidget);
        allFilterButton->setObjectName("allFilterButton");
        allFilterButton->setCheckable(true);
        allFilterButton->setChecked(true);
        allFilterButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_2->addWidget(allFilterButton);

        bidsFilterButton = new QPushButton(filterWidget);
        bidsFilterButton->setObjectName("bidsFilterButton");
        bidsFilterButton->setCheckable(true);
        bidsFilterButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_2->addWidget(bidsFilterButton);

        roomsFilterButton = new QPushButton(filterWidget);
        roomsFilterButton->setObjectName("roomsFilterButton");
        roomsFilterButton->setCheckable(true);
        roomsFilterButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_2->addWidget(roomsFilterButton);

        depositsFilterButton = new QPushButton(filterWidget);
        depositsFilterButton->setObjectName("depositsFilterButton");
        depositsFilterButton->setCheckable(true);
        depositsFilterButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_2->addWidget(depositsFilterButton);

        redeemsFilterButton = new QPushButton(filterWidget);
        redeemsFilterButton->setObjectName("redeemsFilterButton");
        redeemsFilterButton->setCheckable(true);
        redeemsFilterButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_2->addWidget(redeemsFilterButton);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);


        verticalLayout_3->addWidget(filterWidget);

        historyContainer = new QWidget(scrollAreaWidgetContents);
        historyContainer->setObjectName("historyContainer");
        historyContainer->setMaximumSize(QSize(900, 16777215));
        historyContainer->setStyleSheet(QString::fromUtf8("QWidget#historyContainer {\n"
"    background-color: transparent;\n"
"}"));

        verticalLayout_3->addWidget(historyContainer);

        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout->addWidget(scrollArea);

        HistoryWindow->setCentralWidget(centralwidget);

        retranslateUi(HistoryWindow);

        QMetaObject::connectSlotsByName(HistoryWindow);
    } // setupUi

    void retranslateUi(QMainWindow *HistoryWindow)
    {
        HistoryWindow->setWindowTitle(QCoreApplication::translate("HistoryWindow", "Auction Application - History", nullptr));
        appTitleLabel->setText(QCoreApplication::translate("HistoryWindow", "Auction Application", nullptr));
        homeButton->setText(QCoreApplication::translate("HistoryWindow", "Home", nullptr));
        roomsButton->setText(QCoreApplication::translate("HistoryWindow", "Rooms", nullptr));
        accountButton->setText(QCoreApplication::translate("HistoryWindow", "Account", nullptr));
        titleLabel->setText(QCoreApplication::translate("HistoryWindow", "Activity History", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("HistoryWindow", "View your auction and transaction history", nullptr));
        allFilterButton->setText(QCoreApplication::translate("HistoryWindow", "All", nullptr));
        bidsFilterButton->setText(QCoreApplication::translate("HistoryWindow", "Bids", nullptr));
        roomsFilterButton->setText(QCoreApplication::translate("HistoryWindow", "Rooms", nullptr));
        depositsFilterButton->setText(QCoreApplication::translate("HistoryWindow", "Deposits", nullptr));
        redeemsFilterButton->setText(QCoreApplication::translate("HistoryWindow", "Redeems", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HistoryWindow: public Ui_HistoryWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HISTORY_WINDOW_H
