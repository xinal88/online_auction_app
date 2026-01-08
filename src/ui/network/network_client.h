#ifndef NETWORK_CLIENT_H
#define NETWORK_CLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QByteArray>
#include <QVector>
#include <QMap>

extern "C" {
    #include "../../common/protocol.h"
}

struct RoomData {
    uint32_t roomId;
    QString name;
    QString type;
    QString description;
    uint16_t userCount;
    bool isActive;
    uint32_t createdBy;
};

struct ItemData {
    uint32_t itemId;
    uint32_t roomId;
    QString name;
    QString description;
    int64_t currentPrice;
    int64_t buyNowPrice;
    uint32_t remainingSec;
    QString status;
    QString imageUrl;
};

struct NotificationData {
    uint32_t notificationId;
    QString type;
    QString title;
    QString message;
    uint32_t itemId;
    uint32_t roomId;
    bool isRead;
};

struct BidHistoryData {
    QString bidTime;
    QString itemName;
    int64_t bidAmount;
};

class NetworkClient : public QObject
{
    Q_OBJECT

public:
    explicit NetworkClient(QObject *parent = nullptr);
    ~NetworkClient();
    
    bool connectToServer(const QString &host, quint16 port);
    void disconnectFromServer();
    bool isConnected() const;
    
    uint32_t getCurrentUserId() const { return m_currentUserId; }
    uint32_t getCurrentRoomId() const { return m_currentRoomId; }
    
    // Authentication
    void sendLogin(const QString &username, const QString &password);
    void sendRegister(const QString &username, const QString &password,
                     const QString &email, const QString &bankAccount, const QString &bankName);
    
    // Room operations
    void sendCreateRoom(const QString &roomName, const QString &description, 
                       bool isPrivate, const QString &pin = "");
    void sendJoinRoom(uint32_t roomId, const QString &pin = "");
    void sendLeaveRoom(uint32_t roomId);
    void sendListRooms(const QString &query = "");
    void sendGetRoomStats(uint32_t roomId);
    void sendSearchItem(const QString &query = "");  // Search all items
    
    // Item operations
    void sendViewItems(uint32_t roomId);
    void sendCreateItem(uint32_t roomId, const QString &name, const QString &description,
                       int64_t startPrice, int64_t buyNowPrice, uint32_t duration);
    void sendDeleteItem(uint32_t itemId);
    void sendStartAuction(uint32_t roomId);
    
    // Auction operations
    void sendPlaceBid(uint32_t itemId, int64_t amount);
    void sendBuyNow(uint32_t itemId);
    
    // Chat
    void sendChatMessage(uint32_t roomId, const QString &message);
    
    // Account operations
    void sendDeposit(int64_t amount);
    void sendRedeem(int64_t amount);
    void sendGetUserInfo();
    void sendViewHistory();
    
    // Notifications
    void sendGetNotifications();
    void sendMarkNotificationRead(uint32_t notificationId);
    
    // Image upload
    void sendUploadImage(uint32_t itemId, const QString &filename, const QByteArray &imageData);

signals:
    void connected();
    void disconnected();
    void error(const QString &errorMessage);
    
    // Auth responses
    void loginResponse(bool success, const QString &message, uint32_t userId);
    void registerResponse(bool success, const QString &message);
    
    // Room responses
    void createRoomResponse(bool success, const QString &message, uint32_t roomId);
    void joinRoomResponse(bool success, const QString &message, uint32_t creatorId);
    void leaveRoomResponse(bool success, const QString &message);
    void roomListReceived(const QVector<RoomData> &rooms);
    void roomStatsReceived(uint32_t totalItems, uint32_t activeItems, uint32_t soldItems,
                          uint32_t participants, int64_t revenue, uint32_t totalBids);
    
    // Item responses
    void itemsReceived(const QVector<ItemData> &items);
    void createItemResponse(bool success, const QString &message, uint32_t itemId);
    void deleteItemResponse(bool success, const QString &message);
    void startAuctionResponse(bool success, const QString &message);
    
    // Auction responses
    void bidResponse(bool success, const QString &message);
    void buyNowResponse(bool success, const QString &message);
    
    // Account responses
    void depositResponse(bool success, const QString &message, int64_t newBalance);
    void redeemResponse(bool success, const QString &message, int64_t newBalance);
    void userInfoReceived(const QString &username, const QString &email,
                         const QString &bankAccount, const QString &bankName, int64_t balance);
    void historyReceived(const QVector<BidHistoryData> &history);
    
    // Notification responses
    void notificationsReceived(const QVector<NotificationData> &notifications);
    void markNotificationReadResponse(bool success);
    
    // Image upload response
    void uploadImageResponse(bool success, const QString &message, const QString &imageUrl);
    
    // Real-time notifications
    void bidNotification(uint32_t itemId, int64_t newPrice, uint32_t winnerId, const QString &winnerName);
    void outbidNotification(uint32_t itemId, const QString &itemName, int64_t newBid, const QString &bidderName);
    void chatMessageReceived(uint32_t senderId, const QString &senderName, const QString &message);
    void userLeftRoom(uint32_t userId, uint32_t roomId, const QString &username);
    void timerUpdate(uint32_t itemId, uint32_t remainingSec);
    void itemSold(uint32_t itemId, uint32_t winnerId, const QString &winnerName, int64_t finalPrice);
    void auctionFinished(bool hasMoreItems);

private slots:
    void onConnected();
    void onDisconnected();
    void onReadyRead();
    void onError(QAbstractSocket::SocketError socketError);

private:
    void sendMessage(MessageType type, const void *payload, size_t payloadSize);
    void processMessages();
    void handleMessage(MessageType type, const QByteArray &payload);
    
    QTcpSocket *m_socket;
    QByteArray m_receiveBuffer;
    uint32_t m_requestId;
    uint32_t m_currentUserId;
    uint32_t m_currentRoomId;
};

#endif // NETWORK_CLIENT_H
