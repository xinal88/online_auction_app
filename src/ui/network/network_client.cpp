#include "network_client.h"
#include <QDebug>
#include <cstring>
#include <QtEndian>

// Cross-platform byte order conversion (RFC 1700 compliant)
#ifdef _WIN32
    // Windows byte order functions
    #include <winsock2.h>
    // htonl, ntohl, htons, ntohs are provided by winsock2.h
    inline uint64_t htobe64(uint64_t x) {
        return ((uint64_t)htonl((uint32_t)x) << 32) | htonl((uint32_t)(x >> 32));
    }
    inline uint64_t be64toh(uint64_t x) {
        return ((uint64_t)ntohl((uint32_t)x) << 32) | ntohl((uint32_t)(x >> 32));
    }
    // Signed 64-bit conversion
    inline int64_t htonll_s(int64_t x) {
        return (int64_t)htobe64((uint64_t)x);
    }
    inline int64_t ntohll_s(int64_t x) {
        return (int64_t)be64toh((uint64_t)x);
    }
#else
    // Unix/Linux byte order functions
    #include <arpa/inet.h>
    #include <endian.h>
    // htonl, ntohl, htons, ntohs, htobe64, be64toh are provided
    inline int64_t htonll_s(int64_t x) {
        return (int64_t)htobe64((uint64_t)x);
    }
    inline int64_t ntohll_s(int64_t x) {
        return (int64_t)be64toh((uint64_t)x);
    }
#endif

NetworkClient::NetworkClient(QObject *parent)
    : QObject(parent)
    , m_socket(new QTcpSocket(this))
    , m_requestId(1)
    , m_currentUserId(0)
    , m_currentRoomId(0)
{
    connect(m_socket, &QTcpSocket::connected, this, &NetworkClient::onConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &NetworkClient::onDisconnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &NetworkClient::onReadyRead);
    connect(m_socket, &QTcpSocket::errorOccurred, this, &NetworkClient::onError);
}

NetworkClient::~NetworkClient()
{
    disconnectFromServer();
}

bool NetworkClient::connectToServer(const QString &host, quint16 port)
{
    qDebug() << "Connecting to server:" << host << ":" << port;
    qDebug() << "sizeof(MessageHeader) =" << sizeof(MessageHeader);
    qDebug() << "sizeof(LoginReq) =" << sizeof(LoginReq);
    m_socket->connectToHost(host, port);
    return m_socket->waitForConnected(3000);
}

void NetworkClient::disconnectFromServer()
{
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->disconnectFromHost();
    }
}

bool NetworkClient::isConnected() const
{
    return m_socket->state() == QAbstractSocket::ConnectedState;
}

// ============================================================================
// AUTHENTICATION
// ============================================================================

void NetworkClient::sendLogin(const QString &username, const QString &password)
{
    LoginReq req;
    memset(&req, 0, sizeof(req));
    strncpy(req.username, username.toUtf8().constData(), sizeof(req.username) - 1);
    strncpy(req.password, password.toUtf8().constData(), sizeof(req.password) - 1);
    
    sendMessage(LOGIN_REQ, &req, sizeof(req));
    qDebug() << "Sent login request for:" << username;
}

void NetworkClient::sendRegister(const QString &username, const QString &password,
                                 const QString &email, const QString &bankAccount, 
                                 const QString &bankName)
{
    RegisterReq req;
    memset(&req, 0, sizeof(req));
    strncpy(req.username, username.toUtf8().constData(), sizeof(req.username) - 1);
    strncpy(req.password, password.toUtf8().constData(), sizeof(req.password) - 1);
    strncpy(req.email, email.toUtf8().constData(), sizeof(req.email) - 1);
    strncpy(req.bank_account, bankAccount.toUtf8().constData(), sizeof(req.bank_account) - 1);
    strncpy(req.bank_name, bankName.toUtf8().constData(), sizeof(req.bank_name) - 1);
    
    sendMessage(REGISTER_REQ, &req, sizeof(req));
    qDebug() << "Sent register request for:" << username;
}

