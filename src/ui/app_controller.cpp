#include "app_controller.h"
#include "common/custom_dialog.h"
#include <QDebug>
#include <QMessageBox>
#include <QFile>
#include <QFileInfo>
#include <QMenu>

AppController::AppController(QObject *parent)
    : QObject(parent)
    , m_loginWindow(nullptr)
    , m_signUpWindow(nullptr)
    , m_homeWindow(nullptr)
    , m_roomsWindow(nullptr)
    , m_accountWindow(nullptr)
    , m_historyWindow(nullptr)
    , m_sellerDashboard(nullptr)
    , m_buyerRoom(nullptr)
    , m_networkClient(nullptr)
    , m_notificationTimer(nullptr)
    , m_refreshTimer(nullptr)
    , m_trayIcon(nullptr)
    , m_currentUserId(0)
    , m_currentRoomId(0)
    , m_currentRoomCreatorId(0)
    , m_currentBalance(0)
    , m_isRoomOwner(false)
    , m_pendingImageItemId(0)
{
    m_loginWindow = new LoginWindow();
    m_signUpWindow = new SignUpWindow();
    m_homeWindow = new HomeWindow();
    m_roomsWindow = new RoomsWindow();
    m_accountWindow = new AccountWindow();
    m_historyWindow = new HistoryWindow();
    m_sellerDashboard = new AuctionRoomSeller();
    m_buyerRoom = new AuctionRoomBuyer();
    m_networkClient = new NetworkClient(this);
    
    m_notificationTimer = new QTimer(this);
    m_notificationTimer->setInterval(30000);
    connect(m_notificationTimer, &QTimer::timeout, this, &AppController::pollNotifications);
    
    m_refreshTimer = new QTimer(this);
    m_refreshTimer->setInterval(5000);
    connect(m_refreshTimer, &QTimer::timeout, this, &AppController::refreshCurrentView);
    
    m_trayIcon = new QSystemTrayIcon(this);
    m_trayIcon->setToolTip("Auction App");
    
    setupConnections();
    setupNetworkConnections();
}

AppController::~AppController()
{
    if (m_notificationTimer) m_notificationTimer->stop();
    if (m_refreshTimer) m_refreshTimer->stop();
    delete m_loginWindow;
    delete m_signUpWindow;
    delete m_homeWindow;
    delete m_roomsWindow;
    delete m_accountWindow;
    delete m_historyWindow;
    delete m_sellerDashboard;
    delete m_buyerRoom;
}

bool AppController::connectToServer(const QString &host, quint16 port)
{
    return m_networkClient->connectToServer(host, port);
}

bool AppController::isConnected() const
{
    return m_networkClient->isConnected();
}

