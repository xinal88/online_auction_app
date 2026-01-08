#include "auction_room_seller.h"
#include "ui_auction_room_seller.h"
#include "../common/custom_dialog.h"
#include <QListWidgetItem>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QScrollArea>
#include <QTimer>

AuctionRoomSeller::AuctionRoomSeller(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::AuctionRoomSeller)
    , m_isPrivate(false)
    , m_isAuctionRunning(false)
    , m_auctionTimer(nullptr)
{
    ui->setupUi(this);
    setupConnections();
    
    // Add sample item for testing
    SellerItem sampleItem;
    sampleItem.itemId = 1;
    sampleItem.name = "Vintage Watch";
    sampleItem.description = "Classic timepiece from 1960s";
    sampleItem.startingPrice = 500.00;
    sampleItem.buyNowPrice = 1000.00;
    sampleItem.duration = 300;
    sampleItem.status = "Pending";
    m_items.append(sampleItem);
    
    refreshItemsList();
    updatePrivateButton();
}

AuctionRoomSeller::~AuctionRoomSeller()
{
    delete ui;
}

void AuctionRoomSeller::setupConnections()
{
    connect(ui->backButton, &QPushButton::clicked, this, &AuctionRoomSeller::onBackClicked);
    connect(ui->startAuctionButton, &QPushButton::clicked, this, &AuctionRoomSeller::onStartAuctionClicked);
    connect(ui->addItemButton, &QPushButton::clicked, this, &AuctionRoomSeller::onAddItemClicked);
    connect(ui->privateButton, &QPushButton::clicked, this, &AuctionRoomSeller::onPrivateButtonClicked);
}

void AuctionRoomSeller::setRoomName(const QString &name)
{
    ui->roomTitleLabel->setText(name);
}

void AuctionRoomSeller::setRoomStats(int totalItems, int pendingItems, const QString &status)
{
    ui->totalItemsLabel->setText(QString::number(totalItems));
    ui->pendingItemsLabel->setText(QString::number(pendingItems));
    ui->statusLabel->setText(status);
}

void AuctionRoomSeller::setItems(const QVector<SellerItem> &items)
{
    m_items = items;
    refreshItemsList();
}

void AuctionRoomSeller::onBackClicked()
{
    emit backToRoomsRequested();
}

void AuctionRoomSeller::onStartAuctionClicked()
{
    if (m_items.isEmpty()) {
        CustomDialog::showWarning(this, "Cannot Start", "Please add at least one item before starting the auction.");
        return;
    }

    // Check if there are pending items (scheduled items on server)
    int pendingCount = 0;
    for (const SellerItem &item : m_items) {
        if (item.status == "Pending" || item.status == "scheduled") {
            pendingCount++;
        }
    }

    if (pendingCount == 0) {
        CustomDialog::showWarning(this, "Cannot Start", "No pending items to auction.");
        return;
    }

    bool confirmed = CustomDialog::showConfirm(this, "Start Auction",
        QString("Start auction with %1 pending item(s)?").arg(pendingCount));

    if (!confirmed) {
        return;
    }

    // Emit signal to send request to server - server will handle the auction
    emit startAuctionRequested();
}

void AuctionRoomSeller::onAuctionStarted()
{
    // Called when server confirms auction started
    m_isAuctionRunning = true;
    ui->statusLabel->setText("Live");
    ui->startAuctionButton->setEnabled(false);
    ui->addItemButton->setEnabled(false);

    refreshItemsList();
    emit auctionStarted();
}

void AuctionRoomSeller::startItemTimer()
{
    if (m_currentItemIndex < 0 || m_currentItemIndex >= m_items.size()) {
        return;
    }
    
    const SellerItem &item = m_items[m_currentItemIndex];
    m_remainingTime = item.duration;
    
    // Create timer if not exists
    if (!m_auctionTimer) {
        m_auctionTimer = new QTimer(this);
        connect(m_auctionTimer, &QTimer::timeout, this, &AuctionRoomSeller::onTimerTick);
    }
    
    m_auctionTimer->start(1000);  // 1 second interval
}