// ============================================================================
// ROOM OPERATIONS
// ============================================================================

void NetworkClient::sendCreateRoom(const QString &roomName, const QString &description,
                                   bool isPrivate, const QString &pin)
{
    CreateRoomReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    strncpy(req.name, roomName.toUtf8().constData(), sizeof(req.name) - 1);
    strncpy(req.description, description.toUtf8().constData(), sizeof(req.description) - 1);
    strncpy(req.room_type, isPrivate ? "private" : "public", sizeof(req.room_type) - 1);
    if (isPrivate && !pin.isEmpty()) {
        strncpy(req.pin, pin.toUtf8().constData(), sizeof(req.pin) - 1);
    }
    
    sendMessage(CREATE_ROOM_REQ, &req, sizeof(req));
    qDebug() << "Sent create room request:" << roomName;
}

void NetworkClient::sendJoinRoom(uint32_t roomId, const QString &pin)
{
    JoinRoomReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.room_id = htonl(roomId);
    if (!pin.isEmpty()) {
        strncpy(req.pin, pin.toUtf8().constData(), sizeof(req.pin) - 1);
    }
    
    sendMessage(JOIN_ROOM_REQ, &req, sizeof(req));
    qDebug() << "Sent join room request:" << roomId;
}

void NetworkClient::sendLeaveRoom(uint32_t roomId)
{
    LeaveRoomReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.room_id = htonl(roomId);
    
    sendMessage(LEAVE_ROOM_REQ, &req, sizeof(req));
    qDebug() << "Sent leave room request:" << roomId;
}

void NetworkClient::sendListRooms(const QString &query)
{
    ListRoomsReq req;
    memset(&req, 0, sizeof(req));
    strncpy(req.query, query.toUtf8().constData(), sizeof(req.query) - 1);
    
    sendMessage(LIST_ROOMS_REQ, &req, sizeof(req));
    qDebug() << "Sent list rooms request";
}

void NetworkClient::sendGetRoomStats(uint32_t roomId)
{
    GetRoomStatsReq req;
    memset(&req, 0, sizeof(req));
    req.room_id = htonl(roomId);
    
    sendMessage(GET_ROOM_STATS_REQ, &req, sizeof(req));
    qDebug() << "Sent get room stats request:" << roomId;
}

void NetworkClient::sendSearchItem(const QString &query)
{
    SearchItemReq req;
    memset(&req, 0, sizeof(req));
    strncpy(req.query, query.toUtf8().constData(), sizeof(req.query) - 1);
    
    sendMessage(SEARCH_ITEM_REQ, &req, sizeof(req));
    qDebug() << "Sent search item request:" << query;
}

// ============================================================================
// ITEM OPERATIONS
// ============================================================================

void NetworkClient::sendViewItems(uint32_t roomId)
{
    ViewItemsReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.room_id = htonl(roomId);
    
    sendMessage(VIEW_ITEMS_REQ, &req, sizeof(req));
    qDebug() << "Sent view items request for room:" << roomId;
}

void NetworkClient::sendCreateItem(uint32_t roomId, const QString &name,
                                   const QString &description, int64_t startPrice,
                                   int64_t buyNowPrice, uint32_t duration)
{
    CreateItemReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.room_id = htonl(roomId);
    strncpy(req.name, name.toUtf8().constData(), sizeof(req.name) - 1);
    strncpy(req.description, description.toUtf8().constData(), sizeof(req.description) - 1);
    req.start_price = htonll_s(startPrice);
    req.buy_now_price = htonll_s(buyNowPrice);
    req.duration_sec = htonl(duration);

    sendMessage(CREATE_ITEM_REQ, &req, sizeof(req));
    qDebug() << "Sent create item request:" << name;
}