void AppController::setupConnections()
{
    connect(m_loginWindow, &LoginWindow::loginRequested, this, &AppController::handleLogin);
    connect(m_loginWindow, &LoginWindow::signUpRequested, this, &AppController::showSignUpWindow);
    connect(m_signUpWindow, &SignUpWindow::signUpRequested, this, &AppController::handleSignUp);
    connect(m_signUpWindow, &SignUpWindow::signInRequested, this, &AppController::showLoginWindow);
    
    connect(m_homeWindow, &HomeWindow::navigateToRooms, this, &AppController::showRoomsWindow);
    connect(m_homeWindow, &HomeWindow::navigateToAccount, this, &AppController::showAccountWindow);
    connect(m_homeWindow, &HomeWindow::searchRequested, this, &AppController::handleSearch);
    connect(m_homeWindow, &HomeWindow::joinRoomRequested, this, &AppController::showBuyerRoom);
    connect(m_homeWindow, &HomeWindow::logoutRequested, this, &AppController::handleLogout);
    
    connect(m_accountWindow, &AccountWindow::viewHistoryRequested, this, &AppController::showHistoryWindow);
    connect(m_accountWindow, &AccountWindow::navigateToHome, this, &AppController::showHomeWindow);
    connect(m_accountWindow, &AccountWindow::navigateToRooms, this, &AppController::showRoomsWindow);
    connect(m_accountWindow, &AccountWindow::depositRequested, this, [this](double amount) {
        handleDeposit(static_cast<int64_t>(amount));
    });
    connect(m_accountWindow, &AccountWindow::redeemRequested, this, [this](double amount) {
        handleRedeem(static_cast<int64_t>(amount));
    });
    connect(m_accountWindow, &AccountWindow::updateProfileRequested, this, [this](const QString &username, const QString &email) {
        Q_UNUSED(username);
        handleUpdateProfile(email, "", "");
    });
    connect(m_accountWindow, &AccountWindow::updateBankRequested, this, [this](const QString &bankName, const QString &accountNumber) {
        handleUpdateProfile("", accountNumber, bankName);
    });
    
    connect(m_historyWindow, &HistoryWindow::navigateToHome, this, &AppController::showHomeWindow);
    connect(m_historyWindow, &HistoryWindow::navigateToRooms, this, &AppController::showRoomsWindow);
    connect(m_historyWindow, &HistoryWindow::navigateToAccount, this, &AppController::showAccountWindow);
    
    connect(m_roomsWindow, &RoomsWindow::manageRoomRequested, this, &AppController::showSellerDashboard);
    connect(m_roomsWindow, &RoomsWindow::navigateToHome, this, &AppController::showHomeWindow);
    connect(m_roomsWindow, &RoomsWindow::navigateToAccount, this, &AppController::showAccountWindow);
    connect(m_roomsWindow, &RoomsWindow::createRoomRequested, this, &AppController::handleCreateRoom);
    connect(m_roomsWindow, &RoomsWindow::refreshRequested, this, &AppController::handleRefreshRooms);
    
    connect(m_sellerDashboard, &AuctionRoomSeller::backToRoomsRequested, this, [this]() {
        handleLeaveRoom();
        showRoomsWindow();
    });
    connect(m_sellerDashboard, &AuctionRoomSeller::createItemRequested, this, &AppController::handleCreateItem);
    connect(m_sellerDashboard, &AuctionRoomSeller::deleteItemRequested, this, &AppController::handleDeleteItem);
    connect(m_sellerDashboard, &AuctionRoomSeller::startAuctionRequested, this, &AppController::handleStartAuction);
    connect(m_sellerDashboard, &AuctionRoomSeller::sendChatRequested, this, &AppController::handleSendChat);
    
    connect(m_buyerRoom, &AuctionRoomBuyer::exitRoomRequested, this, [this]() {
        handleLeaveRoom();
        showHomeWindow();
    });
    connect(m_buyerRoom, &AuctionRoomBuyer::placeBidRequested, this, [this](double amount) {
        for (const auto &item : m_cachedItems) {
            if (item.status == "active") {
                handlePlaceBid(item.itemId, static_cast<int64_t>(amount));
                break;
            }
        }
    });
    connect(m_buyerRoom, &AuctionRoomBuyer::buyNowRequested, this, [this]() {
        for (const auto &item : m_cachedItems) {
            if (item.status == "active") {
                handleBuyNow(item.itemId);
                break;
            }
        }
    });
    connect(m_buyerRoom, &AuctionRoomBuyer::sendChatRequested, this, &AppController::handleSendChat);
}

