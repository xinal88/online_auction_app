#include "home_window.h"
#include "ui_home_window.h"
#include "../common/custom_dialog.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QCheckBox>
#include <QScrollArea>
#include <QDialog>
#include <QLineEdit>

HomeWindow::HomeWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::HomeWindow)
    , m_showAdvanced(false)
    , m_searchByRooms(false)
{
    ui->setupUi(this);
    setupConnections();
    
    // Items will be loaded from server via setAuctionItems()
    refreshResults();
}

HomeWindow::~HomeWindow()
{
    delete ui;
}

void HomeWindow::setupConnections()
{
    connect(ui->homeButton, &QPushButton::clicked, this, &HomeWindow::onHomeButtonClicked);
    connect(ui->roomsButton, &QPushButton::clicked, this, &HomeWindow::onRoomsButtonClicked);
    connect(ui->accountButton, &QPushButton::clicked, this, &HomeWindow::onAccountButtonClicked);
    
    // Search functionality
    connect(ui->searchInput, &QLineEdit::returnPressed, this, &HomeWindow::onSearchRequested);
    connect(ui->searchButton, &QPushButton::clicked, this, &HomeWindow::onSearchButtonClicked);
    connect(ui->itemsModeButton, &QPushButton::clicked, this, &HomeWindow::onSearchModeChanged);
    connect(ui->roomsModeButton, &QPushButton::clicked, this, &HomeWindow::onSearchModeChanged);
    connect(ui->advancedButton, &QPushButton::clicked, this, &HomeWindow::onAdvancedToggled);
    
    // Get checkbox references from UI
    m_upcomingCheck = ui->upcomingCheck;
    m_liveCheck = ui->liveCheck;
    m_endedCheck = ui->endedCheck;
    m_publicCheck = ui->publicCheck;
    m_privateCheck = ui->privateCheck;
    
    // Connect filter checkboxes
    connect(m_upcomingCheck, &QCheckBox::toggled, this, &HomeWindow::applyFilters);
    connect(m_liveCheck, &QCheckBox::toggled, this, &HomeWindow::applyFilters);
    connect(m_endedCheck, &QCheckBox::toggled, this, &HomeWindow::applyFilters);
    connect(m_publicCheck, &QCheckBox::toggled, this, &HomeWindow::applyFilters);
    connect(m_privateCheck, &QCheckBox::toggled, this, &HomeWindow::applyFilters);
}

void HomeWindow::setUsername(const QString &username)
{
    m_username = username;
    // userButton has been removed from UI
}

void HomeWindow::setAuctionItems(const QVector<AuctionItemInfo> &items)
{
    m_allItems = items;
    refreshResults();
}

void HomeWindow::onHomeButtonClicked()
{
    ui->homeButton->setChecked(true);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(false);
}

void HomeWindow::onRoomsButtonClicked()
{
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(true);
    ui->accountButton->setChecked(false);
    emit navigateToRooms();
}

void HomeWindow::onAccountButtonClicked()
{
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(true);
    emit navigateToAccount();
}

void HomeWindow::resetNavigation()
{
    ui->homeButton->setChecked(true);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(false);
}

void HomeWindow::updateNavigation()
{
    // This will be called from app_controller to sync navigation
    ui->homeButton->setChecked(sender() == ui->homeButton);
    ui->roomsButton->setChecked(sender() == ui->roomsButton);
    ui->accountButton->setChecked(sender() == ui->accountButton);
}

void HomeWindow::onSearchRequested()
{
    applyFilters();
}

void HomeWindow::onSearchButtonClicked()
{
    applyFilters();
}

void HomeWindow::onSearchModeChanged()
{
    QPushButton *sender = qobject_cast<QPushButton*>(QObject::sender());
    
    // Update UI based on which button was clicked
    if (sender == ui->itemsModeButton) {
        ui->itemsModeButton->setChecked(true);
        ui->roomsModeButton->setChecked(false);
        m_searchByRooms = false;
        ui->searchInput->setPlaceholderText("Search for auction items...");
        ui->sectionTitle->setText("Auction Items");
    } else if (sender == ui->roomsModeButton) {
        ui->itemsModeButton->setChecked(false);
        ui->roomsModeButton->setChecked(true);
        m_searchByRooms = true;
        ui->searchInput->setPlaceholderText("Search for auction rooms...");
        ui->sectionTitle->setText("Auction Rooms");
    }
    
    applyFilters();
}

