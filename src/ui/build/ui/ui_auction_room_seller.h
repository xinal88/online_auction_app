/********************************************************************************
** Form generated from reading UI file 'auction_room_seller.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_AUCTION_ROOM_SELLER_H
#define UI_AUCTION_ROOM_SELLER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AuctionRoomSeller
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QPushButton *backButton;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *verticalLayout_5;
    QLabel *roomTitleLabel;
    QLabel *subtitleLabel;
    QSpacerItem *horizontalSpacer;
    QPushButton *privateButton;
    QPushButton *startAuctionButton;
    QHBoxLayout *statsLayout;
    QWidget *totalItemsWidget;
    QVBoxLayout *verticalLayout_2;
    QLabel *totalItemsLabelText;
    QLabel *totalItemsLabel;
    QWidget *pendingItemsWidget;
    QVBoxLayout *verticalLayout_3;
    QLabel *pendingItemsLabelText;
    QLabel *pendingItemsLabel;
    QWidget *statusWidget;
    QVBoxLayout *verticalLayout_4;
    QLabel *statusLabelText;
    QLabel *statusLabel;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *queueLabel;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *addItemButton;
    QListWidget *itemsListWidget;

    void setupUi(QMainWindow *AuctionRoomSeller)
    {
        if (AuctionRoomSeller->objectName().isEmpty())
            AuctionRoomSeller->setObjectName("AuctionRoomSeller");
        AuctionRoomSeller->resize(1200, 800);
        AuctionRoomSeller->setStyleSheet(QString::fromUtf8("\n"
"* {\n"
"    font-family: \"Segoe UI\", Arial, sans-serif;\n"
"}\n"
"\n"
"QMainWindow {\n"
"    background-color: #ffffff;\n"
"}\n"
"\n"
"QPushButton#backButton {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"    color: #757575;\n"
"    font-size: 14px;\n"
"    padding: 8px 0px;\n"
"    text-align: left;\n"
"}\n"
"\n"
"QPushButton#backButton:hover {\n"
"    color: #000000;\n"
"}\n"
"\n"
"QLabel#roomTitleLabel {\n"
"    font-size: 28px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"}\n"
"\n"
"QLabel#subtitleLabel {\n"
"    font-size: 14px;\n"
"    color: #757575;\n"
"    font-weight: 400;\n"
"}\n"
"\n"
"QWidget#statsContainer {\n"
"    background-color: #fafafa;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 8px;\n"
"}\n"
"\n"
"QLabel#statLabel {\n"
"    font-size: 12px;\n"
"    color: #757575;\n"
"    font-weight: 500;\n"
"}\n"
"\n"
"QLabel#statValue {\n"
"    font-size: 32px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"}\n"
"\n"
"QLabel#queueLabel {\n"
"    "
                        "font-size: 18px;\n"
"    font-weight: 600;\n"
"    color: #000000;\n"
"}\n"
"\n"
"QPushButton#privateButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 10px 20px;\n"
"    font-size: 14px;\n"
"    font-weight: 600;\n"
"}\n"
"\n"
"QPushButton#privateButton:hover {\n"
"    background-color: #2c2c2c;\n"
"}\n"
"\n"
"QPushButton#startAuctionButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 12px 28px;\n"
"    font-size: 15px;\n"
"    font-weight: 600;\n"
"}\n"
"\n"
"QPushButton#startAuctionButton:hover {\n"
"    background-color: #2c2c2c;\n"
"}\n"
"\n"
"QPushButton#addItemButton {\n"
"    background-color: #000000;\n"
"    color: #ffffff;\n"
"    border: none;\n"
"    border-radius: 6px;\n"
"    padding: 10px 24px;\n"
"    font-size: 14px;\n"
"    font-weight: 600;\n"
"}\n"
"\n"
"QPushButton#addItemButton:hover {\n"
"    background-color: #2c2c2c;\n"
""
                        "}\n"
"\n"
"QListWidget {\n"
"    background-color: #ffffff;\n"
"    border: none;\n"
"    outline: none;\n"
"}\n"
"\n"
"QListWidget::item {\n"
"    background-color: transparent;\n"
"    border: none;\n"
"    padding: 8px 0px;\n"
"}\n"
"\n"
"QListWidget::item:selected {\n"
"    background-color: transparent;\n"
"}\n"
"   "));
        centralwidget = new QWidget(AuctionRoomSeller);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setSpacing(24);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(48, 32, 48, 32);
        backButton = new QPushButton(centralwidget);
        backButton->setObjectName("backButton");

        verticalLayout->addWidget(backButton);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(16);
        horizontalLayout->setObjectName("horizontalLayout");
        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setSpacing(4);
        verticalLayout_5->setObjectName("verticalLayout_5");
        roomTitleLabel = new QLabel(centralwidget);
        roomTitleLabel->setObjectName("roomTitleLabel");

        verticalLayout_5->addWidget(roomTitleLabel);

        subtitleLabel = new QLabel(centralwidget);
        subtitleLabel->setObjectName("subtitleLabel");

        verticalLayout_5->addWidget(subtitleLabel);


        horizontalLayout->addLayout(verticalLayout_5);

        horizontalSpacer = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        privateButton = new QPushButton(centralwidget);
        privateButton->setObjectName("privateButton");

        horizontalLayout->addWidget(privateButton);

        startAuctionButton = new QPushButton(centralwidget);
        startAuctionButton->setObjectName("startAuctionButton");

        horizontalLayout->addWidget(startAuctionButton);


        verticalLayout->addLayout(horizontalLayout);

        statsLayout = new QHBoxLayout();
        statsLayout->setSpacing(24);
        statsLayout->setObjectName("statsLayout");
        totalItemsWidget = new QWidget(centralwidget);
        totalItemsWidget->setObjectName("totalItemsWidget");
        totalItemsWidget->setMinimumSize(QSize(200, 100));
        totalItemsWidget->setStyleSheet(QString::fromUtf8("QWidget#totalItemsWidget {\n"
"    background-color: #fafafa;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 8px;\n"
"}"));
        verticalLayout_2 = new QVBoxLayout(totalItemsWidget);
        verticalLayout_2->setSpacing(8);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(20, 20, 20, 20);
        totalItemsLabelText = new QLabel(totalItemsWidget);
        totalItemsLabelText->setObjectName("totalItemsLabelText");
        totalItemsLabelText->setStyleSheet(QString::fromUtf8("font-size: 12px; color: #757575; font-weight: 500;"));

        verticalLayout_2->addWidget(totalItemsLabelText);

        totalItemsLabel = new QLabel(totalItemsWidget);
        totalItemsLabel->setObjectName("totalItemsLabel");
        totalItemsLabel->setStyleSheet(QString::fromUtf8("font-size: 32px; font-weight: 600; color: #000000;"));

        verticalLayout_2->addWidget(totalItemsLabel);


        statsLayout->addWidget(totalItemsWidget);

        pendingItemsWidget = new QWidget(centralwidget);
        pendingItemsWidget->setObjectName("pendingItemsWidget");
        pendingItemsWidget->setMinimumSize(QSize(200, 100));
        pendingItemsWidget->setStyleSheet(QString::fromUtf8("QWidget#pendingItemsWidget {\n"
"    background-color: #fafafa;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 8px;\n"
"}"));
        verticalLayout_3 = new QVBoxLayout(pendingItemsWidget);
        verticalLayout_3->setSpacing(8);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(20, 20, 20, 20);
        pendingItemsLabelText = new QLabel(pendingItemsWidget);
        pendingItemsLabelText->setObjectName("pendingItemsLabelText");
        pendingItemsLabelText->setStyleSheet(QString::fromUtf8("font-size: 12px; color: #757575; font-weight: 500;"));

        verticalLayout_3->addWidget(pendingItemsLabelText);

        pendingItemsLabel = new QLabel(pendingItemsWidget);
        pendingItemsLabel->setObjectName("pendingItemsLabel");
        pendingItemsLabel->setStyleSheet(QString::fromUtf8("font-size: 32px; font-weight: 600; color: #000000;"));

        verticalLayout_3->addWidget(pendingItemsLabel);


        statsLayout->addWidget(pendingItemsWidget);

        statusWidget = new QWidget(centralwidget);
        statusWidget->setObjectName("statusWidget");
        statusWidget->setMinimumSize(QSize(200, 100));
        statusWidget->setStyleSheet(QString::fromUtf8("QWidget#statusWidget {\n"
"    background-color: #fafafa;\n"
"    border: 1px solid #e0e0e0;\n"
"    border-radius: 8px;\n"
"}"));
        verticalLayout_4 = new QVBoxLayout(statusWidget);
        verticalLayout_4->setSpacing(8);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(20, 20, 20, 20);
        statusLabelText = new QLabel(statusWidget);
        statusLabelText->setObjectName("statusLabelText");
        statusLabelText->setStyleSheet(QString::fromUtf8("font-size: 12px; color: #757575; font-weight: 500;"));

        verticalLayout_4->addWidget(statusLabelText);

        statusLabel = new QLabel(statusWidget);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setStyleSheet(QString::fromUtf8("font-size: 32px; font-weight: 600; color: #000000;"));

        verticalLayout_4->addWidget(statusLabel);


        statsLayout->addWidget(statusWidget);

        horizontalSpacer_2 = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        statsLayout->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(statsLayout);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(16);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        queueLabel = new QLabel(centralwidget);
        queueLabel->setObjectName("queueLabel");

        horizontalLayout_3->addWidget(queueLabel);

        horizontalSpacer_3 = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);

        addItemButton = new QPushButton(centralwidget);
        addItemButton->setObjectName("addItemButton");

        horizontalLayout_3->addWidget(addItemButton);


        verticalLayout->addLayout(horizontalLayout_3);

        itemsListWidget = new QListWidget(centralwidget);
        itemsListWidget->setObjectName("itemsListWidget");
        itemsListWidget->setSpacing(12);

        verticalLayout->addWidget(itemsListWidget);

        AuctionRoomSeller->setCentralWidget(centralwidget);

        retranslateUi(AuctionRoomSeller);

        QMetaObject::connectSlotsByName(AuctionRoomSeller);
    } // setupUi

    void retranslateUi(QMainWindow *AuctionRoomSeller)
    {
        AuctionRoomSeller->setWindowTitle(QCoreApplication::translate("AuctionRoomSeller", "Auction Room - Seller Dashboard", nullptr));
        backButton->setText(QCoreApplication::translate("AuctionRoomSeller", "\342\206\220 Back to Rooms", nullptr));
        roomTitleLabel->setText(QCoreApplication::translate("AuctionRoomSeller", "My Collectibles Auction", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("AuctionRoomSeller", "Seller Dashboard", nullptr));
        privateButton->setText(QCoreApplication::translate("AuctionRoomSeller", "\360\237\224\222 Private Room", nullptr));
        startAuctionButton->setText(QCoreApplication::translate("AuctionRoomSeller", "\342\226\266 Start Auction", nullptr));
        totalItemsLabelText->setText(QCoreApplication::translate("AuctionRoomSeller", "Total Items", nullptr));
        totalItemsLabel->setText(QCoreApplication::translate("AuctionRoomSeller", "1", nullptr));
        pendingItemsLabelText->setText(QCoreApplication::translate("AuctionRoomSeller", "Pending Items", nullptr));
        pendingItemsLabel->setText(QCoreApplication::translate("AuctionRoomSeller", "1", nullptr));
        statusLabelText->setText(QCoreApplication::translate("AuctionRoomSeller", "Status", nullptr));
        statusLabel->setText(QCoreApplication::translate("AuctionRoomSeller", "Idle", nullptr));
        queueLabel->setText(QCoreApplication::translate("AuctionRoomSeller", "Auction Items Queue", nullptr));
        addItemButton->setText(QCoreApplication::translate("AuctionRoomSeller", "+ Add Item", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AuctionRoomSeller: public Ui_AuctionRoomSeller {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_AUCTION_ROOM_SELLER_H