void AppController::setupNetworkConnections()
{
    connect(m_networkClient, &NetworkClient::connected, this, &AppController::onConnected);
    connect(m_networkClient, &NetworkClient::disconnected, this, &AppController::onDisconnected);
    connect(m_networkClient, &NetworkClient::error, this, &AppController::onNetworkError);
    connect(m_networkClient, &NetworkClient::loginResponse, this, &AppController::onLoginResponse);
    connect(m_networkClient, &NetworkClient::registerResponse, this, &AppController::onRegisterResponse);
    connect(m_networkClient, &NetworkClient::createRoomResponse, this, &AppController::onCreateRoomResponse);
    connect(m_networkClient, &NetworkClient::joinRoomResponse, this, &AppController::onJoinRoomResponse);
    connect(m_networkClient, &NetworkClient::leaveRoomResponse, this, &AppController::onLeaveRoomResponse);
    connect(m_networkClient, &NetworkClient::roomListReceived, this, &AppController::onRoomListReceived);
    connect(m_networkClient, &NetworkClient::roomStatsReceived, this, &AppController::onRoomStatsReceived);
    connect(m_networkClient, &NetworkClient::itemsReceived, this, &AppController::onItemsReceived);
    connect(m_networkClient, &NetworkClient::createItemResponse, this, &AppController::onCreateItemResponse);
    connect(m_networkClient, &NetworkClient::deleteItemResponse, this, &AppController::onDeleteItemResponse);
    connect(m_networkClient, &NetworkClient::startAuctionResponse, this, &AppController::onStartAuctionResponse);
    connect(m_networkClient, &NetworkClient::bidResponse, this, &AppController::onBidResponse);
    connect(m_networkClient, &NetworkClient::buyNowResponse, this, &AppController::onBuyNowResponse);
    connect(m_networkClient, &NetworkClient::depositResponse, this, &AppController::onDepositResponse);
    connect(m_networkClient, &NetworkClient::redeemResponse, this, &AppController::onRedeemResponse);
    connect(m_networkClient, &NetworkClient::userInfoReceived, this, &AppController::onUserInfoReceived);
    connect(m_networkClient, &NetworkClient::historyReceived, this, &AppController::onHistoryReceived);
    connect(m_networkClient, &NetworkClient::notificationsReceived, this, &AppController::onNotificationsReceived);
    connect(m_networkClient, &NetworkClient::uploadImageResponse, this, &AppController::onUploadImageResponse);
    connect(m_networkClient, &NetworkClient::bidNotification, this, &AppController::onBidNotification);
    connect(m_networkClient, &NetworkClient::outbidNotification, this, &AppController::onOutbidNotification);
    connect(m_networkClient, &NetworkClient::chatMessageReceived, this, &AppController::onChatMessageReceived);
    connect(m_networkClient, &NetworkClient::timerUpdate, this, &AppController::onTimerUpdate);
    connect(m_networkClient, &NetworkClient::itemSold, this, &AppController::onItemSold);
    connect(m_networkClient, &NetworkClient::auctionFinished, this, &AppController::onAuctionFinished);
}

void AppController::start() { showLoginWindow(); }

void AppController::handleLogin(const QString &email, const QString &password)
{
    if (email.isEmpty() || password.isEmpty()) {
        CustomDialog::showWarning(m_loginWindow, "Login Failed", "Please enter both email and password.");
        return;
    }
    if (!m_networkClient->isConnected()) {
        if (!connectToServer()) {
            CustomDialog::showError(m_loginWindow, "Connection Error", "Cannot connect to server.");
            return;
        }
    }
    m_networkClient->sendLogin(email, password);
    m_currentEmail = email;
    m_currentUsername = email.split("@").first();
}

void AppController::onLoginResponse(bool success, const QString &message, uint32_t userId)
{
    qDebug() << "[AppController] onLoginResponse called - success:" << success 
             << "userId:" << userId << "message:" << message;
    
    if (success) {
        m_currentUserId = userId;
        qDebug() << "[AppController] Login successful, starting notification timer";
        m_notificationTimer->start();
        
        qDebug() << "[AppController] Requesting user info";
        m_networkClient->sendGetUserInfo();
        
        qDebug() << "[AppController] Setting username:" << m_currentUsername;
        m_homeWindow->setUsername(m_currentUsername);
        
        qDebug() << "[AppController] Showing home window";
        showHomeWindow();
        
        qDebug() << "[AppController] Requesting room list";
        m_networkClient->sendListRooms();
    } else {
        qDebug() << "[AppController] Login failed, showing error dialog";
        CustomDialog::showError(m_loginWindow, "Login Failed", message);
    }
}

void AppController::handleSignUp(const QString &email, const QString &password,
                                const QString &bankAccount, const QString &bankName)
{
    QString username = email.split("@").first(); // Extract username from email
    
    if (username.isEmpty() || password.isEmpty() || email.isEmpty() || bankAccount.isEmpty() || bankName.isEmpty()) {
        CustomDialog::showWarning(m_signUpWindow, "Sign Up Failed", "Please fill in all fields.");
        return;
    }
    if (!m_networkClient->isConnected()) {
        if (!connectToServer()) {
            CustomDialog::showError(m_signUpWindow, "Connection Error", "Cannot connect to server.");
            return;
        }
    }
    m_networkClient->sendRegister(username, password, email, bankAccount, bankName);
}

