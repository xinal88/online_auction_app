#include "auction_room_buyer.h"
#include "ui_auction_room_buyer.h"
#include "../common/custom_dialog.h"
#include <QPushButton>
#include <QHBoxLayout>
#include <QScrollBar>
#include <QListWidgetItem>
#include <QBrush>
#include <QColor>
#include <QNetworkReply>
#include <QPixmap>

AuctionRoomBuyer::AuctionRoomBuyer(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::AuctionRoomBuyer)
    , m_countdownTimer(nullptr)
    , m_networkManager(nullptr)
    , m_remainingSeconds(0)
    , m_currentBid(0.0)
    , m_warningShown(false)
{
    ui->setupUi(this);
    setupConnections();
    setupQuickBidButtons();

    // Initialize timer
    m_countdownTimer = new QTimer(this);
    connect(m_countdownTimer, &QTimer::timeout, this, &AuctionRoomBuyer::onTimerTick);

    // Initialize network manager for image loading
    m_networkManager = new QNetworkAccessManager(this);
    
    // Add sample upcoming items with detailed info
    QListWidgetItem *item1 = new QListWidgetItem(ui->upcomingListWidget);
    item1->setText("2  Omega Speedmaster Professional\n    Starting: $6,500 • In 5 min");
    item1->setForeground(QBrush(QColor("#000000")));
    
    QListWidgetItem *item2 = new QListWidgetItem(ui->upcomingListWidget);
    item2->setText("3  Patek Philippe Calatrava\n    Starting: $15,000 • In 12 min");
    item2->setForeground(QBrush(QColor("#000000")));
    
    QListWidgetItem *item3 = new QListWidgetItem(ui->upcomingListWidget);
    item3->setText("4  Tag Heuer Monaco\n    Starting: $4,200 • In 18 min");
    item3->setForeground(QBrush(QColor("#000000")));
    
    // Add sample activity messages
    addActivityMessage("System  14:15\nAuction started for Vintage Rolex Submariner");
    addActivityMessage("user123  14:16\nBeautiful piece!");
    addActivityMessage("System  14:30\nNew bid: $8,500 by user123");
}

AuctionRoomBuyer::~AuctionRoomBuyer()
{
    delete ui;
}

void AuctionRoomBuyer::setupConnections()
{
    connect(ui->exitButton, &QPushButton::clicked, this, &AuctionRoomBuyer::onExitClicked);
    connect(ui->placeBidButton, &QPushButton::clicked, this, &AuctionRoomBuyer::onPlaceBidClicked);
    connect(ui->buyNowButton, &QPushButton::clicked, this, &AuctionRoomBuyer::onBuyNowClicked);
    
    // Navigation buttons
    connect(ui->homeNavButton, &QPushButton::clicked, [this]() {
        if (CustomDialog::showConfirm(this, "Leave Room", "Are you sure you want to leave this auction room?")) {
            m_countdownTimer->stop();
            emit exitRoomRequested();
        }
    });
    connect(ui->roomsNavButton, &QPushButton::clicked, [this]() {
        if (CustomDialog::showConfirm(this, "Leave Room", "Are you sure you want to leave this auction room?")) {
            m_countdownTimer->stop();
            emit exitRoomRequested();
        }
    });
    connect(ui->accountNavButton, &QPushButton::clicked, [this]() {
        if (CustomDialog::showConfirm(this, "Leave Room", "Are you sure you want to leave this auction room?")) {
            m_countdownTimer->stop();
            emit exitRoomRequested();
        }
    });
    
    // Chat message sending
    connect(ui->messageLineEdit, &QLineEdit::returnPressed, [this]() {
        QString message = ui->messageLineEdit->text();
        if (!message.isEmpty()) {
            emit sendMessageRequested(message);
            addActivityMessage(QString("You: %1").arg(message));
            ui->messageLineEdit->clear();
        }
    });
    
    connect(ui->sendButton, &QPushButton::clicked, [this]() {
        QString message = ui->messageLineEdit->text();
        if (!message.isEmpty()) {
            emit sendMessageRequested(message);
            addActivityMessage(QString("You: %1").arg(message));
            ui->messageLineEdit->clear();
        }
    });
}