void HomeWindow::onAdvancedToggled()
{
    m_showAdvanced = !m_showAdvanced;
    ui->advancedFiltersWidget->setVisible(m_showAdvanced);
    
    if (m_showAdvanced) {
        ui->advancedButton->setText("Advanced ▲");
    } else {
        ui->advancedButton->setText("Advanced ▼");
    }
}

void HomeWindow::applyFilters()
{
    m_filteredItems.clear();
    QString query = ui->searchInput->text().toLower();
    
    for (const AuctionItemInfo &item : m_allItems) {
        // Text search
        bool matchesSearch = query.isEmpty() || 
                           item.name.toLower().contains(query) ||
                           item.description.toLower().contains(query) ||
                           item.roomName.toLower().contains(query);
        
        if (!matchesSearch) continue;
        
        // Advanced filters
        if (m_showAdvanced) {
            // Auction Time filter
            bool matchesTime = false;
            if (m_upcomingCheck && m_upcomingCheck->isChecked() && item.status == "Upcoming") matchesTime = true;
            if (m_liveCheck && m_liveCheck->isChecked() && item.status == "Live") matchesTime = true;
            if (m_endedCheck && m_endedCheck->isChecked() && item.status == "Ended") matchesTime = true;
            
            // If no time filter checked, show all
            if (m_upcomingCheck && m_liveCheck && m_endedCheck) {
                if (!m_upcomingCheck->isChecked() && !m_liveCheck->isChecked() && !m_endedCheck->isChecked()) {
                    matchesTime = true;
                }
            }
            
            if (!matchesTime) continue;
            
            // Room Status filter
            bool matchesStatus = false;
            if (m_publicCheck && m_publicCheck->isChecked() && !item.isPrivate) matchesStatus = true;
            if (m_privateCheck && m_privateCheck->isChecked() && item.isPrivate) matchesStatus = true;
            
            // If no status filter checked, show all
            if (m_publicCheck && m_privateCheck) {
                if (!m_publicCheck->isChecked() && !m_privateCheck->isChecked()) {
                    matchesStatus = true;
                }
            }
            
            if (!matchesStatus) continue;
        }
        
        m_filteredItems.append(item);
    }
    
    refreshResults();
}

void HomeWindow::refreshResults()
{
    // Clear existing results
    QWidget *oldWidget = ui->resultsScrollArea->widget();
    if (oldWidget) {
        ui->resultsScrollArea->takeWidget();
        delete oldWidget;
    }
    
    // Create new container
    QWidget *container = new QWidget();
    container->setStyleSheet("QWidget { background-color: #ffffff; }");
    
    QGridLayout *gridLayout = new QGridLayout(container);
    gridLayout->setSpacing(24);
    gridLayout->setContentsMargins(0, 0, 0, 0);
    
    int row = 0, col = 0;
    const int maxCols = 3;
    
    QVector<AuctionItemInfo> &itemsToShow = m_filteredItems.isEmpty() && ui->searchInput->text().isEmpty() 
                                            ? m_allItems : m_filteredItems;
    
    for (const AuctionItemInfo &item : itemsToShow) {
        QFrame *card = createItemCard(item);
        gridLayout->addWidget(card, row, col);
        
        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }
    
    // Add stretch to push cards to top
    gridLayout->setRowStretch(row + 1, 1);
    
    ui->resultsScrollArea->setWidget(container);
    
    // Update count
    ui->resultCount->setText(QString("%1 items").arg(itemsToShow.size()));
}