void AppController::onRegisterResponse(bool success, const QString &message)
{
    if (success) {
        CustomDialog::showSuccess(m_signUpWindow, "Sign Up Successful", "Your account has been created!");
        showLoginWindow();
    } else {
        CustomDialog::showError(m_signUpWindow, "Sign Up Failed", message);
    }
}

void AppController::showSignUpWindow() { showWindow(m_signUpWindow); }

void AppController::showLoginWindow()
{
    m_notificationTimer->stop();
    m_refreshTimer->stop();
    showWindow(m_loginWindow);
}

void AppController::handleLogout()
{
    m_notificationTimer->stop();
    m_refreshTimer->stop();
    m_currentUserId = 0;
    m_currentRoomId = 0;
    m_currentUsername.clear();
    m_currentEmail.clear();
    m_currentBalance = 0;
    m_cachedRooms.clear();
    m_cachedItems.clear();
    m_unreadNotifications.clear();
    m_networkClient->disconnectFromServer();
    showLoginWindow();
}

void AppController::showHomeWindow()
{
    m_homeWindow->resetNavigation();
    m_refreshTimer->stop();
    if (m_networkClient->isConnected()) {
        m_cachedItems.clear();  // Clear old items before loading new ones
        m_networkClient->sendListRooms();
        m_networkClient->sendSearchItem("");  // Load all items
    }
    showWindow(m_homeWindow);
}

void AppController::showRoomsWindow()
{
    m_roomsWindow->resetNavigation();
    m_refreshTimer->stop();
    if (m_networkClient->isConnected()) m_networkClient->sendListRooms();
    showWindow(m_roomsWindow);
}

void AppController::showAccountWindow()
{
    if (m_networkClient->isConnected()) m_networkClient->sendGetUserInfo();
    m_accountWindow->resetNavigation();
    showWindow(m_accountWindow);
}

void AppController::showHistoryWindow()
{
    if (m_networkClient->isConnected()) m_networkClient->sendViewHistory();
    m_historyWindow->resetNavigation();
    showWindow(m_historyWindow);
}

void AppController::showWindow(QWidget *window)
{
    qDebug() << "[AppController] showWindow called for:" << window->metaObject()->className();

    m_loginWindow->hide();
    m_signUpWindow->hide();
    m_homeWindow->hide();
    m_roomsWindow->hide();
    m_accountWindow->hide();
    m_historyWindow->hide();
    m_sellerDashboard->hide();
    m_buyerRoom->hide();

    if (window == m_homeWindow || window == m_roomsWindow || window == m_accountWindow ||
        window == m_historyWindow || window == m_sellerDashboard || window == m_buyerRoom) {
        window->setGeometry(100, 100, 1400, 900);
    }

    qDebug() << "[AppController] Showing window:" << window->metaObject()->className();

    // Apply fade-in animation for smooth transitions
    fadeInWindow(window);

    qDebug() << "[AppController] Window visible:" << window->isVisible();
}

void AppController::fadeInWindow(QWidget *window)
{
    // Create or get opacity effect
    QGraphicsOpacityEffect *effect = qobject_cast<QGraphicsOpacityEffect*>(window->graphicsEffect());
    if (!effect) {
        effect = new QGraphicsOpacityEffect(window);
        window->setGraphicsEffect(effect);
    }

    // Start with fully transparent
    effect->setOpacity(0.0);

    // Show the window first
    window->show();
    window->raise();
    window->activateWindow();

    // Create fade-in animation
    QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
    animation->setDuration(200);  // 200ms for smooth but quick transition
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->setEasingCurve(QEasingCurve::OutCubic);

    // Clean up animation when done
    connect(animation, &QPropertyAnimation::finished, animation, &QPropertyAnimation::deleteLater);

    animation->start();
}

void AppController::showSellerDashboard(int roomId)
{
    m_currentRoomId = roomId;
    m_isRoomOwner = true;
    for (const auto &room : m_cachedRooms) {
        if (room.roomId == static_cast<uint32_t>(roomId)) {
            m_currentRoomName = room.name;
            m_sellerDashboard->setRoomName(room.name);
            break;
        }
    }
    if (m_networkClient->isConnected()) {
        m_networkClient->sendViewItems(roomId);
        m_networkClient->sendGetRoomStats(roomId);
    }
    m_refreshTimer->start();
    showWindow(m_sellerDashboard);
}