void NetworkClient::sendDeleteItem(uint32_t itemId)
{
    DeleteItemReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.item_id = htonl(itemId);
    
    sendMessage(DELETE_ITEM_REQ, &req, sizeof(req));
    qDebug() << "Sent delete item request:" << itemId;
}

void NetworkClient::sendStartAuction(uint32_t roomId)
{
    StartAuctionReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.room_id = htonl(roomId);
    
    sendMessage(START_AUCTION_REQ, &req, sizeof(req));
    qDebug() << "Sent start auction request for room:" << roomId;
}

// ============================================================================
// AUCTION OPERATIONS
// ============================================================================

void NetworkClient::sendPlaceBid(uint32_t itemId, int64_t amount)
{
    BidReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.item_id = htonl(itemId);
    req.bid_amount = htonll_s(amount);

    sendMessage(BID_REQ, &req, sizeof(req));
    qDebug() << "Sent place bid request:" << itemId << amount;
}

void NetworkClient::sendBuyNow(uint32_t itemId)
{
    BuyNowReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.item_id = htonl(itemId);
    
    sendMessage(BUY_NOW_REQ, &req, sizeof(req));
    qDebug() << "Sent buy now request:" << itemId;
}

// ============================================================================
// CHAT
// ============================================================================

void NetworkClient::sendChatMessage(uint32_t roomId, const QString &message)
{
    ChatReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.room_id = htonl(roomId);
    strncpy(req.text, message.toUtf8().constData(), sizeof(req.text) - 1);
    
    sendMessage(CHAT_REQ, &req, sizeof(req));
    qDebug() << "Sent chat message:" << message;
}

// ============================================================================
// ACCOUNT OPERATIONS
// ============================================================================

void NetworkClient::sendDeposit(int64_t amount)
{
    MoneyReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.amount = htonll_s(amount);

    sendMessage(DEPOSIT_REQ, &req, sizeof(req));
    qDebug() << "Sent deposit request:" << amount;
}

void NetworkClient::sendRedeem(int64_t amount)
{
    MoneyReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.amount = htonll_s(amount);

    sendMessage(REDEEM_REQ, &req, sizeof(req));
    qDebug() << "Sent redeem request:" << amount;
}

void NetworkClient::sendGetUserInfo()
{
    GetUserInfoReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    
    sendMessage(GET_USER_INFO_REQ, &req, sizeof(req));
    qDebug() << "Sent get user info request";
}

void NetworkClient::sendViewHistory()
{
    ViewHistoryReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    
    sendMessage(VIEW_HISTORY_REQ, &req, sizeof(req));
    qDebug() << "Sent view history request";
}

// ============================================================================
// NOTIFICATIONS
// ============================================================================

void NetworkClient::sendGetNotifications()
{
    GetNotificationsReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    
    sendMessage(GET_NOTIFICATIONS_REQ, &req, sizeof(req));
    qDebug() << "Sent get notifications request";
}

void NetworkClient::sendMarkNotificationRead(uint32_t notificationId)
{
    MarkNotificationReadReq req;
    memset(&req, 0, sizeof(req));
    req.notification_id = htonl(notificationId);
    
    sendMessage(MARK_NOTIFICATION_READ_REQ, &req, sizeof(req));
    qDebug() << "Sent mark notification read:" << notificationId;
}

// ============================================================================
// IMAGE UPLOAD
// ============================================================================

void NetworkClient::sendUploadImage(uint32_t itemId, const QString &filename, 
                                    const QByteArray &imageData)
{
    UploadImageReq req;
    memset(&req, 0, sizeof(req));
    req.user_id = htonl(m_currentUserId);
    req.item_id = htonl(itemId);
    req.file_size = htonl(imageData.size());
    strncpy(req.filename, filename.toUtf8().constData(), sizeof(req.filename) - 1);
    
    // Send header first
    sendMessage(UPLOAD_IMAGE_REQ, &req, sizeof(req));
    
    // Then send image data
    if (isConnected()) {
        m_socket->write(imageData);
        m_socket->flush();
    }
    
    qDebug() << "Sent upload image request:" << filename << imageData.size() << "bytes";
}