void AuctionRoomSeller::onTimerTick()
{
    m_remainingTime--;
    
    // Update status label with timer
    int minutes = m_remainingTime / 60;
    int seconds = m_remainingTime % 60;
    ui->statusLabel->setText(QString("Live - %1:%2")
                            .arg(minutes)
                            .arg(seconds, 2, 10, QChar('0')));
    
    if (m_remainingTime <= 0) {
        // Current item finished
        m_auctionTimer->stop();
        
        if (m_currentItemIndex >= 0 && m_currentItemIndex < m_items.size()) {
            m_items[m_currentItemIndex].status = "Completed";
        }
        
        // Check for next pending item
        bool hasNext = false;
        for (int i = 0; i < m_items.size(); ++i) {
            if (m_items[i].status == "Pending") {
                m_items[i].status = "Active";
                m_currentItemIndex = i;
                hasNext = true;
                break;
            }
        }
        
        refreshItemsList();
        
        if (hasNext) {
            // Start next item
            startItemTimer();
        } else {
            // Auction finished
            m_isAuctionRunning = false;
            ui->statusLabel->setText("Completed");
            ui->startAuctionButton->setEnabled(true);
            ui->addItemButton->setEnabled(true);
            
            CustomDialog::showSuccess(this, "Auction Completed", "All items have been auctioned!");
            emit auctionCompleted();
        }
    }
}