void AppController::showBuyerRoom(int roomId)
{
    handleJoinRoom(roomId, "");
}

// Room Operations
void AppController::handleCreateRoom(const QString &name, const QString &description, bool isPrivate, const QString &pin)
{
    if (m_networkClient->isConnected()) m_networkClient->sendCreateRoom(name, description, isPrivate, pin);
}

void AppController::handleJoinRoom(uint32_t roomId, const QString &pin)
{
    if (m_networkClient->isConnected()) {
        m_currentRoomId = roomId;
        m_networkClient->sendJoinRoom(roomId, pin);
    }
}

void AppController::handleLeaveRoom()
{
    if (m_networkClient->isConnected() && m_currentRoomId > 0) m_networkClient->sendLeaveRoom(m_currentRoomId);
    m_refreshTimer->stop();
}

void AppController::handleRefreshRooms()
{
    if (m_networkClient->isConnected()) m_networkClient->sendListRooms();
}

// Item Operations
void AppController::handleCreateItem(const QString &name, const QString &description,
                                     int64_t startPrice, int64_t buyNowPrice, uint32_t duration, const QString &imagePath)
{
    if (m_networkClient->isConnected() && m_currentRoomId > 0) {
        m_networkClient->sendCreateItem(m_currentRoomId, name, description, startPrice, buyNowPrice, duration);
        if (!imagePath.isEmpty()) {
            m_pendingImagePath = imagePath;
            QFile file(imagePath);
            if (file.open(QIODevice::ReadOnly)) {
                m_pendingImageData = file.readAll();
                file.close();
            }
        }
    }
}

void AppController::handleDeleteItem(uint32_t itemId)
{
    if (m_networkClient->isConnected()) m_networkClient->sendDeleteItem(itemId);
}

void AppController::handleStartAuction()
{
    if (m_networkClient->isConnected() && m_currentRoomId > 0) m_networkClient->sendStartAuction(m_currentRoomId);
}

void AppController::handleRefreshItems()
{
    if (m_networkClient->isConnected() && m_currentRoomId > 0) m_networkClient->sendViewItems(m_currentRoomId);
}

// Auction Operations
void AppController::handlePlaceBid(uint32_t itemId, int64_t amount)
{
    if (m_networkClient->isConnected()) m_networkClient->sendPlaceBid(itemId, amount);
}

void AppController::handleBuyNow(uint32_t itemId)
{
    if (m_networkClient->isConnected()) m_networkClient->sendBuyNow(itemId);
}

// Chat
void AppController::handleSendChat(const QString &message)
{
    if (m_networkClient->isConnected() && m_currentRoomId > 0) m_networkClient->sendChatMessage(m_currentRoomId, message);
}

// Account Operations
void AppController::handleDeposit(int64_t amount)
{
    if (m_networkClient->isConnected()) m_networkClient->sendDeposit(amount);
}

void AppController::handleRedeem(int64_t amount)
{
    if (m_networkClient->isConnected()) m_networkClient->sendRedeem(amount);
}

void AppController::handleUpdateProfile(const QString &email, const QString &bankAccount, const QString &bankName)
{
    Q_UNUSED(email); Q_UNUSED(bankAccount); Q_UNUSED(bankName);
}

void AppController::handleRefreshUserInfo()
{
    if (m_networkClient->isConnected()) m_networkClient->sendGetUserInfo();
}

void AppController::handleRefreshHistory()
{
    if (m_networkClient->isConnected()) m_networkClient->sendViewHistory();
}

void AppController::handleSearch(const QString &query)
{
    if (m_networkClient->isConnected()) m_networkClient->sendListRooms(query);
}

// Network Response Handlers
void AppController::onConnected() { qDebug() << "Connected to server"; }

void AppController::onDisconnected()
{
    qDebug() << "Disconnected from server";
    m_notificationTimer->stop();
    m_refreshTimer->stop();
}

void AppController::onNetworkError(const QString &error)
{
    qWarning() << "Network error:" << error;
    CustomDialog::showError(nullptr, "Network Error", error);
}