// ============================================================================
// PRIVATE METHODS
// ============================================================================

void NetworkClient::sendMessage(MessageType type, const void *payload, size_t payloadSize)
{
    if (!isConnected()) {
        qWarning() << "Not connected to server";
        return;
    }

    MessageHeader header;
    header.type = type;
    header.request_id = m_requestId++;  // No byte order conversion
    header.payload_length = payloadSize;  // No byte order conversion
    header.timestamp = 0;  // Will be set by server

    // Combine header and payload into single buffer to avoid TCP fragmentation
    QByteArray buffer;
    buffer.append(reinterpret_cast<const char*>(&header), sizeof(header));
    if (payload && payloadSize > 0) {
        buffer.append(reinterpret_cast<const char*>(payload), payloadSize);
    }

    // Send everything in one write
    m_socket->write(buffer);
    m_socket->flush();
}

void NetworkClient::onConnected()
{
    qDebug() << "Connected to server";
    emit connected();
}

void NetworkClient::onDisconnected()
{
    qDebug() << "Disconnected from server";
    m_currentUserId = 0;
    m_currentRoomId = 0;
    emit disconnected();
}

void NetworkClient::onReadyRead()
{
    QByteArray newData = m_socket->readAll();
    qDebug() << "[NetworkClient] onReadyRead - received" << newData.size() << "bytes";
    qDebug() << "[NetworkClient] Buffer size before:" << m_receiveBuffer.size();
    m_receiveBuffer.append(newData);
    qDebug() << "[NetworkClient] Buffer size after:" << m_receiveBuffer.size();
    processMessages();
}

void NetworkClient::onError(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    QString errorMsg = m_socket->errorString();
    qDebug() << "Socket error:" << errorMsg;
    emit error(errorMsg);
}

void NetworkClient::processMessages()
{
    qDebug() << "[NetworkClient] processMessages - buffer size:" << m_receiveBuffer.size();
    
    while (m_receiveBuffer.size() >= static_cast<int>(sizeof(MessageHeader))) {
        MessageHeader header;
        memcpy(&header, m_receiveBuffer.constData(), sizeof(MessageHeader));
        
        qDebug() << "[NetworkClient] Header - type:" << header.type 
                 << "payload_length:" << header.payload_length;
        
        // Server sends in host byte order, no conversion needed
        uint32_t payloadLength = header.payload_length;
        uint32_t totalSize = sizeof(MessageHeader) + payloadLength;
        
        qDebug() << "[NetworkClient] Parsed - payload_length:" << payloadLength 
                 << "totalSize:" << totalSize << "buffer:" << m_receiveBuffer.size();
        
        if (m_receiveBuffer.size() < static_cast<int>(totalSize)) {
            qDebug() << "[NetworkClient] Waiting for more data - need:" << totalSize 
                     << "have:" << m_receiveBuffer.size();
            return;
        }
        
        // Extract payload
        QByteArray payload = m_receiveBuffer.mid(sizeof(MessageHeader), payloadLength);
        
        qDebug() << "[NetworkClient] Processing message type:" << header.type;
        
        // Process message
        handleMessage(static_cast<MessageType>(header.type), payload);
        
        // Remove processed message from buffer
        m_receiveBuffer.remove(0, totalSize);
        qDebug() << "[NetworkClient] Message processed, remaining buffer:" << m_receiveBuffer.size();
    }
}