void AuctionRoomSeller::onPrivateButtonClicked()
{
    if (m_isPrivate) {
        // Switch to Public
        bool confirmed = CustomDialog::showConfirm(this, "Change to Public", 
            "Are you sure you want to make this room public? Anyone can join.");
        
        if (confirmed) {
            m_isPrivate = false;
            m_roomPassword.clear();
            updatePrivateButton();
            emit roomVisibilityChanged(false, "");
            CustomDialog::showSuccess(this, "Room Updated", "Room is now public.");
        }
    } else {
        // Switch to Private - ask for password
        QDialog *dialog = new QDialog(this);
        dialog->setWindowTitle("Set Room Password");
        dialog->setModal(true);
        dialog->setFixedWidth(500);
        dialog->setStyleSheet(
            "QDialog { "
            "  background-color: #ffffff; "
            "  border-radius: 8px; "
            "}"
            "QLabel { "
            "  color: #000000; "
            "  font-size: 14px; "
            "  font-weight: 500; "
            "  font-family: 'Segoe UI', Arial, sans-serif; "
            "}"
            "QLabel#titleLabel { "
            "  font-size: 24px; "
            "  font-weight: 600; "
            "  margin-bottom: 8px; "
            "}"
            "QLineEdit { "
            "  background-color: #fafafa; "
            "  border: 1px solid #e0e0e0; "
            "  border-radius: 6px; "
            "  padding: 14px; "
            "  font-size: 15px; "
            "  color: #000000; "
            "  font-family: 'Segoe UI', Arial, sans-serif; "
            "}"
            "QLineEdit:focus { "
            "  border: 2px solid #000000; "
            "  background-color: #ffffff; "
            "  padding: 13px; "
            "}"
            "QPushButton { "
            "  padding: 14px 32px; "
            "  font-size: 15px; "
            "  font-weight: 600; "
            "  border-radius: 6px; "
            "  font-family: 'Segoe UI', Arial, sans-serif; "
            "}"
            "QPushButton#setButton { "
            "  background-color: #000000; "
            "  color: #ffffff; "
            "  border: none; "
            "  min-width: 120px; "
            "}"
            "QPushButton#setButton:hover { "
            "  background-color: #2c2c2c; "
            "}"
            "QPushButton#cancelButton { "
            "  background-color: #f5f5f5; "
            "  color: #000000; "
            "  border: 1px solid #e0e0e0; "
            "  min-width: 100px; "
            "}"
            "QPushButton#cancelButton:hover { "
            "  background-color: #eeeeee; "
            "}"
        );
        
        QVBoxLayout *mainLayout = new QVBoxLayout(dialog);
        mainLayout->setSpacing(24);
        mainLayout->setContentsMargins(40, 40, 40, 40);
        
        QLabel *titleLabel = new QLabel("Set Room Password");
        titleLabel->setObjectName("titleLabel");
        mainLayout->addWidget(titleLabel);
        
        QLabel *infoLabel = new QLabel("Enter a password to make this room private:");
        mainLayout->addWidget(infoLabel);
        
        QLineEdit *passwordInput = new QLineEdit();
        passwordInput->setPlaceholderText("Enter password");
        passwordInput->setEchoMode(QLineEdit::Password);
        mainLayout->addWidget(passwordInput);
        
        QLineEdit *confirmInput = new QLineEdit();
        confirmInput->setPlaceholderText("Confirm password");
        confirmInput->setEchoMode(QLineEdit::Password);
        mainLayout->addWidget(confirmInput);
        
        mainLayout->addSpacing(20);
        QHBoxLayout *buttonLayout = new QHBoxLayout();
        buttonLayout->setSpacing(16);
        buttonLayout->addStretch();
        
        QPushButton *cancelButton = new QPushButton("Cancel");
        cancelButton->setObjectName("cancelButton");
        cancelButton->setCursor(Qt::PointingHandCursor);
        connect(cancelButton, &QPushButton::clicked, dialog, &QDialog::reject);
        buttonLayout->addWidget(cancelButton);
        
        QPushButton *setButton = new QPushButton("Set Password");
        setButton->setObjectName("setButton");
        setButton->setCursor(Qt::PointingHandCursor);
        connect(setButton, &QPushButton::clicked, [this, dialog, passwordInput, confirmInput]() {
            QString password = passwordInput->text();
            QString confirm = confirmInput->text();
            
            if (password.isEmpty()) {
                CustomDialog::showWarning(dialog, "Validation Error", "Please enter a password.");
                return;
            }
            
            if (password != confirm) {
                CustomDialog::showWarning(dialog, "Validation Error", "Passwords do not match.");
                return;
            }
            
            if (password.length() < 4) {
                CustomDialog::showWarning(dialog, "Validation Error", "Password must be at least 4 characters.");
                return;
            }
            
            m_isPrivate = true;
            m_roomPassword = password;
            updatePrivateButton();
            emit roomVisibilityChanged(true, password);
            
            dialog->accept();
            CustomDialog::showSuccess(this, "Room Updated", "Room is now private.");
        });
        buttonLayout->addWidget(setButton);
        buttonLayout->addStretch();
        
        mainLayout->addLayout(buttonLayout);
        
        dialog->exec();
        delete dialog;
    }
}

void AuctionRoomSeller::updatePrivateButton()
{
    if (m_isPrivate) {
        ui->privateButton->setText("🔒 Private Room");
        ui->privateButton->setStyleSheet(
            "QPushButton#privateButton { "
            "  background-color: #000000; "
            "  color: #ffffff; "
            "}"
            "QPushButton#privateButton:hover { "
            "  background-color: #2c2c2c; "
            "}"
        );
    } else {
        ui->privateButton->setText("🌐 Public Room");
        ui->privateButton->setStyleSheet(
            "QPushButton#privateButton { "
            "  background-color: #f5f5f5; "
            "  color: #000000; "
            "  border: 1px solid #e0e0e0; "
            "}"
            "QPushButton#privateButton:hover { "
            "  background-color: #eeeeee; "
            "}"
        );
    }
}