void AuctionRoomBuyer::setupQuickBidButtons()
{
    // Quick bid amounts
    QList<int> amounts = {50, 100, 250, 500, 1000};
    
    QHBoxLayout *quickBidLayout = qobject_cast<QHBoxLayout*>(ui->quickBidContainer->layout());
    if (!quickBidLayout) return;
    
    for (int amount : amounts) {
        QPushButton *btn = new QPushButton(QString("+$%1").arg(amount));
        btn->setProperty("bidAmount", amount);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setStyleSheet(
            "QPushButton { "
            "  background-color: #f5f5f5; "
            "  color: #000000; "
            "  border: 1px solid #e0e0e0; "
            "  border-radius: 4px; "
            "  padding: 10px 20px; "
            "  font-size: 14px; "
            "  font-weight: 600; "
            "  font-family: 'Segoe UI', Arial, sans-serif; "
            "}"
            "QPushButton:hover { "
            "  background-color: #e0e0e0; "
            "  border-color: #bdbdbd; "
            "}"
            "QPushButton:pressed { "
            "  background-color: #d0d0d0; "
            "}"
        );
        connect(btn, &QPushButton::clicked, this, &AuctionRoomBuyer::onQuickBidClicked);
        quickBidLayout->addWidget(btn);
    }
}

void AuctionRoomBuyer::setRoomName(const QString &name)
{
    ui->roomTitleLabel->setText(name);
}

void AuctionRoomBuyer::setCurrentItem(const AuctionItem &item)
{
    m_currentBid = item.currentBid;

    ui->itemNameLabel->setText(item.name);
    ui->itemDescLabel->setText(item.description);
    ui->currentBidLabel->setText(QString("%1 VND").arg(item.currentBid, 0, 'f', 0));
    ui->highestBidderLabel->setText(QString("Highest bidder: %1").arg(item.highestBidder));
    ui->buyNowButton->setText(QString("Buy Now - %1 VND").arg(item.buyNowPrice, 0, 'f', 0));
    ui->bidAmountLineEdit->setPlaceholderText(QString("Min: %1 VND").arg(item.currentBid + 10000, 0, 'f', 0));

    // Load item image with proper error handling
    if (!item.imageUrl.isEmpty()) {
        loadImageForLabel(ui->itemImageLabel, item.imageUrl);
    } else {
        ui->itemImageLabel->setText("📷");
        ui->itemImageLabel->setAlignment(Qt::AlignCenter);
        ui->itemImageLabel->setStyleSheet(
            "QLabel { "
            "  background-color: #f5f5f5; "
            "  font-size: 64px; "
            "  border: 1px solid #e0e0e0; "
            "  border-radius: 8px; "
            "}");
    }

    // Start timer
    m_remainingSeconds = item.timeRemaining;
    m_warningShown = false;
    if (!m_countdownTimer->isActive()) {
        m_countdownTimer->start(1000);
    }
}

void AuctionRoomBuyer::updateTimer(int seconds)
{
    m_remainingSeconds = seconds;
}

void AuctionRoomBuyer::onTimerTick()
{
    if (m_remainingSeconds <= 0) {
        m_countdownTimer->stop();
        ui->timerLabel->setText("0:00");
        addActivityMessage("System: Auction ended!");
        return;
    }
    
    m_remainingSeconds--;
    
    // Update display
    int minutes = m_remainingSeconds / 60;
    int secs = m_remainingSeconds % 60;
    ui->timerLabel->setText(QString("%1:%2")
                           .arg(minutes)
                           .arg(secs, 2, 10, QChar('0')));
    
    // Warning at 30 seconds - change timer widget background to black
    if (m_remainingSeconds == 30 && !m_warningShown) {
        m_warningShown = true;
        addActivityMessage("System: ⚠️ Only 30 seconds remaining!");
        
        // Change timer widget to black background with white text
        ui->timerWidget->setStyleSheet(
            "QWidget#timerWidget { "
            "  background-color: #000000; "
            "  border-bottom: 1px solid #000000; "
            "}"
            "QLabel { "
            "  color: #ffffff; "
            "  font-size: 14px; "
            "}"
            "QLabel#timerLabel { "
            "  font-size: 28px; "
            "  font-weight: 700; "
            "  color: #ffffff; "
            "}"
        );
    }
    
    // Reset to white background after 30s mark
    if (m_remainingSeconds > 30 && m_warningShown) {
        m_warningShown = false;
        ui->timerWidget->setStyleSheet(
            "QWidget#timerWidget { "
            "  background-color: #ffffff; "
            "  border-bottom: 1px solid #e0e0e0; "
            "}"
            "QLabel { "
            "  color: #000000; "
            "  font-size: 14px; "
            "}"
            "QLabel#timerLabel { "
            "  font-size: 28px; "
            "  font-weight: 700; "
            "  color: #000000; "
            "}"
        );
    }
}

