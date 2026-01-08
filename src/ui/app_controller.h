#ifndef APP_CONTROLLER_H
#define APP_CONTROLLER_H

#include <QObject>
#include <QStackedWidget>
#include <QTimer>
#include <QSystemTrayIcon>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include "auth/login_window.h"
#include "auth/signup_window.h"
#include "home/home_window.h"
#include "rooms/rooms_window.h"
#include "account/account_window.h"
#include "history/history_window.h"
#include "auction/auction_room_seller.h"
#include "auction/auction_room_buyer.h"
#include "network/network_client.h"

class AppController : public QObject
{
    Q_OBJECT

public:
    explicit AppController(QObject *parent = nullptr);
    ~AppController();
    
    void start();
    
    // Server connection (use WSL IP or localhost)
    // To find WSL IP: run "hostname -I" in WSL terminal
    bool connectToServer(const QString &host = "127.0.0.1", quint16 port = 8888);
    bool isConnected() const;

private slots:
    // Auth handlers
    void handleLogin(const QString &username, const QString &password);
    void handleSignUp(const QString &email, const QString &password, 
                     const QString &bankAccount, const QString &bankName);
    void showSignUpWindow();
    void showLoginWindow();
    void handleLogout();
    
    // Navigation handlers
    void showHomeWindow();
    void showRoomsWindow();
    void showAccountWindow();
    void showHistoryWindow();
    void showSellerDashboard(int roomId);
    void showBuyerRoom(int roomId);
    
    // Room operations
    void handleCreateRoom(const QString &name, const QString &description, 
                         bool isPrivate, const QString &pin);
    void handleJoinRoom(uint32_t roomId, const QString &pin);
    void handleLeaveRoom();
    void handleRefreshRooms();
    
    // Item operations
    void handleCreateItem(const QString &name, const QString &description,
                         int64_t startPrice, int64_t buyNowPrice, uint32_t duration,
                         const QString &imagePath);
    void handleDeleteItem(uint32_t itemId);
    void handleStartAuction();
    void handleRefreshItems();
    
    // Auction operations
    void handlePlaceBid(uint32_t itemId, int64_t amount);
    void handleBuyNow(uint32_t itemId);
    
    // Chat
    void handleSendChat(const QString &message);
    
    // Account operations
    void handleDeposit(int64_t amount);
    void handleRedeem(int64_t amount);
    void handleUpdateProfile(const QString &email, const QString &bankAccount, const QString &bankName);
    void handleRefreshUserInfo();
    void handleRefreshHistory();
    
    // Search handler
    void handleSearch(const QString &query);
    
    // Network response handlers
    void onConnected();
    void onDisconnected();
    void onNetworkError(const QString &error);
    
    void onLoginResponse(bool success, const QString &message, uint32_t userId);
    void onRegisterResponse(bool success, const QString &message);
    void onRoomListReceived(const QVector<RoomData> &rooms);
    void onItemsReceived(const QVector<ItemData> &items);
    void onUserInfoReceived(const QString &username, const QString &email,
                           const QString &bankAccount, const QString &bankName, int64_t balance);
    void onHistoryReceived(const QVector<BidHistoryData> &history);
    void onDepositResponse(bool success, const QString &message, int64_t newBalance);
    void onRedeemResponse(bool success, const QString &message, int64_t newBalance);
    void onCreateRoomResponse(bool success, const QString &message, uint32_t roomId);
    void onJoinRoomResponse(bool success, const QString &message, uint32_t creatorId);
    void onLeaveRoomResponse(bool success, const QString &message);
    void onCreateItemResponse(bool success, const QString &message, uint32_t itemId);
    void onDeleteItemResponse(bool success, const QString &message);
    void onStartAuctionResponse(bool success, const QString &message);
    void onBidResponse(bool success, const QString &message);
    void onBuyNowResponse(bool success, const QString &message);
    void onRoomStatsReceived(uint32_t totalItems, uint32_t activeItems, uint32_t soldItems,
                            uint32_t participants, int64_t revenue, uint32_t totalBids);
    void onNotificationsReceived(const QVector<NotificationData> &notifications);
    void onUploadImageResponse(bool success, const QString &message, const QString &imageUrl);
    
    // Real-time notification handlers
    void onBidNotification(uint32_t itemId, int64_t newPrice, uint32_t winnerId, const QString &winnerName);
    void onOutbidNotification(uint32_t itemId, const QString &itemName, int64_t newBid, const QString &bidderName);
    void onChatMessageReceived(uint32_t senderId, const QString &senderName, const QString &message);
    void onTimerUpdate(uint32_t itemId, uint32_t remainingSec);
    void onItemSold(uint32_t itemId, uint32_t winnerId, const QString &winnerName, int64_t finalPrice);
    void onAuctionFinished(bool hasMoreItems);
    
    // Periodic tasks
    void pollNotifications();
    void refreshCurrentView();

private:
    void setupConnections();
    void setupNetworkConnections();
    void showWindow(QWidget *window);
    void showWindowWithAnimation(QWidget *window);
    void fadeInWindow(QWidget *window);
    void showOutbidPopup(const QString &itemName, int64_t newBid, const QString &bidderName);
    void showSystemNotification(const QString &title, const QString &message);
    void updateRoomStats();
    
    // Convert network data to UI data
    QVector<UIRoomInfo> convertRoomData(const QVector<RoomData> &rooms);
    QVector<HistoryItem> convertHistoryData(const QVector<BidHistoryData> &history);
    
    // Windows
    LoginWindow *m_loginWindow;
    SignUpWindow *m_signUpWindow;
    HomeWindow *m_homeWindow;
    RoomsWindow *m_roomsWindow;
    AccountWindow *m_accountWindow;
    HistoryWindow *m_historyWindow;
    AuctionRoomSeller *m_sellerDashboard;
    AuctionRoomBuyer *m_buyerRoom;
    
    // Network
    NetworkClient *m_networkClient;
    
    // Timers
    QTimer *m_notificationTimer;
    QTimer *m_refreshTimer;
    
    // System tray for notifications
    QSystemTrayIcon *m_trayIcon;
    
    // Current user data
    uint32_t m_currentUserId;
    uint32_t m_currentRoomId;
    uint32_t m_currentRoomCreatorId;
    QString m_currentUsername;
    QString m_currentEmail;
    int64_t m_currentBalance;
    
    // Current room data
    QString m_currentRoomName;
    bool m_isRoomOwner;
    
    // Pending operations
    uint32_t m_pendingImageItemId;
    QString m_pendingImagePath;
    QByteArray m_pendingImageData;
    
    // Cached data
    QVector<RoomData> m_cachedRooms;
    QVector<ItemData> m_cachedItems;
    QVector<NotificationData> m_unreadNotifications;
};

#endif // APP_CONTROLLER_H