void AuctionRoomSeller::onAddItemClicked()
{
    // Create Add Item Dialog with scroll area
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Add Auction Item");
    dialog->setModal(true);
    dialog->setFixedSize(640, 700);  // Fixed size for better control
    dialog->setStyleSheet(
        "QDialog { "
        "  background-color: #ffffff; "
        "  border-radius: 8px; "
        "}"
        "QScrollArea { "
        "  border: none; "
        "  background-color: transparent; "
        "}"
        "QScrollBar:vertical { "
        "  border: none; "
        "  background: #f5f5f5; "
        "  width: 10px; "
        "  border-radius: 5px; "
        "}"
        "QScrollBar::handle:vertical { "
        "  background: #bdbdbd; "
        "  border-radius: 5px; "
        "  min-height: 20px; "
        "}"
        "QScrollBar::handle:vertical:hover { "
        "  background: #9e9e9e; "
        "}"
        "QLabel { "
        "  color: #000000; "
        "  font-size: 14px; "
        "  font-weight: 500; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLabel#titleLabel { "
        "  font-size: 26px; "
        "  font-weight: 600; "
        "  margin-bottom: 8px; "
        "  color: #000000; "
        "}"
        "QLineEdit, QTextEdit, QSpinBox, QDoubleSpinBox { "
        "  background-color: #fafafa; "
        "  border: 1px solid #e0e0e0; "
        "  border-radius: 6px; "
        "  padding: 14px; "
        "  font-size: 15px; "
        "  color: #000000; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLineEdit:focus, QTextEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus { "
        "  border: 2px solid #000000; "
        "  background-color: #ffffff; "
        "  padding: 13px; "
        "}"
        "QTextEdit { "
        "  min-height: 100px; "
        "}"
        "QPushButton { "
        "  padding: 14px 32px; "
        "  font-size: 15px; "
        "  font-weight: 600; "
        "  border-radius: 6px; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QPushButton#addButton { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  border: none; "
        "  min-width: 140px; "
        "}"
        "QPushButton#addButton:hover { "
        "  background-color: #2c2c2c; "
        "}"
        "QPushButton#addButton:pressed { "
        "  background-color: #1a1a1a; "
        "}"
        "QPushButton#cancelButton { "
        "  background-color: #f5f5f5; "
        "  color: #000000; "
        "  border: 1px solid #e0e0e0; "
        "  min-width: 100px; "
        "}"
        "QPushButton#cancelButton:hover { "
        "  background-color: #eeeeee; "
        "  border-color: #bdbdbd; "
        "}"
    );
    
    // Main layout for dialog
    QVBoxLayout *dialogLayout = new QVBoxLayout(dialog);
    dialogLayout->setContentsMargins(0, 0, 0, 0);
    dialogLayout->setSpacing(0);
    
    // Scroll area
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    
    // Content widget inside scroll area
    QWidget *contentWidget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(contentWidget);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(40, 40, 40, 40);
    
    // Title
    QLabel *titleLabel = new QLabel("Add Auction Item");
    titleLabel->setObjectName("titleLabel");
    mainLayout->addWidget(titleLabel);
    
    // Item Name
    QLabel *nameLabel = new QLabel("Item Name");
    mainLayout->addWidget(nameLabel);
    
    QLineEdit *nameInput = new QLineEdit();
    nameInput->setPlaceholderText("Enter item name");
    mainLayout->addWidget(nameInput);
    
    // Description
    QLabel *descLabel = new QLabel("Description");
    mainLayout->addWidget(descLabel);
    
    QTextEdit *descInput = new QTextEdit();
    descInput->setPlaceholderText("Enter item description");
    descInput->setMinimumHeight(120);
    mainLayout->addWidget(descInput);
    
    // Starting Price
    QLabel *startPriceLabel = new QLabel("Starting Price ($)");
    mainLayout->addWidget(startPriceLabel);
    
    QDoubleSpinBox *startPriceInput = new QDoubleSpinBox();
    startPriceInput->setRange(0.01, 1000000.00);
    startPriceInput->setDecimals(2);
    startPriceInput->setValue(0.01);
    mainLayout->addWidget(startPriceInput);
    
    // Buy Now Price
    QLabel *buyNowLabel = new QLabel("Buy Now Price ($) - Optional");
    mainLayout->addWidget(buyNowLabel);
    
    QDoubleSpinBox *buyNowInput = new QDoubleSpinBox();
    buyNowInput->setRange(0.00, 1000000.00);
    buyNowInput->setDecimals(2);
    buyNowInput->setValue(0.00);
    buyNowInput->setSpecialValueText("Not set");
    mainLayout->addWidget(buyNowInput);
    
    // Auction Duration
    QLabel *durationLabel = new QLabel("Auction Duration (seconds)");
    mainLayout->addWidget(durationLabel);
    
    QSpinBox *durationInput = new QSpinBox();
    durationInput->setRange(60, 86400);
    durationInput->setValue(300);
    mainLayout->addWidget(durationInput);
    
    // Add some bottom spacing
    mainLayout->addSpacing(20);
    
    scrollArea->setWidget(contentWidget);
    dialogLayout->addWidget(scrollArea);
    
    // Buttons at bottom (fixed, not scrolling)
    QWidget *buttonContainer = new QWidget();
    buttonContainer->setStyleSheet("QWidget { background-color: #ffffff; border-top: 1px solid #e0e0e0; }");
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonContainer);
    buttonLayout->setSpacing(16);
    buttonLayout->setContentsMargins(40, 20, 40, 20);
    buttonLayout->addStretch();
    
    QPushButton *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("cancelButton");
    cancelButton->setCursor(Qt::PointingHandCursor);
    connect(cancelButton, &QPushButton::clicked, dialog, &QDialog::reject);
    buttonLayout->addWidget(cancelButton);
    
    QPushButton *addButton = new QPushButton("Add Item");
    addButton->setObjectName("addButton");
    addButton->setCursor(Qt::PointingHandCursor);
    connect(addButton, &QPushButton::clicked, [this, dialog, nameInput, descInput, startPriceInput, buyNowInput, durationInput]() {
        QString name = nameInput->text().trimmed();
        if (name.isEmpty()) {
            CustomDialog::showWarning(dialog, "Validation Error", "Please enter an item name.");
            return;
        }
        
        QString desc = descInput->toPlainText().trimmed();
        if (desc.isEmpty()) {
            CustomDialog::showWarning(dialog, "Validation Error", "Please enter an item description.");
            return;
        }
        
        double startPrice = startPriceInput->value();
        if (startPrice <= 0) {
            CustomDialog::showWarning(dialog, "Validation Error", "Please enter a valid starting price.");
            return;
        }
        
        // Create new item
        SellerItem newItem;
        newItem.itemId = m_items.size() + 1;
        newItem.name = name;
        newItem.description = desc;
        newItem.startingPrice = startPrice;
        newItem.buyNowPrice = buyNowInput->value();
        newItem.duration = durationInput->value();
        newItem.status = "Pending";
        
        m_items.append(newItem);
        refreshItemsList();
        
        dialog->accept();
        CustomDialog::showSuccess(this, "Success", "Item added successfully!");
    });
    buttonLayout->addWidget(addButton);
    buttonLayout->addStretch();
    
    dialogLayout->addWidget(buttonContainer);
    
    dialog->exec();
    delete dialog;
}