void AuctionRoomBuyer::onNewBid(double amount, const QString &bidder)
{
    m_currentBid = amount;
    
    // Update UI
    ui->currentBidLabel->setText(QString("$%1").arg(amount, 0, 'f', 0));
    ui->highestBidderLabel->setText(QString("Highest bidder: %1").arg(bidder));
    ui->bidAmountLineEdit->setPlaceholderText(QString("Min: $%1").arg(amount + 10, 0, 'f', 0));
    
    // Add activity message
    addActivityMessage(QString("System: New bid: $%1 by %2").arg(amount, 0, 'f', 0).arg(bidder));
    
    // Reset timer to 30 seconds if less than 30 seconds remaining
    if (m_remainingSeconds < 30) {
        resetTimerTo30Seconds();
        addActivityMessage("System: ⏱️ Timer reset to 30 seconds!");
    }
}

void AuctionRoomBuyer::resetTimerTo30Seconds()
{
    m_remainingSeconds = 30;
    m_warningShown = true;  // Already in warning zone
    
    // Set black background immediately
    ui->timerWidget->setStyleSheet(
        "QWidget#timerWidget { "
        "  background-color: #000000; "
        "  border-bottom: 1px solid #000000; "
        "}"
        "QLabel { "
        "  color: #ffffff; "
        "  font-size: 14px; "
        "}"
        "QLabel#timerLabel { "
        "  font-size: 28px; "
        "  font-weight: 700; "
        "  color: #ffffff; "
        "}"
    );
}

void AuctionRoomBuyer::addActivityMessage(const QString &message)
{
    ui->activityTextEdit->append(message);
    // Auto-scroll to bottom
    ui->activityTextEdit->verticalScrollBar()->setValue(
        ui->activityTextEdit->verticalScrollBar()->maximum()
    );
}

void AuctionRoomBuyer::onExitClicked()
{
    bool confirmed = CustomDialog::showConfirm(
        this, "Exit Room", 
        "Are you sure you want to leave this auction room?"
    );
    
    if (confirmed) {
        m_countdownTimer->stop();
        emit exitRoomRequested();
    }
}

void AuctionRoomBuyer::onPlaceBidClicked()
{
    if (!validateBidAmount()) {
        return;
    }
    
    double amount = ui->bidAmountLineEdit->text().toDouble();
    
    // Validate minimum bid (current + 10,000 VND = current + 10 in display)
    if (amount < m_currentBid + 10) {
        CustomDialog::showWarning(this, "Invalid Bid", 
            QString("Bid must be at least $%1 (current bid + $10)").arg(m_currentBid + 10, 0, 'f', 0));
        return;
    }
    
    emit placeBidRequested(amount);
    ui->bidAmountLineEdit->clear();
}

void AuctionRoomBuyer::onQuickBidClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    
    int addAmount = btn->property("bidAmount").toInt();
    double newBid = m_currentBid + addAmount;
    
    // Set the amount in input field
    ui->bidAmountLineEdit->setText(QString::number(newBid, 'f', 0));
    
    // Optionally auto-submit
    // onPlaceBidClicked();
}

void AuctionRoomBuyer::onBuyNowClicked()
{
    bool confirmed = CustomDialog::showConfirm(
        this, "Confirm Purchase", 
        "Are you sure you want to buy this item now?"
    );
    
    if (confirmed) {
        m_countdownTimer->stop();
        emit buyNowRequested();
    }
}

bool AuctionRoomBuyer::validateBidAmount()
{
    QString text = ui->bidAmountLineEdit->text();
    if (text.isEmpty()) {
        CustomDialog::showWarning(this, "Invalid Bid", "Please enter a bid amount.");
        return false;
    }
    
    bool ok;
    double amount = text.toDouble(&ok);
    if (!ok || amount <= 0) {
        CustomDialog::showWarning(this, "Invalid Bid", "Please enter a valid amount.");
        return false;
    }
    
    return true;
}

