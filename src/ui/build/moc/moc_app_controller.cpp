/****************************************************************************
** Meta object code from reading C++ file 'app_controller.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../app_controller.h"
#include <QtNetwork/QSslError>
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'app_controller.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN13AppControllerE_t {};
} // unnamed namespace

template <> constexpr inline auto AppController::qt_create_metaobjectdata<qt_meta_tag_ZN13AppControllerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "AppController",
        "handleLogin",
        "",
        "username",
        "password",
        "handleSignUp",
        "email",
        "bankAccount",
        "bankName",
        "showSignUpWindow",
        "showLoginWindow",
        "handleLogout",
        "showHomeWindow",
        "showRoomsWindow",
        "showAccountWindow",
        "showHistoryWindow",
        "showSellerDashboard",
        "roomId",
        "showBuyerRoom",
        "handleCreateRoom",
        "name",
        "description",
        "isPrivate",
        "pin",
        "handleJoinRoom",
        "uint32_t",
        "handleLeaveRoom",
        "handleRefreshRooms",
        "handleCreateItem",
        "int64_t",
        "startPrice",
        "buyNowPrice",
        "duration",
        "imagePath",
        "handleDeleteItem",
        "itemId",
        "handleStartAuction",
        "handleRefreshItems",
        "handlePlaceBid",
        "amount",
        "handleBuyNow",
        "handleSendChat",
        "message",
        "handleDeposit",
        "handleRedeem",
        "handleUpdateProfile",
        "handleRefreshUserInfo",
        "handleRefreshHistory",
        "handleSearch",
        "query",
        "onConnected",
        "onDisconnected",
        "onNetworkError",
        "error",
        "onLoginResponse",
        "success",
        "userId",
        "onRegisterResponse",
        "onRoomListReceived",
        "QList<RoomData>",
        "rooms",
        "onItemsReceived",
        "QList<ItemData>",
        "items",
        "onUserInfoReceived",
        "balance",
        "onHistoryReceived",
        "QList<BidHistoryData>",
        "history",
        "onDepositResponse",
        "newBalance",
        "onRedeemResponse",
        "onCreateRoomResponse",
        "onJoinRoomResponse",
        "creatorId",
        "onLeaveRoomResponse",
        "onCreateItemResponse",
        "onDeleteItemResponse",
        "onStartAuctionResponse",
        "onBidResponse",
        "onBuyNowResponse",
        "onRoomStatsReceived",
        "totalItems",
        "activeItems",
        "soldItems",
        "participants",
        "revenue",
        "totalBids",
        "onNotificationsReceived",
        "QList<NotificationData>",
        "notifications",
        "onUploadImageResponse",
        "imageUrl",
        "onBidNotification",
        "newPrice",
        "winnerId",
        "winnerName",
        "onOutbidNotification",
        "itemName",
        "newBid",
        "bidderName",
        "onChatMessageReceived",
        "senderId",
        "senderName",
        "onTimerUpdate",
        "remainingSec",
        "onItemSold",
        "finalPrice",
        "onAuctionFinished",
        "hasMoreItems",
        "pollNotifications",
        "refreshCurrentView"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'handleLogin'
        QtMocHelpers::SlotData<void(const QString &, const QString &)>(1, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { QMetaType::QString, 4 },
        }}),
        // Slot 'handleSignUp'
        QtMocHelpers::SlotData<void(const QString &, const QString &, const QString &, const QString &)>(5, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 6 }, { QMetaType::QString, 4 }, { QMetaType::QString, 7 }, { QMetaType::QString, 8 },
        }}),
        // Slot 'showSignUpWindow'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showLoginWindow'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleLogout'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showHomeWindow'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showRoomsWindow'
        QtMocHelpers::SlotData<void()>(13, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showAccountWindow'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showHistoryWindow'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'showSellerDashboard'
        QtMocHelpers::SlotData<void(int)>(16, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 17 },
        }}),
        // Slot 'showBuyerRoom'
        QtMocHelpers::SlotData<void(int)>(18, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 17 },
        }}),
        // Slot 'handleCreateRoom'
        QtMocHelpers::SlotData<void(const QString &, const QString &, bool, const QString &)>(19, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 20 }, { QMetaType::QString, 21 }, { QMetaType::Bool, 22 }, { QMetaType::QString, 23 },
        }}),
        // Slot 'handleJoinRoom'
        QtMocHelpers::SlotData<void(uint32_t, const QString &)>(24, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 17 }, { QMetaType::QString, 23 },
        }}),
        // Slot 'handleLeaveRoom'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleRefreshRooms'
        QtMocHelpers::SlotData<void()>(27, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleCreateItem'
        QtMocHelpers::SlotData<void(const QString &, const QString &, int64_t, int64_t, uint32_t, const QString &)>(28, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 20 }, { QMetaType::QString, 21 }, { 0x80000000 | 29, 30 }, { 0x80000000 | 29, 31 },
            { 0x80000000 | 25, 32 }, { QMetaType::QString, 33 },
        }}),
        // Slot 'handleDeleteItem'
        QtMocHelpers::SlotData<void(uint32_t)>(34, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 35 },
        }}),
        // Slot 'handleStartAuction'
        QtMocHelpers::SlotData<void()>(36, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleRefreshItems'
        QtMocHelpers::SlotData<void()>(37, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handlePlaceBid'
        QtMocHelpers::SlotData<void(uint32_t, int64_t)>(38, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 35 }, { 0x80000000 | 29, 39 },
        }}),
        // Slot 'handleBuyNow'
        QtMocHelpers::SlotData<void(uint32_t)>(40, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 35 },
        }}),
        // Slot 'handleSendChat'
        QtMocHelpers::SlotData<void(const QString &)>(41, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 42 },
        }}),
        // Slot 'handleDeposit'
        QtMocHelpers::SlotData<void(int64_t)>(43, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 29, 39 },
        }}),
        // Slot 'handleRedeem'
        QtMocHelpers::SlotData<void(int64_t)>(44, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 29, 39 },
        }}),
        // Slot 'handleUpdateProfile'
        QtMocHelpers::SlotData<void(const QString &, const QString &, const QString &)>(45, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 6 }, { QMetaType::QString, 7 }, { QMetaType::QString, 8 },
        }}),
        // Slot 'handleRefreshUserInfo'
        QtMocHelpers::SlotData<void()>(46, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleRefreshHistory'
        QtMocHelpers::SlotData<void()>(47, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleSearch'
        QtMocHelpers::SlotData<void(const QString &)>(48, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 49 },
        }}),
        // Slot 'onConnected'
        QtMocHelpers::SlotData<void()>(50, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDisconnected'
        QtMocHelpers::SlotData<void()>(51, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onNetworkError'
        QtMocHelpers::SlotData<void(const QString &)>(52, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 53 },
        }}),
        // Slot 'onLoginResponse'
        QtMocHelpers::SlotData<void(bool, const QString &, uint32_t)>(54, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 }, { 0x80000000 | 25, 56 },
        }}),
        // Slot 'onRegisterResponse'
        QtMocHelpers::SlotData<void(bool, const QString &)>(57, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 },
        }}),
        // Slot 'onRoomListReceived'
        QtMocHelpers::SlotData<void(const QVector<RoomData> &)>(58, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 59, 60 },
        }}),
        // Slot 'onItemsReceived'
        QtMocHelpers::SlotData<void(const QVector<ItemData> &)>(61, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 62, 63 },
        }}),
        // Slot 'onUserInfoReceived'
        QtMocHelpers::SlotData<void(const QString &, const QString &, const QString &, const QString &, int64_t)>(64, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { QMetaType::QString, 6 }, { QMetaType::QString, 7 }, { QMetaType::QString, 8 },
            { 0x80000000 | 29, 65 },
        }}),
        // Slot 'onHistoryReceived'
        QtMocHelpers::SlotData<void(const QVector<BidHistoryData> &)>(66, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 67, 68 },
        }}),
        // Slot 'onDepositResponse'
        QtMocHelpers::SlotData<void(bool, const QString &, int64_t)>(69, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 }, { 0x80000000 | 29, 70 },
        }}),
        // Slot 'onRedeemResponse'
        QtMocHelpers::SlotData<void(bool, const QString &, int64_t)>(71, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 }, { 0x80000000 | 29, 70 },
        }}),
        // Slot 'onCreateRoomResponse'
        QtMocHelpers::SlotData<void(bool, const QString &, uint32_t)>(72, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 }, { 0x80000000 | 25, 17 },
        }}),
        // Slot 'onJoinRoomResponse'
        QtMocHelpers::SlotData<void(bool, const QString &, uint32_t)>(73, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 }, { 0x80000000 | 25, 74 },
        }}),
        // Slot 'onLeaveRoomResponse'
        QtMocHelpers::SlotData<void(bool, const QString &)>(75, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 },
        }}),
        // Slot 'onCreateItemResponse'
        QtMocHelpers::SlotData<void(bool, const QString &, uint32_t)>(76, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 }, { 0x80000000 | 25, 35 },
        }}),
        // Slot 'onDeleteItemResponse'
        QtMocHelpers::SlotData<void(bool, const QString &)>(77, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 },
        }}),
        // Slot 'onStartAuctionResponse'
        QtMocHelpers::SlotData<void(bool, const QString &)>(78, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 },
        }}),
        // Slot 'onBidResponse'
        QtMocHelpers::SlotData<void(bool, const QString &)>(79, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 },
        }}),
        // Slot 'onBuyNowResponse'
        QtMocHelpers::SlotData<void(bool, const QString &)>(80, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 },
        }}),
        // Slot 'onRoomStatsReceived'
        QtMocHelpers::SlotData<void(uint32_t, uint32_t, uint32_t, uint32_t, int64_t, uint32_t)>(81, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 82 }, { 0x80000000 | 25, 83 }, { 0x80000000 | 25, 84 }, { 0x80000000 | 25, 85 },
            { 0x80000000 | 29, 86 }, { 0x80000000 | 25, 87 },
        }}),
        // Slot 'onNotificationsReceived'
        QtMocHelpers::SlotData<void(const QVector<NotificationData> &)>(88, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 89, 90 },
        }}),
        // Slot 'onUploadImageResponse'
        QtMocHelpers::SlotData<void(bool, const QString &, const QString &)>(91, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 55 }, { QMetaType::QString, 42 }, { QMetaType::QString, 92 },
        }}),
        // Slot 'onBidNotification'
        QtMocHelpers::SlotData<void(uint32_t, int64_t, uint32_t, const QString &)>(93, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 35 }, { 0x80000000 | 29, 94 }, { 0x80000000 | 25, 95 }, { QMetaType::QString, 96 },
        }}),
        // Slot 'onOutbidNotification'
        QtMocHelpers::SlotData<void(uint32_t, const QString &, int64_t, const QString &)>(97, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 35 }, { QMetaType::QString, 98 }, { 0x80000000 | 29, 99 }, { QMetaType::QString, 100 },
        }}),
        // Slot 'onChatMessageReceived'
        QtMocHelpers::SlotData<void(uint32_t, const QString &, const QString &)>(101, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 102 }, { QMetaType::QString, 103 }, { QMetaType::QString, 42 },
        }}),
        // Slot 'onTimerUpdate'
        QtMocHelpers::SlotData<void(uint32_t, uint32_t)>(104, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 35 }, { 0x80000000 | 25, 105 },
        }}),
        // Slot 'onItemSold'
        QtMocHelpers::SlotData<void(uint32_t, uint32_t, const QString &, int64_t)>(106, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 25, 35 }, { 0x80000000 | 25, 95 }, { QMetaType::QString, 96 }, { 0x80000000 | 29, 107 },
        }}),
        // Slot 'onAuctionFinished'
        QtMocHelpers::SlotData<void(bool)>(108, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Bool, 109 },
        }}),
        // Slot 'pollNotifications'
        QtMocHelpers::SlotData<void()>(110, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'refreshCurrentView'
        QtMocHelpers::SlotData<void()>(111, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<AppController, qt_meta_tag_ZN13AppControllerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject AppController::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13AppControllerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13AppControllerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN13AppControllerE_t>.metaTypes,
    nullptr
} };

void AppController::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<AppController *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->handleLogin((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 1: _t->handleSignUp((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 2: _t->showSignUpWindow(); break;
        case 3: _t->showLoginWindow(); break;
        case 4: _t->handleLogout(); break;
        case 5: _t->showHomeWindow(); break;
        case 6: _t->showRoomsWindow(); break;
        case 7: _t->showAccountWindow(); break;
        case 8: _t->showHistoryWindow(); break;
        case 9: _t->showSellerDashboard((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 10: _t->showBuyerRoom((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 11: _t->handleCreateRoom((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 12: _t->handleJoinRoom((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 13: _t->handleLeaveRoom(); break;
        case 14: _t->handleRefreshRooms(); break;
        case 15: _t->handleCreateItem((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[6]))); break;
        case 16: _t->handleDeleteItem((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1]))); break;
        case 17: _t->handleStartAuction(); break;
        case 18: _t->handleRefreshItems(); break;
        case 19: _t->handlePlaceBid((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[2]))); break;
        case 20: _t->handleBuyNow((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1]))); break;
        case 21: _t->handleSendChat((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 22: _t->handleDeposit((*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[1]))); break;
        case 23: _t->handleRedeem((*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[1]))); break;
        case 24: _t->handleUpdateProfile((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 25: _t->handleRefreshUserInfo(); break;
        case 26: _t->handleRefreshHistory(); break;
        case 27: _t->handleSearch((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 28: _t->onConnected(); break;
        case 29: _t->onDisconnected(); break;
        case 30: _t->onNetworkError((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 31: _t->onLoginResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3]))); break;
        case 32: _t->onRegisterResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 33: _t->onRoomListReceived((*reinterpret_cast<std::add_pointer_t<QList<RoomData>>>(_a[1]))); break;
        case 34: _t->onItemsReceived((*reinterpret_cast<std::add_pointer_t<QList<ItemData>>>(_a[1]))); break;
        case 35: _t->onUserInfoReceived((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[5]))); break;
        case 36: _t->onHistoryReceived((*reinterpret_cast<std::add_pointer_t<QList<BidHistoryData>>>(_a[1]))); break;
        case 37: _t->onDepositResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[3]))); break;
        case 38: _t->onRedeemResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[3]))); break;
        case 39: _t->onCreateRoomResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3]))); break;
        case 40: _t->onJoinRoomResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3]))); break;
        case 41: _t->onLeaveRoomResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 42: _t->onCreateItemResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3]))); break;
        case 43: _t->onDeleteItemResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 44: _t->onStartAuctionResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 45: _t->onBidResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 46: _t->onBuyNowResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 47: _t->onRoomStatsReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[6]))); break;
        case 48: _t->onNotificationsReceived((*reinterpret_cast<std::add_pointer_t<QList<NotificationData>>>(_a[1]))); break;
        case 49: _t->onUploadImageResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 50: _t->onBidNotification((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 51: _t->onOutbidNotification((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 52: _t->onChatMessageReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 53: _t->onTimerUpdate((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[2]))); break;
        case 54: _t->onItemSold((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[4]))); break;
        case 55: _t->onAuctionFinished((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 56: _t->pollNotifications(); break;
        case 57: _t->refreshCurrentView(); break;
        default: ;
        }
    }
}

const QMetaObject *AppController::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AppController::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13AppControllerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int AppController::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 58)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 58;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 58)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 58;
    }
    return _id;
}
QT_WARNING_POP