void AuctionRoomSeller::refreshItemsList()
{
    ui->itemsListWidget->clear();
    
    for (int i = 0; i < m_items.size(); ++i) {
        const SellerItem &item = m_items[i];
        
        // Create custom widget for item
        QWidget *itemWidget = new QWidget();
        itemWidget->setStyleSheet(
            "QWidget { "
            "  background-color: #fafafa; "
            "  border: 1px solid #e0e0e0; "
            "  border-radius: 6px; "
            "  padding: 16px; "
            "}"
            "QLabel { "
            "  background: transparent; "
            "  border: none; "
            "  font-family: 'Segoe UI', Arial, sans-serif; "
            "}"
            "QLabel#itemNumber { "
            "  color: #757575; "
            "  font-size: 12px; "
            "  font-weight: 500; "
            "}"
            "QLabel#itemName { "
            "  color: #000000; "
            "  font-size: 16px; "
            "  font-weight: 600; "
            "}"
            "QLabel#itemDesc { "
            "  color: #616161; "
            "  font-size: 13px; "
            "}"
            "QLabel#itemInfo { "
            "  color: #757575; "
            "  font-size: 12px; "
            "}"
            "QLabel#statusBadge { "
            "  background-color: #e5e5e5; "
            "  color: #666666; "
            "  padding: 4px 10px; "
            "  border-radius: 3px; "
            "  font-size: 11px; "
            "  font-weight: 600; "
            "}"
            "QPushButton { "
            "  background: transparent; "
            "  border: none; "
            "  color: #d32f2f; "
            "  font-size: 18px; "
            "  padding: 4px; "
            "}"
            "QPushButton:hover { "
            "  color: #b71c1c; "
            "}"
        );
        
        QVBoxLayout *itemLayout = new QVBoxLayout(itemWidget);
        itemLayout->setSpacing(8);
        itemLayout->setContentsMargins(0, 0, 0, 0);
        
        // Header row
        QHBoxLayout *headerRow = new QHBoxLayout();
        headerRow->setSpacing(12);
        
        QLabel *numberLabel = new QLabel(QString("#%1").arg(i + 1));
        numberLabel->setObjectName("itemNumber");
        headerRow->addWidget(numberLabel);
        
        QLabel *nameLabel = new QLabel(item.name);
        nameLabel->setObjectName("itemName");
        headerRow->addWidget(nameLabel, 1);
        
        QLabel *statusLabel = new QLabel(item.status);
        statusLabel->setObjectName("statusBadge");
        
        // Set color based on status
        if (item.status == "Active") {
            statusLabel->setStyleSheet("background-color: #4CAF50; color: #ffffff; padding: 4px 10px; border-radius: 3px; font-size: 11px; font-weight: 600; border: none;");
        } else if (item.status == "Completed") {
            statusLabel->setStyleSheet("background-color: #757575; color: #ffffff; padding: 4px 10px; border-radius: 3px; font-size: 11px; font-weight: 600; border: none;");
        } else {
            statusLabel->setStyleSheet("background-color: #e5e5e5; color: #666666; padding: 4px 10px; border-radius: 3px; font-size: 11px; font-weight: 600; border: none;");
        }
        
        headerRow->addWidget(statusLabel);
        
        QPushButton *deleteBtn = new QPushButton("🗑");
        deleteBtn->setFixedSize(28, 28);
        deleteBtn->setCursor(Qt::PointingHandCursor);
        deleteBtn->setToolTip("Delete item");
        connect(deleteBtn, &QPushButton::clicked, [this, item]() {
            bool confirmed = CustomDialog::showConfirm(this, "Delete Item", 
                QString("Are you sure you want to delete '%1'?").arg(item.name));
            if (confirmed) {
                emit deleteItemRequested(item.itemId);
                // Remove from local list
                for (int j = 0; j < m_items.size(); ++j) {
                    if (m_items[j].itemId == item.itemId) {
                        m_items.removeAt(j);
                        break;
                    }
                }
                refreshItemsList();
            }
        });
        headerRow->addWidget(deleteBtn);
        
        itemLayout->addLayout(headerRow);
        
        // Description
        QLabel *descLabel = new QLabel(item.description);
        descLabel->setObjectName("itemDesc");
        descLabel->setWordWrap(true);
        itemLayout->addWidget(descLabel);
        
        // Info row
        QHBoxLayout *infoRow = new QHBoxLayout();
        infoRow->setSpacing(20);
        
        QLabel *startPriceLabel = new QLabel(QString("Starting Price: $%1").arg(item.startingPrice, 0, 'f', 2));
        startPriceLabel->setObjectName("itemInfo");
        infoRow->addWidget(startPriceLabel);
        
        if (item.buyNowPrice > 0) {
            QLabel *buyNowLabel = new QLabel(QString("Buy Now: $%1").arg(item.buyNowPrice, 0, 'f', 2));
            buyNowLabel->setObjectName("itemInfo");
            infoRow->addWidget(buyNowLabel);
        }
        
        QLabel *durationLabel = new QLabel(QString("Duration: %1s").arg(item.duration));
        durationLabel->setObjectName("itemInfo");
        infoRow->addWidget(durationLabel);
        
        infoRow->addStretch();
        itemLayout->addLayout(infoRow);
        
        // Add to list
        QListWidgetItem *listItem = new QListWidgetItem(ui->itemsListWidget);
        listItem->setSizeHint(itemWidget->sizeHint());
        ui->itemsListWidget->addItem(listItem);
        ui->itemsListWidget->setItemWidget(listItem, itemWidget);
    }
    
    // Update stats
    int totalItems = m_items.size();
    int pendingItems = 0;
    for (const SellerItem &item : m_items) {
        if (item.status == "Pending") {
            pendingItems++;
        }
    }
    setRoomStats(totalItems, pendingItems, totalItems > 0 ? "Idle" : "Empty");
}