void AppController::onRoomListReceived(const QVector<RoomData> &rooms)
{
    m_cachedRooms = rooms;
    QVector<UIRoomInfo> uiRooms = convertRoomData(rooms);
    m_homeWindow->setRooms(uiRooms);
    
    QVector<UIRoomInfo> myRooms;
    for (const auto &room : uiRooms) {
        if (room.createdBy == m_currentUserId) myRooms.append(room);
    }
    m_roomsWindow->setRooms(myRooms);
}

void AppController::onItemsReceived(const QVector<ItemData> &items)
{
    m_cachedItems.append(items);  // Accumulate items (server sends one by one via ITEM_INFO_NOTIFY)
    
    // Update seller dashboard if in seller view
    m_sellerDashboard->setItems(m_cachedItems);
    
    // Update home window with items
    QVector<AuctionItemInfo> homeItems;
    for (const auto &item : m_cachedItems) {
        AuctionItemInfo homeItem;
        homeItem.itemId = item.itemId;
        homeItem.roomId = item.roomId;
        homeItem.name = item.name;
        homeItem.description = item.description;
        homeItem.imageUrl = item.imageUrl;
        homeItem.currentPrice = static_cast<double>(item.currentPrice);
        homeItem.timeRemaining = QString("%1s").arg(item.remainingSec);
        homeItem.roomName = "";  // Will be filled from room data
        homeItem.status = item.status;
        homeItem.isPrivate = false;  // Will be filled from room data
        homeItems.append(homeItem);
    }
    m_homeWindow->setAuctionItems(homeItems);
    
    // Update buyer room with active item
    for (const auto &item : m_cachedItems) {
        if (item.status == "active") {
            AuctionItem auctionItem;
            auctionItem.itemId = item.itemId;
            auctionItem.name = item.name;
            auctionItem.description = item.description;
            auctionItem.currentBid = item.currentPrice;
            auctionItem.buyNowPrice = item.buyNowPrice;
            auctionItem.timeRemaining = item.remainingSec;
            auctionItem.imageUrl = item.imageUrl;
            m_buyerRoom->setCurrentItem(auctionItem);
            break;
        }
    }
}

void AppController::onUserInfoReceived(const QString &username, const QString &email,
                                       const QString &bankAccount, const QString &bankName, int64_t balance)
{
    m_currentUsername = username;
    m_currentEmail = email;
    m_currentBalance = balance;
    
    AccountInfo info;
    info.username = username;
    info.email = email;
    info.balance = static_cast<double>(balance);
    info.bankName = bankName;
    info.accountNumber = bankAccount;
    m_accountWindow->setAccountInfo(info);
    m_homeWindow->setUsername(username);
}

void AppController::onHistoryReceived(const QVector<BidHistoryData> &history)
{
    m_historyWindow->setHistoryItems(convertHistoryData(history));
}

void AppController::onDepositResponse(bool success, const QString &message, int64_t newBalance)
{
    if (success) {
        m_currentBalance = newBalance;
        CustomDialog::showSuccess(m_accountWindow, "Deposit Successful", QString("New balance: %1 VND").arg(newBalance));
        m_networkClient->sendGetUserInfo();
    } else {
        CustomDialog::showError(m_accountWindow, "Deposit Failed", message);
    }
}

void AppController::onRedeemResponse(bool success, const QString &message, int64_t newBalance)
{
    if (success) {
        m_currentBalance = newBalance;
        CustomDialog::showSuccess(m_accountWindow, "Redeem Successful", QString("New balance: %1 VND").arg(newBalance));
        m_networkClient->sendGetUserInfo();
    } else {
        CustomDialog::showError(m_accountWindow, "Redeem Failed", message);
    }
}

void AppController::onCreateRoomResponse(bool success, const QString &message, uint32_t roomId)
{
    if (success) {
        CustomDialog::showSuccess(m_roomsWindow, "Room Created", QString("Room created! ID: %1").arg(roomId));
        handleRefreshRooms();
    } else {
        CustomDialog::showError(m_roomsWindow, "Create Room Failed", message);
    }
}