void NetworkClient::handleMessage(MessageType type, const QByteArray &payload)
{
    qDebug() << "Handling message type:" << type;
    
    switch (type) {
    // ========== AUTH RESPONSES ==========
    case LOGIN_RES: {
        if (payload.size() >= static_cast<int>(sizeof(LoginRes))) {
            LoginRes res;
            memcpy(&res, payload.constData(), sizeof(LoginRes));
            // Server sends in network byte order, need to convert
            bool success = (ntohl(res.status) == 0);
            uint32_t userId = ntohl(res.user_id);
            QString message = QString::fromUtf8(res.message);

            qDebug() << "[NetworkClient] LOGIN_RES received - success:" << success
                     << "userId:" << userId << "message:" << message;

            if (success) {
                m_currentUserId = userId;
            }
            emit loginResponse(success, message, userId);
            qDebug() << "[NetworkClient] loginResponse signal emitted";
        } else {
            qWarning() << "[NetworkClient] LOGIN_RES payload too small:" << payload.size();
        }
        break;
    }
    
    case REGISTER_RES: {
        if (payload.size() >= static_cast<int>(sizeof(RegisterRes))) {
            RegisterRes res;
            memcpy(&res, payload.constData(), sizeof(RegisterRes));
            bool success = (ntohl(res.status) == 0);
            emit registerResponse(success, QString::fromUtf8(res.message));
        }
        break;
    }

    // ========== ROOM RESPONSES ==========
    case CREATE_ROOM_RES: {
        if (payload.size() >= static_cast<int>(sizeof(CreateRoomRes))) {
            CreateRoomRes res;
            memcpy(&res, payload.constData(), sizeof(CreateRoomRes));
            bool success = (ntohl(res.status) == 0);
            emit createRoomResponse(success, QString::fromUtf8(res.message), ntohl(res.room_id));
        }
        break;
    }

    case JOIN_ROOM_RES: {
        if (payload.size() >= static_cast<int>(sizeof(JoinRoomRes))) {
            JoinRoomRes res;
            memcpy(&res, payload.constData(), sizeof(JoinRoomRes));
            bool success = (ntohl(res.status) == 0);
            if (success) {
                // Room ID was set in request, keep it
            }
            emit joinRoomResponse(success, QString::fromUtf8(res.message), ntohl(res.creator_id));
        }
        break;
    }

    case LEAVE_ROOM_RES: {
        if (payload.size() >= static_cast<int>(sizeof(LeaveRoomRes))) {
            LeaveRoomRes res;
            memcpy(&res, payload.constData(), sizeof(LeaveRoomRes));
            bool success = (ntohl(res.status) == 0);
            if (success) {
                m_currentRoomId = 0;
            }
            emit leaveRoomResponse(success, QString::fromUtf8(res.message));
        }
        break;
    }

    case LIST_ROOMS_RES: {
        if (payload.size() >= static_cast<int>(sizeof(ListRoomsRes))) {
            ListRoomsRes res;
            memcpy(&res, payload.constData(), sizeof(ListRoomsRes));

            // Server sends rooms via ROOM_INFO_NOTIFY, not in payload
            // Just log the count
            qDebug() << "List rooms response: count =" << ntohs(res.count);
        }
        break;
    }

    case GET_ROOM_STATS_RES: {
        if (payload.size() >= static_cast<int>(sizeof(GetRoomStatsRes))) {
            GetRoomStatsRes res;
            memcpy(&res, payload.constData(), sizeof(GetRoomStatsRes));

            if (ntohl(res.status) == 0) {
                emit roomStatsReceived(
                    ntohl(res.total_items),
                    ntohl(res.active_items),
                    ntohl(res.sold_items),
                    ntohl(res.total_participants),
                    ntohll_s(res.total_revenue),
                    ntohl(res.total_bids)
                );
            }
        }
        break;
    }

    // ========== ITEM RESPONSES ==========
    case VIEW_ITEMS_RES: {
        if (payload.size() >= static_cast<int>(sizeof(ViewItemsRes))) {
            ViewItemsRes res;
            memcpy(&res, payload.constData(), sizeof(ViewItemsRes));

            // Server sends items via ITEM_INFO_NOTIFY, not in payload
            // Just log the count
            qDebug() << "View items response: count =" << ntohs(res.count);
        }
        break;
    }

    case CREATE_ITEM_RES: {
        if (payload.size() >= static_cast<int>(sizeof(CreateItemRes))) {
            CreateItemRes res;
            memcpy(&res, payload.constData(), sizeof(CreateItemRes));
            bool success = (ntohl(res.status) == 0);
            emit createItemResponse(success, QString::fromUtf8(res.message), ntohl(res.item_id));
        }
        break;
    }
    
    case DELETE_ITEM_RES: {
        if (payload.size() >= static_cast<int>(sizeof(DeleteItemRes))) {
            DeleteItemRes res;
            memcpy(&res, payload.constData(), sizeof(DeleteItemRes));
            bool success = (ntohl(res.status) == 0);
            emit deleteItemResponse(success, QString::fromUtf8(res.message));
        }
        break;
    }

    case START_AUCTION_RES: {
        if (payload.size() >= static_cast<int>(sizeof(StartAuctionRes))) {
            StartAuctionRes res;
            memcpy(&res, payload.constData(), sizeof(StartAuctionRes));
            bool success = (ntohl(res.status) == 0);
            emit startAuctionResponse(success, QString::fromUtf8(res.message));
        }
        break;
    }

    // ========== AUCTION RESPONSES ==========
    case BID_RES: {
        if (payload.size() >= static_cast<int>(sizeof(BidRes))) {
            BidRes res;
            memcpy(&res, payload.constData(), sizeof(BidRes));
            bool success = (ntohl(res.status) == 0);
            emit bidResponse(success, QString::fromUtf8(res.message));
        }
        break;
    }

    case BUY_NOW_RES: {
        if (payload.size() >= static_cast<int>(sizeof(BuyNowRes))) {
            BuyNowRes res;
            memcpy(&res, payload.constData(), sizeof(BuyNowRes));
            bool success = (ntohl(res.status) == 0);
            emit buyNowResponse(success, QString::fromUtf8(res.message));
        }
        break;
    }

    // ========== ACCOUNT RESPONSES ==========
    case DEPOSIT_RES: {
        if (payload.size() >= static_cast<int>(sizeof(MoneyRes))) {
            MoneyRes res;
            memcpy(&res, payload.constData(), sizeof(MoneyRes));
            bool success = (ntohl(res.status) == 0);
            emit depositResponse(success, QString::fromUtf8(res.message), ntohll_s(res.new_balance));
        }
        break;
    }

    case REDEEM_RES: {
        if (payload.size() >= static_cast<int>(sizeof(MoneyRes))) {
            MoneyRes res;
            memcpy(&res, payload.constData(), sizeof(MoneyRes));
            bool success = (ntohl(res.status) == 0);
            emit redeemResponse(success, QString::fromUtf8(res.message), ntohll_s(res.new_balance));
        }
        break;
    }

    case GET_USER_INFO_RES: {
        if (payload.size() >= static_cast<int>(sizeof(GetUserInfoRes))) {
            GetUserInfoRes res;
            memcpy(&res, payload.constData(), sizeof(GetUserInfoRes));

            if (ntohl(res.status) == 0) {
                emit userInfoReceived(
                    QString::fromUtf8(res.username),
                    QString::fromUtf8(res.email),
                    QString::fromUtf8(res.bank_account),
                    QString::fromUtf8(res.bank_name),
                    ntohll_s(res.balance)
                );
            }
        }
        break;
    }

    case VIEW_HISTORY_RES: {
        if (payload.size() >= static_cast<int>(sizeof(ViewHistoryRes))) {
            ViewHistoryRes res;
            memcpy(&res, payload.constData(), sizeof(ViewHistoryRes));

            QVector<BidHistoryData> history;
            uint16_t count = ntohs(res.count);

            const char *ptr = payload.constData() + sizeof(ViewHistoryRes);
            for (uint16_t i = 0; i < count; i++) {
                if (ptr + sizeof(BidHistoryInfo) <= payload.constData() + payload.size()) {
                    BidHistoryInfo info;
                    memcpy(&info, ptr, sizeof(BidHistoryInfo));

                    BidHistoryData item;
                    item.bidTime = QString::fromUtf8(info.bid_time);
                    item.itemName = QString::fromUtf8(info.item_name);
                    item.bidAmount = ntohll_s(info.bid_amount);
                    history.append(item);
                    
                    ptr += sizeof(BidHistoryInfo);
                }
            }
            emit historyReceived(history);
        }
        break;
    }
    
    // ========== NOTIFICATION RESPONSES ==========
    case GET_NOTIFICATIONS_RES: {
        if (payload.size() >= static_cast<int>(sizeof(GetNotificationsRes))) {
            GetNotificationsRes res;
            memcpy(&res, payload.constData(), sizeof(GetNotificationsRes));

            QVector<NotificationData> notifications;
            uint16_t count = ntohs(res.count);

            const char *ptr = payload.constData() + sizeof(GetNotificationsRes);
            for (uint16_t i = 0; i < count; i++) {
                if (ptr + sizeof(NotificationInfo) <= payload.constData() + payload.size()) {
                    NotificationInfo info;
                    memcpy(&info, ptr, sizeof(NotificationInfo));

                    NotificationData notif;
                    notif.notificationId = ntohl(info.notification_id);
                    notif.type = QString::fromUtf8(info.type);
                    notif.title = QString::fromUtf8(info.title);
                    notif.message = QString::fromUtf8(info.message);
                    notif.itemId = ntohl(info.item_id);
                    notif.roomId = ntohl(info.room_id);
                    notif.isRead = info.is_read;
                    notifications.append(notif);

                    ptr += sizeof(NotificationInfo);
                }
            }
            emit notificationsReceived(notifications);
        }
        break;
    }

    case MARK_NOTIFICATION_READ_RES: {
        if (payload.size() >= static_cast<int>(sizeof(MarkNotificationReadRes))) {
            MarkNotificationReadRes res;
            memcpy(&res, payload.constData(), sizeof(MarkNotificationReadRes));
            bool success = (ntohl(res.status) == 0);
            emit markNotificationReadResponse(success);
        }
        break;
    }

    // ========== IMAGE UPLOAD RESPONSE ==========
    case UPLOAD_IMAGE_RES: {
        if (payload.size() >= static_cast<int>(sizeof(UploadImageRes))) {
            UploadImageRes res;
            memcpy(&res, payload.constData(), sizeof(UploadImageRes));
            bool success = (ntohl(res.status) == 0);
            emit uploadImageResponse(success, QString::fromUtf8(res.message),
                                    QString::fromUtf8(res.image_url));
        }
        break;
    }

    // ========== REAL-TIME NOTIFICATIONS ==========
    case BID_NOTIFY: {
        if (payload.size() >= static_cast<int>(sizeof(BidNotify))) {
            BidNotify notif;
            memcpy(&notif, payload.constData(), sizeof(BidNotify));
            emit bidNotification(
                ntohl(notif.item_id),
                ntohll_s(notif.new_price),
                ntohl(notif.winner_id),
                QString::fromUtf8(notif.winner_name)
            );
        }
        break;
    }

    case OUTBID_NOTIFY: {
        if (payload.size() >= static_cast<int>(sizeof(OutbidNotify))) {
            OutbidNotify notif;
            memcpy(&notif, payload.constData(), sizeof(OutbidNotify));
            emit outbidNotification(
                ntohl(notif.item_id),
                QString::fromUtf8(notif.item_name),
                ntohll_s(notif.new_bid),
                QString::fromUtf8(notif.bidder_name)
            );
        }
        break;
    }

    case CHAT_NOTIFY: {
        if (payload.size() >= static_cast<int>(sizeof(ChatNotify))) {
            ChatNotify notif;
            memcpy(&notif, payload.constData(), sizeof(ChatNotify));
            emit chatMessageReceived(
                ntohl(notif.sender_id),
                QString::fromUtf8(notif.sender_name),
                QString::fromUtf8(notif.text)
            );
        }
        break;
    }
    
    case USER_LEFT_NOTIFY: {
        if (payload.size() >= static_cast<int>(sizeof(UserLeftNotify))) {
            UserLeftNotify notif;
            memcpy(&notif, payload.constData(), sizeof(UserLeftNotify));
            emit userLeftRoom(
                ntohl(notif.user_id),
                ntohl(notif.room_id),
                QString::fromUtf8(notif.username)
            );
        }
        break;
    }
    
    case TIMER_UPDATE: {
        if (payload.size() >= static_cast<int>(sizeof(TimerUpdate))) {
            TimerUpdate update;
            memcpy(&update, payload.constData(), sizeof(TimerUpdate));
            emit timerUpdate(ntohl(update.item_id), ntohl(update.remaining_sec));
        }
        break;
    }
    
    case ITEM_SOLD: {
        if (payload.size() >= static_cast<int>(sizeof(ItemSold))) {
            ItemSold sold;
            memcpy(&sold, payload.constData(), sizeof(ItemSold));
            emit itemSold(
                ntohl(sold.item_id),
                ntohl(sold.winner_id),
                QString::fromUtf8(sold.winner_name),
                ntohll_s(sold.final_price)
            );
        }
        break;
    }
    
    case AUCTION_FINISHED_NOTIFY: {
        if (payload.size() >= static_cast<int>(sizeof(AuctionFinishedNotify))) {
            AuctionFinishedNotify notif;
            memcpy(&notif, payload.constData(), sizeof(AuctionFinishedNotify));
            emit auctionFinished(notif.has_more_items);
        }
        break;
    }
    
    // ========== SEARCH ITEM RESPONSE ==========
    case SEARCH_ITEM_RES: {
        if (payload.size() >= static_cast<int>(sizeof(SearchItemRes))) {
            SearchItemRes res;
            memcpy(&res, payload.constData(), sizeof(SearchItemRes));
            // Server will send ITEM_INFO_NOTIFY messages after this
            // Just log for now, items will be collected via ITEM_INFO_NOTIFY
            qDebug() << "Search item response: count =" << ntohs(res.count);
        }
        break;
    }
    
    case ITEM_INFO_NOTIFY: {
        if (payload.size() >= static_cast<int>(sizeof(ItemInfo))) {
            ItemInfo info;
            memcpy(&info, payload.constData(), sizeof(ItemInfo));
            
            // Convert single item and emit
            QVector<ItemData> items;
            ItemData item;
            item.itemId = ntohl(info.item_id);
            item.roomId = ntohl(info.room_id);
            item.name = QString::fromUtf8(info.item_name);
            item.description = QString::fromUtf8(info.description);
            item.currentPrice = ntohll_s(info.current_price);
            item.buyNowPrice = ntohll_s(info.buy_now_price);
            item.remainingSec = ntohl(info.remaining_sec);
            item.status = QString::fromUtf8(info.status);
            item.imageUrl = QString::fromUtf8(info.image_url);
            items.append(item);
            
            emit itemsReceived(items);
        }
        break;
    }
    
    case ROOM_INFO_NOTIFY: {
        if (payload.size() >= static_cast<int>(sizeof(RoomInfo))) {
            RoomInfo info;
            memcpy(&info, payload.constData(), sizeof(RoomInfo));
            
            // Convert single room and emit
            QVector<RoomData> rooms;
            RoomData room;
            room.roomId = ntohl(info.room_id);
            room.name = QString::fromUtf8(info.name);
            room.type = QString::fromUtf8(info.room_type);
            room.description = QString::fromUtf8(info.description);
            room.userCount = ntohs(info.user_count);
            room.isActive = info.is_active;
            room.createdBy = ntohl(info.created_by);
            rooms.append(room);
            
            emit roomListReceived(rooms);
        }
        break;
    }
    
    default:
        qWarning() << "Unknown message type:" << type;
        break;
    }
}