// Include for ItemData
#include "../network/network_client.h"

void AuctionRoomSeller::setRoomStats(uint32_t totalItems, uint32_t activeItems, uint32_t soldItems,
                                     uint32_t participants, int64_t revenue, uint32_t totalBids)
{
    ui->totalItemsLabel->setText(QString::number(totalItems));
    ui->pendingItemsLabel->setText(QString::number(activeItems));
    
    QString status = activeItems > 0 ? "Live" : (soldItems > 0 ? "Completed" : "Idle");
    ui->statusLabel->setText(status);
    
    // Could add more stats display if UI supports it
    Q_UNUSED(soldItems);
    Q_UNUSED(participants);
    Q_UNUSED(revenue);
    Q_UNUSED(totalBids);
}

void AuctionRoomSeller::setItems(const QVector<ItemData> &items)
{
    m_items.clear();
    for (const auto &item : items) {
        SellerItem sellerItem;
        sellerItem.itemId = item.itemId;
        sellerItem.name = item.name;
        sellerItem.description = item.description;
        sellerItem.startingPrice = item.currentPrice;
        sellerItem.buyNowPrice = item.buyNowPrice;
        sellerItem.duration = item.remainingSec;
        sellerItem.status = item.status;
        sellerItem.imageUrl = item.imageUrl;
        m_items.append(sellerItem);
    }
    refreshItemsList();
}