void AppController::onJoinRoomResponse(bool success, const QString &message, uint32_t creatorId)
{
    qDebug() << "[AppController] onJoinRoomResponse - success:" << success
             << "creatorId:" << creatorId << "m_currentUserId:" << m_currentUserId
             << "m_currentRoomId:" << m_currentRoomId;

    if (success) {
        m_currentRoomCreatorId = creatorId;
        m_isRoomOwner = (creatorId == m_currentUserId);

        qDebug() << "[AppController] isRoomOwner:" << m_isRoomOwner;

        for (const auto &room : m_cachedRooms) {
            if (room.roomId == m_currentRoomId) {
                m_currentRoomName = room.name;
                qDebug() << "[AppController] Found room name:" << m_currentRoomName;
                break;
            }
        }

        if (m_isRoomOwner) {
            qDebug() << "[AppController] Opening seller dashboard";
            showSellerDashboard(m_currentRoomId);
        } else {
            qDebug() << "[AppController] Opening buyer room";
            m_buyerRoom->setRoomName(m_currentRoomName);
            m_networkClient->sendViewItems(m_currentRoomId);
            m_refreshTimer->start();
            showWindow(m_buyerRoom);
        }
    } else {
        CustomDialog::showError(m_homeWindow, "Join Room Failed", message);
    }
}

void AppController::onLeaveRoomResponse(bool success, const QString &message)
{
    Q_UNUSED(message);
    if (success) {
        m_currentRoomId = 0;
        m_currentRoomCreatorId = 0;
        m_isRoomOwner = false;
        m_cachedItems.clear();
    }
}

void AppController::onCreateItemResponse(bool success, const QString &message, uint32_t itemId)
{
    if (success) {
        CustomDialog::showSuccess(m_sellerDashboard, "Item Created", "Item created successfully!");
        if (!m_pendingImagePath.isEmpty() && !m_pendingImageData.isEmpty()) {
            m_pendingImageItemId = itemId;
            QFileInfo fileInfo(m_pendingImagePath);
            m_networkClient->sendUploadImage(itemId, fileInfo.fileName(), m_pendingImageData);
            m_pendingImagePath.clear();
            m_pendingImageData.clear();
        }
        handleRefreshItems();
    } else {
        CustomDialog::showError(m_sellerDashboard, "Create Item Failed", message);
    }
}

void AppController::onDeleteItemResponse(bool success, const QString &message)
{
    if (success) {
        CustomDialog::showSuccess(m_sellerDashboard, "Item Deleted", "Item deleted!");
        handleRefreshItems();
    } else {
        CustomDialog::showError(m_sellerDashboard, "Delete Item Failed", message);
    }
}

void AppController::onStartAuctionResponse(bool success, const QString &message)
{
    if (success) {
        CustomDialog::showSuccess(m_sellerDashboard, "Auction Started", "Auction has started!");
        m_sellerDashboard->onAuctionStarted();
        handleRefreshItems();
        updateRoomStats();
    } else {
        CustomDialog::showError(m_sellerDashboard, "Start Auction Failed", message);
    }
}

void AppController::onBidResponse(bool success, const QString &message)
{
    if (success) {
        CustomDialog::showSuccess(m_buyerRoom, "Bid Placed", "Your bid was placed!");
    } else {
        CustomDialog::showError(m_buyerRoom, "Bid Failed", message);
    }
}

void AppController::onBuyNowResponse(bool success, const QString &message)
{
    if (success) {
        CustomDialog::showSuccess(m_buyerRoom, "Purchase Complete", "Congratulations!");
    } else {
        CustomDialog::showError(m_buyerRoom, "Buy Now Failed", message);
    }
}

void AppController::onRoomStatsReceived(uint32_t totalItems, uint32_t activeItems, uint32_t soldItems,
                                        uint32_t participants, int64_t revenue, uint32_t totalBids)
{
    m_sellerDashboard->setRoomStats(totalItems, activeItems, soldItems, participants, revenue, totalBids);
}

void AppController::onNotificationsReceived(const QVector<NotificationData> &notifications)
{
    m_unreadNotifications.clear();
    for (const auto &notif : notifications) {
        if (!notif.isRead) m_unreadNotifications.append(notif);
    }
}

void AppController::onUploadImageResponse(bool success, const QString &message, const QString &imageUrl)
{
    Q_UNUSED(imageUrl);
    if (success) {
        qDebug() << "Image uploaded:" << imageUrl;
        handleRefreshItems();
    } else {
        qWarning() << "Image upload failed:" << message;
    }
}

