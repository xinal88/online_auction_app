/********************************************************************************
** Form generated from reading UI file 'auction_room_buyer.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_AUCTION_ROOM_BUYER_H
#define UI_AUCTION_ROOM_BUYER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AuctionRoomBuyer
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QWidget *headerWidget;
    QVBoxLayout *verticalLayout_5;
    QWidget *navBar;
    QHBoxLayout *horizontalLayout_5;
    QLabel *appTitleLabel;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *homeNavButton;
    QPushButton *roomsNavButton;
    QPushButton *accountNavButton;
    QWidget *titleBar;
    QVBoxLayout *verticalLayout_8;
    QPushButton *exitButton;
    QLabel *roomTitleLabel;
    QHBoxLayout *mainHorizontalLayout;
    QWidget *leftPanel;
    QVBoxLayout *verticalLayout_2;
    QLabel *upcomingLabel;
    QListWidget *upcomingListWidget;
    QWidget *centerPanel;
    QVBoxLayout *verticalLayout_3;
    QWidget *timerWidget;
    QHBoxLayout *horizontalLayout_3;
    QLabel *timeRemainingLabel;
    QSpacerItem *horizontalSpacer;
    QLabel *timerLabel;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout_6;
    QLabel *itemImageLabel;
    QLabel *itemNameLabel;
    QLabel *itemDescLabel;
    QWidget *currentBidWidget;
    QVBoxLayout *verticalLayout_7;
    QLabel *currentBidTitleLabel;
    QLabel *currentBidLabel;
    QLabel *highestBidderLabel;
    QHBoxLayout *bidInputLayout;
    QLineEdit *bidAmountLineEdit;
    QPushButton *placeBidButton;
    QWidget *quickBidContainer;
    QHBoxLayout *quickBidLayout;
    QPushButton *buyNowButton;
    QSpacerItem *verticalSpacer;
    QWidget *rightPanel;
    QVBoxLayout *verticalLayout_4;
    QLabel *activityLabel;
    QTextEdit *activityTextEdit;
    QWidget *chatInputWidget;
    QHBoxLayout *horizontalLayout_4;
    QLineEdit *messageLineEdit;
    QPushButton *sendButton;

    void setupUi(QMainWindow *AuctionRoomBuyer)
    {
        if (AuctionRoomBuyer->objectName().isEmpty())
            AuctionRoomBuyer->setObjectName("AuctionRoomBuyer");
        AuctionRoomBuyer->resize(1400, 900);
        AuctionRoomBuyer->setStyleSheet(QString::fromUtf8("QMainWindow {\n"
"    background-color: #f9f9f9;\n"
"}\n"
"QWidget {\n"
"    font-family: 'Segoe UI', Arial, sans-serif;\n"
"}"));
        centralwidget = new QWidget(AuctionRoomBuyer);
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
"    border-bottom: 3px solid transparent;\n"
"}\n"
"QPushButton {\n"
"    background-color: transparent;\n"
"    color: #666666;\n"
"    border: none;\n"
"    border-bottom: 3px solid transparent;\n"
"    padding: 12px 24px;\n"
"    font-size: 15px;\n"
"    font-weight: 500;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #f5f5f5;\n"
"    color: #000000;\n"
"}\n"
"QPushButton[active=\"true\"] {\n"
"    color: #000000;\n"
"    border-bottom: 3px solid #000000;\n"
"    font-weight: 600;\n"
"}\n"
"QPushButton#exitButton {\n"
"    background-color: transparent;\n"
"    color: #666666;\n"
"    border: none;\n"
"    border-bottom: none;\n"
"    text-align: left;\n"
"    padding: 8px 0px;\n"
"    font-size: 13px;\n"
"}\n"
"QPushButton#exitButton:hover {\n"
"    color: #000000;\n"
"    background-color: transparent;\n"
"}\n"
"QLabel#roomTitleLabel"
                        " {\n"
"    font-size: 20px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"    padding: 0px;\n"
"}"));
        verticalLayout_5 = new QVBoxLayout(headerWidget);
        verticalLayout_5->setSpacing(0);
        verticalLayout_5->setObjectName("verticalLayout_5");
        verticalLayout_5->setContentsMargins(0, 0, 0, 0);
        navBar = new QWidget(headerWidget);
        navBar->setObjectName("navBar");
        horizontalLayout_5 = new QHBoxLayout(navBar);
        horizontalLayout_5->setSpacing(0);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        horizontalLayout_5->setContentsMargins(24, 0, 24, 0);
        appTitleLabel = new QLabel(navBar);
        appTitleLabel->setObjectName("appTitleLabel");
        appTitleLabel->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    font-size: 18px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"    padding: 16px 0px;\n"
"}"));

        horizontalLayout_5->addWidget(appTitleLabel);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_2);

        homeNavButton = new QPushButton(navBar);
        homeNavButton->setObjectName("homeNavButton");
        homeNavButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_5->addWidget(homeNavButton);

        roomsNavButton = new QPushButton(navBar);
        roomsNavButton->setObjectName("roomsNavButton");
        roomsNavButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_5->addWidget(roomsNavButton);

        accountNavButton = new QPushButton(navBar);
        accountNavButton->setObjectName("accountNavButton");
        accountNavButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_5->addWidget(accountNavButton);


        verticalLayout_5->addWidget(navBar);

        titleBar = new QWidget(headerWidget);
        titleBar->setObjectName("titleBar");
        titleBar->setStyleSheet(QString::fromUtf8("QWidget#titleBar {\n"
"    background-color: #ffffff;\n"
"    padding: 16px 24px;\n"
"}"));
        verticalLayout_8 = new QVBoxLayout(titleBar);
        verticalLayout_8->setSpacing(8);
        verticalLayout_8->setObjectName("verticalLayout_8");
        verticalLayout_8->setContentsMargins(24, 12, 24, 12);
        exitButton = new QPushButton(titleBar);
        exitButton->setObjectName("exitButton");
        exitButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        verticalLayout_8->addWidget(exitButton);

        roomTitleLabel = new QLabel(titleBar);
        roomTitleLabel->setObjectName("roomTitleLabel");

        verticalLayout_8->addWidget(roomTitleLabel);


        verticalLayout_5->addWidget(titleBar);


        verticalLayout->addWidget(headerWidget);

        mainHorizontalLayout = new QHBoxLayout();
        mainHorizontalLayout->setSpacing(0);
        mainHorizontalLayout->setObjectName("mainHorizontalLayout");
        leftPanel = new QWidget(centralwidget);
        leftPanel->setObjectName("leftPanel");
        leftPanel->setMinimumSize(QSize(280, 0));
        leftPanel->setMaximumSize(QSize(280, 16777215));
        leftPanel->setStyleSheet(QString::fromUtf8("QWidget#leftPanel {\n"
"    background-color: #ffffff;\n"
"    border-right: 1px solid #e0e0e0;\n"
"}\n"
"QLabel#upcomingLabel {\n"
"    font-size: 16px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"    padding: 16px;\n"
"    background-color: #ffffff;\n"
"    border-bottom: 1px solid #e0e0e0;\n"
"}\n"
"QListWidget {\n"
"    background-color: #ffffff;\n"
"    border: none;\n"
"    padding: 0px;\n"
"    color: #000000;\n"
"    font-size: 13px;\n"
"}\n"
"QListWidget::item {\n"
"    padding: 16px;\n"
"    border-bottom: 1px solid #f0f0f0;\n"
"    min-height: 60px;\n"
"}\n"
"QListWidget::item:hover {\n"
"    background-color: #f9f9f9;\n"
"}"));
        verticalLayout_2 = new QVBoxLayout(leftPanel);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        upcomingLabel = new QLabel(leftPanel);
        upcomingLabel->setObjectName("upcomingLabel");

        verticalLayout_2->addWidget(upcomingLabel);

        upcomingListWidget = new QListWidget(leftPanel);
        upcomingListWidget->setObjectName("upcomingListWidget");

        verticalLayout_2->addWidget(upcomingListWidget);


        mainHorizontalLayout->addWidget(leftPanel);

        centerPanel = new QWidget(centralwidget);
        centerPanel->setObjectName("centerPanel");
        centerPanel->setStyleSheet(QString::fromUtf8("QWidget#centerPanel {\n"
"    background-color: #ffffff;\n"
"    border-right: 1px solid #e0e0e0;\n"
"}"));
        verticalLayout_3 = new QVBoxLayout(centerPanel);
        verticalLayout_3->setSpacing(0);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        timerWidget = new QWidget(centerPanel);
        timerWidget->setObjectName("timerWidget");
        timerWidget->setMinimumSize(QSize(0, 60));
        timerWidget->setStyleSheet(QString::fromUtf8("QWidget#timerWidget {\n"
"    background-color: #ffffff;\n"
"    border-bottom: 1px solid #e0e0e0;\n"
"}\n"
"QLabel {\n"
"    color: #000000;\n"
"    font-size: 14px;\n"
"}\n"
"QLabel#timerLabel {\n"
"    font-size: 28px;\n"
"    font-weight: 700;\n"
"    color: #000000;\n"
"}"));
        horizontalLayout_3 = new QHBoxLayout(timerWidget);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        horizontalLayout_3->setContentsMargins(24, 16, 24, 16);
        timeRemainingLabel = new QLabel(timerWidget);
        timeRemainingLabel->setObjectName("timeRemainingLabel");

        horizontalLayout_3->addWidget(timeRemainingLabel);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer);

        timerLabel = new QLabel(timerWidget);
        timerLabel->setObjectName("timerLabel");

        horizontalLayout_3->addWidget(timerLabel);


        verticalLayout_3->addWidget(timerWidget);

        scrollArea = new QScrollArea(centerPanel);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setWidgetResizable(true);
        scrollArea->setStyleSheet(QString::fromUtf8("QScrollArea {\n"
"    border: none;\n"
"    background-color: #ffffff;\n"
"}"));
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 816, 762));
        verticalLayout_6 = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout_6->setSpacing(24);
        verticalLayout_6->setObjectName("verticalLayout_6");
        verticalLayout_6->setContentsMargins(24, 24, 24, 24);
        itemImageLabel = new QLabel(scrollAreaWidgetContents);
        itemImageLabel->setObjectName("itemImageLabel");
        itemImageLabel->setMinimumSize(QSize(0, 400));
        itemImageLabel->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: #f5f5f5;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 8px;\n"
"}"));
        itemImageLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_6->addWidget(itemImageLabel);

        itemNameLabel = new QLabel(scrollAreaWidgetContents);
        itemNameLabel->setObjectName("itemNameLabel");
        itemNameLabel->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    font-size: 20px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"}"));

        verticalLayout_6->addWidget(itemNameLabel);

        itemDescLabel = new QLabel(scrollAreaWidgetContents);
        itemDescLabel->setObjectName("itemDescLabel");
        itemDescLabel->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    color: #666666;\n"
"    font-size: 14px;\n"
"    line-height: 1.5;\n"
"}"));
        itemDescLabel->setWordWrap(true);

        verticalLayout_6->addWidget(itemDescLabel);

        currentBidWidget = new QWidget(scrollAreaWidgetContents);
        currentBidWidget->setObjectName("currentBidWidget");
        currentBidWidget->setStyleSheet(QString::fromUtf8("QWidget#currentBidWidget {\n"
"    background-color: #f9f9f9;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 8px;\n"
"    padding: 24px;\n"
"}\n"
"QLabel#currentBidTitleLabel {\n"
"    font-size: 13px;\n"
"    color: #666666;\n"
"    font-weight: 500;\n"
"}\n"
"QLabel#currentBidLabel {\n"
"    font-size: 36px;\n"
"    font-weight: 700;\n"
"    color: #000000;\n"
"}\n"
"QLabel#highestBidderLabel {\n"
"    font-size: 13px;\n"
"    color: #666666;\n"
"}"));
        verticalLayout_7 = new QVBoxLayout(currentBidWidget);
        verticalLayout_7->setSpacing(8);
        verticalLayout_7->setObjectName("verticalLayout_7");
        currentBidTitleLabel = new QLabel(currentBidWidget);
        currentBidTitleLabel->setObjectName("currentBidTitleLabel");

        verticalLayout_7->addWidget(currentBidTitleLabel);

        currentBidLabel = new QLabel(currentBidWidget);
        currentBidLabel->setObjectName("currentBidLabel");

        verticalLayout_7->addWidget(currentBidLabel);

        highestBidderLabel = new QLabel(currentBidWidget);
        highestBidderLabel->setObjectName("highestBidderLabel");

        verticalLayout_7->addWidget(highestBidderLabel);


        verticalLayout_6->addWidget(currentBidWidget);

        bidInputLayout = new QHBoxLayout();
        bidInputLayout->setSpacing(12);
        bidInputLayout->setObjectName("bidInputLayout");
        bidAmountLineEdit = new QLineEdit(scrollAreaWidgetContents);
        bidAmountLineEdit->setObjectName("bidAmountLineEdit");
        bidAmountLineEdit->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"    background-color: #ffffff;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 6px;\n"
"    padding: 14px;\n"
"    font-size: 15px;\n"
"    color: #000000;\n"
"}\n"
"QLineEdit:focus {\n"
"    border: 2px solid #000000;\n"
"    padding: 13px;\n"
"}"));

        bidInputLayout->addWidget(bidAmountLineEdit);

        placeBidButton = new QPushButton(scrollAreaWidgetContents);
        placeBidButton->setObjectName("placeBidButton");
        placeBidButton->setMinimumSize(QSize(120, 0));
        placeBidButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 14px 24px;\n"
"    font-size: 15px;\n"
"    font-weight: 600;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #2c2c2c;\n"
"}\n"
"QPushButton:disabled {\n"
"    background-color: #cccccc;\n"
"    color: #666666;\n"
"}"));
        placeBidButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        bidInputLayout->addWidget(placeBidButton);


        verticalLayout_6->addLayout(bidInputLayout);

        quickBidContainer = new QWidget(scrollAreaWidgetContents);
        quickBidContainer->setObjectName("quickBidContainer");
        quickBidContainer->setStyleSheet(QString::fromUtf8("QWidget#quickBidContainer {\n"
"    background-color: transparent;\n"
"}"));
        quickBidLayout = new QHBoxLayout(quickBidContainer);
        quickBidLayout->setSpacing(8);
        quickBidLayout->setObjectName("quickBidLayout");
        quickBidLayout->setContentsMargins(0, 0, 0, 0);

        verticalLayout_6->addWidget(quickBidContainer);

        buyNowButton = new QPushButton(scrollAreaWidgetContents);
        buyNowButton->setObjectName("buyNowButton");
        buyNowButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #ffffff;\n"
"    color: #000000;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 6px;\n"
"    padding: 16px;\n"
"    font-size: 15px;\n"
"    font-weight: 600;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #f5f5f5;\n"
"    border-color: #000000;\n"
"}\n"
"QPushButton:disabled {\n"
"    background-color: #f5f5f5;\n"
"    color: #cccccc;\n"
"    border-color: #e0e0e0;\n"
"}"));
        buyNowButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        verticalLayout_6->addWidget(buyNowButton);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_6->addItem(verticalSpacer);

        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout_3->addWidget(scrollArea);


        mainHorizontalLayout->addWidget(centerPanel);

        rightPanel = new QWidget(centralwidget);
        rightPanel->setObjectName("rightPanel");
        rightPanel->setMinimumSize(QSize(300, 0));
        rightPanel->setMaximumSize(QSize(300, 16777215));
        rightPanel->setStyleSheet(QString::fromUtf8("QWidget#rightPanel {\n"
"    background-color: #ffffff;\n"
"}\n"
"QLabel#activityLabel {\n"
"    font-size: 16px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"    padding: 16px;\n"
"    background-color: #ffffff;\n"
"    border-bottom: 1px solid #e0e0e0;\n"
"}\n"
"QTextEdit {\n"
"    background-color: #ffffff;\n"
"    border: none;\n"
"    padding: 16px;\n"
"    color: #000000;\n"
"    font-size: 13px;\n"
"}\n"
"QLineEdit#messageLineEdit {\n"
"    background-color: #ffffff;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 0px;\n"
"    padding: 12px;\n"
"    font-size: 14px;\n"
"    color: #000000;\n"
"}\n"
"QLineEdit#messageLineEdit:focus {\n"
"    border: 1px solid #000000;\n"
"}"));
        verticalLayout_4 = new QVBoxLayout(rightPanel);
        verticalLayout_4->setSpacing(0);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(0, 0, 0, 0);
        activityLabel = new QLabel(rightPanel);
        activityLabel->setObjectName("activityLabel");

        verticalLayout_4->addWidget(activityLabel);

        activityTextEdit = new QTextEdit(rightPanel);
        activityTextEdit->setObjectName("activityTextEdit");
        activityTextEdit->setReadOnly(true);

        verticalLayout_4->addWidget(activityTextEdit);

        chatInputWidget = new QWidget(rightPanel);
        chatInputWidget->setObjectName("chatInputWidget");
        chatInputWidget->setMinimumSize(QSize(0, 60));
        chatInputWidget->setStyleSheet(QString::fromUtf8("QWidget#chatInputWidget {\n"
"    background-color: #ffffff;\n"
"    border-top: 1px solid #e0e0e0;\n"
"}"));
        horizontalLayout_4 = new QHBoxLayout(chatInputWidget);
        horizontalLayout_4->setSpacing(8);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        horizontalLayout_4->setContentsMargins(16, 12, 16, 12);
        messageLineEdit = new QLineEdit(chatInputWidget);
        messageLineEdit->setObjectName("messageLineEdit");

        horizontalLayout_4->addWidget(messageLineEdit);

        sendButton = new QPushButton(chatInputWidget);
        sendButton->setObjectName("sendButton");
        sendButton->setMinimumSize(QSize(40, 40));
        sendButton->setMaximumSize(QSize(40, 40));
        sendButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    border-radius: 4px;\n"
"    padding: 8px;\n"
"}\n"
"QPushButton:hover {\n"
"    background-color: #2c2c2c;\n"
"}\n"
"QPushButton:disabled {\n"
"    background-color: #cccccc;\n"
"}"));
        sendButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));

        horizontalLayout_4->addWidget(sendButton);


        verticalLayout_4->addWidget(chatInputWidget);


        mainHorizontalLayout->addWidget(rightPanel);


        verticalLayout->addLayout(mainHorizontalLayout);

        AuctionRoomBuyer->setCentralWidget(centralwidget);

        retranslateUi(AuctionRoomBuyer);

        QMetaObject::connectSlotsByName(AuctionRoomBuyer);
    } // setupUi

    void retranslateUi(QMainWindow *AuctionRoomBuyer)
    {
        AuctionRoomBuyer->setWindowTitle(QCoreApplication::translate("AuctionRoomBuyer", "Auction Room - Buyer View", nullptr));
        appTitleLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "Auction Application", nullptr));
        homeNavButton->setText(QCoreApplication::translate("AuctionRoomBuyer", "Home", nullptr));
        roomsNavButton->setText(QCoreApplication::translate("AuctionRoomBuyer", "Rooms", nullptr));
        accountNavButton->setText(QCoreApplication::translate("AuctionRoomBuyer", "Account", nullptr));
        exitButton->setText(QCoreApplication::translate("AuctionRoomBuyer", "\342\206\220 Exit Room", nullptr));
        roomTitleLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "Luxury Watches Auction", nullptr));
        upcomingLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "Upcoming Items", nullptr));
        timeRemainingLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "\342\217\261 Time Remaining", nullptr));
        timerLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "2:09", nullptr));
        itemImageLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "[Item Image]", nullptr));
        itemNameLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "Vintage Rolex Submariner", nullptr));
        itemDescLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "Classic Rolex Submariner from 1968 in excellent condition. Includes original box and papers.", nullptr));
        currentBidTitleLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "Current Bid", nullptr));
        currentBidLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "$ 8,500", nullptr));
        highestBidderLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "Highest bidder: user123", nullptr));
        bidAmountLineEdit->setPlaceholderText(QCoreApplication::translate("AuctionRoomBuyer", "Min: $8,510", nullptr));
        placeBidButton->setText(QCoreApplication::translate("AuctionRoomBuyer", "Place Bid", nullptr));
        buyNowButton->setText(QCoreApplication::translate("AuctionRoomBuyer", "Buy Now - $12,000", nullptr));
        activityLabel->setText(QCoreApplication::translate("AuctionRoomBuyer", "\360\237\222\254 Activity", nullptr));
        messageLineEdit->setPlaceholderText(QCoreApplication::translate("AuctionRoomBuyer", "Type a message...", nullptr));
        sendButton->setText(QCoreApplication::translate("AuctionRoomBuyer", "\342\236\244", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AuctionRoomBuyer: public Ui_AuctionRoomBuyer {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_AUCTION_ROOM_BUYER_H