// New methods for real-time updates
void AuctionRoomBuyer::updateTimer(uint32_t itemId, uint32_t remainingSec)
{
    Q_UNUSED(itemId);
    m_remainingSeconds = remainingSec;
    
    int minutes = remainingSec / 60;
    int secs = remainingSec % 60;
    ui->timerLabel->setText(QString("%1:%2").arg(minutes).arg(secs, 2, 10, QChar('0')));
    
    // Warning at 30 seconds
    if (remainingSec <= 30 && !m_warningShown) {
        m_warningShown = true;
        ui->timerWidget->setStyleSheet(
            "QWidget#timerWidget { background-color: #000000; }"
            "QLabel { color: #ffffff; }"
            "QLabel#timerLabel { font-size: 28px; font-weight: 700; color: #ffffff; }"
        );
    }
}

void AuctionRoomBuyer::updateBid(uint32_t itemId, int64_t newPrice, const QString &winnerName)
{
    Q_UNUSED(itemId);
    m_currentBid = newPrice;
    ui->currentBidLabel->setText(QString("%1 VND").arg(newPrice));
    ui->highestBidderLabel->setText(QString("Highest bidder: %1").arg(winnerName));
    ui->bidAmountLineEdit->setPlaceholderText(QString("Min: %1 VND").arg(newPrice + 10000));
    
    addActivityMessage(QString("New bid: %1 VND by %2").arg(newPrice).arg(winnerName));
    
    if (m_remainingSeconds < 30) {
        resetTimerTo30Seconds();
    }
}

void AuctionRoomBuyer::addChatMessage(const QString &senderName, const QString &message)
{
    addActivityMessage(QString("%1: %2").arg(senderName).arg(message));
}

void AuctionRoomBuyer::showItemSold(const QString &winnerName, int64_t finalPrice)
{
    m_countdownTimer->stop();
    addActivityMessage(QString("🎉 Item sold to %1 for %2 VND!").arg(winnerName).arg(finalPrice));
}

void AuctionRoomBuyer::loadImageForLabel(QLabel *label, const QString &url)
{
    if (!m_networkManager || url.isEmpty()) {
        // Show placeholder
        label->setText("📷");
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet(
            "QLabel { "
            "  background-color: #f5f5f5; "
            "  font-size: 64px; "
            "  border: 1px solid #e0e0e0; "
            "  border-radius: 8px; "
            "}");
        return;
    }

    // Show loading state
    label->setText("⏳");
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet(
        "QLabel { "
        "  background-color: #fafafa; "
        "  font-size: 48px; "
        "  border: 1px solid #e0e0e0; "
        "  border-radius: 8px; "
        "}");

    QNetworkRequest request(url);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    request.setRawHeader("User-Agent", "Mozilla/5.0");
    
    QNetworkReply *reply = m_networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [reply, label]() {
        if (reply->error() == QNetworkReply::NoError) {
            QByteArray data = reply->readAll();
            QPixmap pixmap;
            if (pixmap.loadFromData(data)) {
                // Scale image to fit label while maintaining aspect ratio
                QPixmap scaled = pixmap.scaled(
                    label->width() > 0 ? label->width() : 400,
                    label->height() > 0 ? label->height() : 400,
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation
                );
                label->setPixmap(scaled);
                label->setScaledContents(false);
                label->setAlignment(Qt::AlignCenter);
                label->setStyleSheet(
                    "QLabel { "
                    "  border: 1px solid #e0e0e0; "
                    "  border-radius: 8px; "
                    "  background-color: #ffffff; "
                    "  padding: 4px; "
                    "}");
            } else {
                // Failed to load image data
                label->setText("🖼️");
                label->setAlignment(Qt::AlignCenter);
                label->setStyleSheet(
                    "QLabel { "
                    "  background-color: #f5f5f5; "
                    "  font-size: 64px; "
                    "  border: 1px solid #e0e0e0; "
                    "  border-radius: 8px; "
                    "  color: #9e9e9e; "
                    "}");
            }
        } else {
            // Network error
            label->setText("❌");
            label->setAlignment(Qt::AlignCenter);
            label->setStyleSheet(
                "QLabel { "
                "  background-color: #ffebee; "
                "  font-size: 48px; "
                "  border: 1px solid #ef5350; "
                "  border-radius: 8px; "
                "  color: #c62828; "
                "}");
        }
        reply->deleteLater();
    });
}