// Real-time Notification Handlers
void AppController::onBidNotification(uint32_t itemId, int64_t newPrice, uint32_t winnerId, const QString &winnerName)
{
    Q_UNUSED(winnerId);
    for (auto &item : m_cachedItems) {
        if (item.itemId == itemId) { item.currentPrice = newPrice; break; }
    }
    m_buyerRoom->updateBid(itemId, newPrice, winnerName);
    m_sellerDashboard->updateBid(itemId, newPrice, winnerName);
}

void AppController::onOutbidNotification(uint32_t itemId, const QString &itemName, int64_t newBid, const QString &bidderName)
{
    Q_UNUSED(itemId);
    showOutbidPopup(itemName, newBid, bidderName);
    showSystemNotification("You've been outbid!", QString("%1 bid %2 VND on %3").arg(bidderName).arg(newBid).arg(itemName));
}

void AppController::onChatMessageReceived(uint32_t senderId, const QString &senderName, const QString &message)
{
    Q_UNUSED(senderId);
    m_buyerRoom->addChatMessage(senderName, message);
    m_sellerDashboard->addChatMessage(senderName, message);
}

void AppController::onTimerUpdate(uint32_t itemId, uint32_t remainingSec)
{
    m_buyerRoom->updateTimer(itemId, remainingSec);
    m_sellerDashboard->updateTimer(itemId, remainingSec);
}

void AppController::onItemSold(uint32_t itemId, uint32_t winnerId, const QString &winnerName, int64_t finalPrice)
{
    for (auto &item : m_cachedItems) {
        if (item.itemId == itemId) { item.status = "sold"; item.currentPrice = finalPrice; break; }
    }
    if (winnerId == m_currentUserId) {
        CustomDialog::showSuccess(m_buyerRoom, "Congratulations!", "You won the auction!");
    }
    m_buyerRoom->showItemSold(winnerName, finalPrice);
    m_sellerDashboard->showItemSold(winnerName, finalPrice);
}

void AppController::onAuctionFinished(bool hasMoreItems)
{
    if (hasMoreItems) {
        handleRefreshItems();
    } else {
        CustomDialog::showInfo(m_buyerRoom, "Auction Ended", "All items have been auctioned.");
    }
}

// Periodic Tasks
void AppController::pollNotifications()
{
    if (m_networkClient->isConnected()) m_networkClient->sendGetNotifications();
}

void AppController::refreshCurrentView()
{
    if (m_networkClient->isConnected() && m_currentRoomId > 0) m_networkClient->sendViewItems(m_currentRoomId);
}

// Helper Methods
void AppController::updateRoomStats()
{
    if (m_networkClient->isConnected() && m_currentRoomId > 0) m_networkClient->sendGetRoomStats(m_currentRoomId);
}

void AppController::showOutbidPopup(const QString &itemName, int64_t newBid, const QString &bidderName)
{
    QString msg = QString("You've been outbid on %1!\n%2 bid %3 VND").arg(itemName).arg(bidderName).arg(newBid);
    CustomDialog::showWarning(nullptr, "Outbid!", msg);
}

void AppController::showSystemNotification(const QString &title, const QString &message)
{
    if (m_trayIcon && m_trayIcon->isSystemTrayAvailable()) {
        m_trayIcon->showMessage(title, message, QSystemTrayIcon::Information, 5000);
    }
}

QVector<UIRoomInfo> AppController::convertRoomData(const QVector<RoomData> &rooms)
{
    QVector<UIRoomInfo> result;
    for (const auto &room : rooms) {
        UIRoomInfo info;
        info.roomId = room.roomId;
        info.name = room.name;
        info.status = room.isActive ? "Live" : "Upcoming";
        info.visibility = room.type;
        info.participants = room.userCount;
        info.items = 0;
        info.createdBy = room.createdBy;
        result.append(info);
    }
    return result;
}

QVector<HistoryItem> AppController::convertHistoryData(const QVector<BidHistoryData> &history)
{
    QVector<HistoryItem> result;
    for (const auto &bid : history) {
        HistoryItem item;
        item.type = HistoryFilter::Bids;
        item.description = QString("Bid on %1").arg(bid.itemName);
        item.timestamp = QDateTime::fromString(bid.bidTime, Qt::ISODate);
        item.amount = static_cast<double>(bid.bidAmount);
        item.status = "Placed";
        result.append(item);
    }
    return result;
}