void AuctionRoomSeller::updateBid(uint32_t itemId, int64_t newPrice, const QString &winnerName)
{
    for (auto &item : m_items) {
        if (item.itemId == static_cast<int>(itemId)) {
            item.startingPrice = newPrice;
            break;
        }
    }
    refreshItemsList();
    
    // Add activity message
    QString msg = QString("%1 placed bid: %2 VND").arg(winnerName).arg(newPrice);
    // Could add to activity log if UI supports it
    Q_UNUSED(msg);
}

void AuctionRoomSeller::updateTimer(uint32_t itemId, uint32_t remainingSec)
{
    for (auto &item : m_items) {
        if (item.itemId == static_cast<int>(itemId)) {
            item.duration = remainingSec;
            break;
        }
    }
    
    int minutes = remainingSec / 60;
    int seconds = remainingSec % 60;
    ui->statusLabel->setText(QString("Live - %1:%2").arg(minutes).arg(seconds, 2, 10, QChar('0')));
}

void AuctionRoomSeller::addChatMessage(const QString &senderName, const QString &message)
{
    // Add to chat display if UI has chat widget
    QString chatMsg = QString("[%1]: %2").arg(senderName).arg(message);
    qDebug() << "Chat:" << chatMsg;
}

void AuctionRoomSeller::showItemSold(const QString &winnerName, int64_t finalPrice)
{
    CustomDialog::showInfo(this, "Item Sold", 
                          QString("Item sold to %1 for %2 VND").arg(winnerName).arg(finalPrice));
}