QFrame* HomeWindow::createItemCard(const AuctionItemInfo &item)
{
    QFrame *card = new QFrame();
    card->setFrameShape(QFrame::Box);
    card->setStyleSheet(
        "QFrame { "
        "  background-color: #ffffff; "
        "  border: 1px solid #e0e0e0; "
        "  border-radius: 4px; "
        "}"
        "QFrame:hover { "
        "  border: 1px solid #000000; "
        "  box-shadow: 0 2px 8px rgba(0,0,0,0.1); "
        "}"
        "QLabel { "
        "  background: transparent; "
        "  border: none; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLabel#itemName { "
        "  color: #000000; "
        "  font-size: 16px; "
        "  font-weight: 600; "
        "}"
        "QLabel#priceLabel { "
        "  color: #757575; "
        "  font-size: 12px; "
        "}"
        "QLabel#priceValue { "
        "  color: #000000; "
        "  font-size: 18px; "
        "  font-weight: 600; "
        "}"
        "QLabel#timeLabel { "
        "  color: #757575; "
        "  font-size: 12px; "
        "}"
        "QLabel#statusBadge { "
        "  padding: 4px 10px; "
        "  border-radius: 3px; "
        "  font-size: 11px; "
        "  font-weight: 600; "
        "}"
        "QLabel#roomTag { "
        "  color: #757575; "
        "  font-size: 11px; "
        "  background-color: #f5f5f5; "
        "  padding: 4px 8px; "
        "  border-radius: 3px; "
        "}"
        "QPushButton { "
        "  background-color: #ffffff; "
        "  color: #000000; "
        "  border: 1px solid #e0e0e0; "
        "  border-radius: 4px; "
        "  padding: 10px; "
        "  font-size: 14px; "
        "  font-weight: 600; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QPushButton:hover { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  border-color: #000000; "
        "}"
    );
    card->setMinimumSize(340, 380);
    card->setMaximumWidth(420);
    
    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setSpacing(12);
    cardLayout->setContentsMargins(0, 0, 0, 0);
    
    // Image placeholder
    QLabel *imageLabel = new QLabel();
    imageLabel->setFixedHeight(200);
    imageLabel->setStyleSheet(
        "QLabel { "
        "  background-color: #f5f5f5; "
        "  border: none; "
        "  border-radius: 4px 4px 0 0; "
        "}"
    );
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setText("📷");
    imageLabel->setStyleSheet(imageLabel->styleSheet() + " font-size: 48px;");
    cardLayout->addWidget(imageLabel);
    
    // Content area
    QWidget *contentWidget = new QWidget();
    contentWidget->setStyleSheet("QWidget { background: transparent; border: none; }");
    QVBoxLayout *contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setSpacing(8);
    contentLayout->setContentsMargins(16, 12, 16, 16);
    
    // Top badges row
    QHBoxLayout *badgesRow = new QHBoxLayout();
    badgesRow->setSpacing(8);
    
    QLabel *statusBadge = new QLabel(item.status);
    statusBadge->setObjectName("statusBadge");
    if (item.status == "Live") {
        statusBadge->setStyleSheet("background-color: #000000; color: #ffffff; padding: 4px 10px; border-radius: 3px; font-size: 11px; font-weight: 600;");
    } else if (item.status == "Upcoming") {
        statusBadge->setStyleSheet("background-color: #e5e5e5; color: #666666; padding: 4px 10px; border-radius: 3px; font-size: 11px; font-weight: 600;");
    } else {
        statusBadge->setStyleSheet("background-color: #757575; color: #ffffff; padding: 4px 10px; border-radius: 3px; font-size: 11px; font-weight: 600;");
    }
    badgesRow->addWidget(statusBadge);
    
    if (item.isPrivate) {
        QLabel *privateBadge = new QLabel("🔒 Private");
        privateBadge->setObjectName("statusBadge");
        privateBadge->setStyleSheet("background-color: #000000; color: #ffffff; padding: 4px 10px; border-radius: 3px; font-size: 11px; font-weight: 600;");
        badgesRow->addWidget(privateBadge);
    } else {
        QLabel *publicBadge = new QLabel("Public");
        publicBadge->setObjectName("statusBadge");
        publicBadge->setStyleSheet("background-color: #ffffff; color: #000000; border: 1px solid #e0e0e0; padding: 4px 10px; border-radius: 3px; font-size: 11px; font-weight: 600;");
        badgesRow->addWidget(publicBadge);
    }
    
    badgesRow->addStretch();
    contentLayout->addLayout(badgesRow);
    
    // Item name
    QLabel *nameLabel = new QLabel(item.name);
    nameLabel->setObjectName("itemName");
    nameLabel->setWordWrap(true);
    contentLayout->addWidget(nameLabel);
    
    // Price
    QLabel *priceLabel = new QLabel("Current Price");
    priceLabel->setObjectName("priceLabel");
    contentLayout->addWidget(priceLabel);
    
    QLabel *priceValue = new QLabel(QString("$%1").arg(item.currentPrice, 0, 'f', 0));
    priceValue->setObjectName("priceValue");
    contentLayout->addWidget(priceValue);
    
    // Time
    QLabel *timeLabel = new QLabel(item.timeRemaining);
    timeLabel->setObjectName("timeLabel");
    timeLabel->setStyleSheet("QLabel { color: #757575; font-size: 12px; }");
    contentLayout->addWidget(timeLabel);
    
    contentLayout->addSpacing(4);
    
    // Room tag
    QLabel *roomTag = new QLabel(item.roomName);
    roomTag->setObjectName("roomTag");
    contentLayout->addWidget(roomTag);
    
    contentLayout->addStretch();
    
    // Join button
    QPushButton *joinButton = new QPushButton("Join Room");
    joinButton->setCursor(Qt::PointingHandCursor);
    connect(joinButton, &QPushButton::clicked, [this, item]() {
        // Check if private room
        if (item.isPrivate) {
            // Show password dialog
            QDialog *dialog = new QDialog(this);
            dialog->setWindowTitle("Private Room");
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
                "QPushButton#joinButton { "
                "  background-color: #000000; "
                "  color: #ffffff; "
                "  border: none; "
                "  min-width: 120px; "
                "}"
                "QPushButton#joinButton:hover { "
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
            
            QLabel *titleLabel = new QLabel("🔒 Private Room");
            titleLabel->setObjectName("titleLabel");
            mainLayout->addWidget(titleLabel);
            
            QLabel *infoLabel = new QLabel(QString("Enter password to join \"%1\":").arg(item.roomName));
            mainLayout->addWidget(infoLabel);
            
            QLineEdit *passwordInput = new QLineEdit();
            passwordInput->setPlaceholderText("Enter room password");
            passwordInput->setEchoMode(QLineEdit::Password);
            mainLayout->addWidget(passwordInput);
            
            mainLayout->addSpacing(20);
            QHBoxLayout *buttonLayout = new QHBoxLayout();
            buttonLayout->setSpacing(16);
            buttonLayout->addStretch();
            
            QPushButton *cancelButton = new QPushButton("Cancel");
            cancelButton->setObjectName("cancelButton");
            cancelButton->setCursor(Qt::PointingHandCursor);
            connect(cancelButton, &QPushButton::clicked, dialog, &QDialog::reject);
            buttonLayout->addWidget(cancelButton);
            
            QPushButton *joinBtn = new QPushButton("Join Room");
            joinBtn->setObjectName("joinButton");
            joinBtn->setCursor(Qt::PointingHandCursor);
            connect(joinBtn, &QPushButton::clicked, [this, dialog, passwordInput, item]() {
                QString password = passwordInput->text();
                if (password.isEmpty()) {
                    CustomDialog::showWarning(dialog, "Password Required", "Please enter the room password.");
                    return;
                }
                
                // TODO: Verify password with server
                // For now, just emit signal
                dialog->accept();
                emit joinRoomRequested(item.roomId);
            });
            buttonLayout->addWidget(joinBtn);
            buttonLayout->addStretch();
            
            mainLayout->addLayout(buttonLayout);
            
            dialog->exec();
            delete dialog;
        } else {
            // Public room - join directly
            emit joinRoomRequested(item.roomId);
        }
    });
    contentLayout->addWidget(joinButton);
    
    cardLayout->addWidget(contentWidget);
    
    return card;
}


void HomeWindow::setRooms(const QVector<UIRoomInfo> &rooms)
{
    // Convert rooms to auction items for display
    m_allItems.clear();
    
    for (const auto &room : rooms) {
        AuctionItemInfo item;
        item.itemId = 0;
        item.roomId = room.roomId;
        item.name = room.name;
        item.description = QString("%1 participants").arg(room.participants);
        item.imageUrl = "";
        item.currentPrice = 0;
        item.timeRemaining = room.status == "Live" ? "Auction in progress" : "Waiting to start";
        item.roomName = room.name;
        item.status = room.status;
        item.isPrivate = (room.visibility == "private");
        m_allItems.append(item);
    }
    
    refreshResults();
}
