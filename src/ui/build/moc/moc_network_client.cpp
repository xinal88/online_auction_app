/****************************************************************************
** Meta object code from reading C++ file 'network_client.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../network/network_client.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'network_client.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN13NetworkClientE_t {};
} // unnamed namespace

template <> constexpr inline auto NetworkClient::qt_create_metaobjectdata<qt_meta_tag_ZN13NetworkClientE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "NetworkClient",
        "connected",
        "",
        "disconnected",
        "error",
        "errorMessage",
        "loginResponse",
        "success",
        "message",
        "uint32_t",
        "userId",
        "registerResponse",
        "createRoomResponse",
        "roomId",
        "joinRoomResponse",
        "creatorId",
        "leaveRoomResponse",
        "roomListReceived",
        "QList<RoomData>",
        "rooms",
        "roomStatsReceived",
        "totalItems",
        "activeItems",
        "soldItems",
        "participants",
        "int64_t",
        "revenue",
        "totalBids",
        "itemsReceived",
        "QList<ItemData>",
        "items",
        "createItemResponse",
        "itemId",
        "deleteItemResponse",
        "startAuctionResponse",
        "bidResponse",
        "buyNowResponse",
        "depositResponse",
        "newBalance",
        "redeemResponse",
        "userInfoReceived",
        "username",
        "email",
        "bankAccount",
        "bankName",
        "balance",
        "historyReceived",
        "QList<BidHistoryData>",
        "history",
        "notificationsReceived",
        "QList<NotificationData>",
        "notifications",
        "markNotificationReadResponse",
        "uploadImageResponse",
        "imageUrl",
        "bidNotification",
        "newPrice",
        "winnerId",
        "winnerName",
        "outbidNotification",
        "itemName",
        "newBid",
        "bidderName",
        "chatMessageReceived",
        "senderId",
        "senderName",
        "userLeftRoom",
        "timerUpdate",
        "remainingSec",
        "itemSold",
        "finalPrice",
        "auctionFinished",
        "hasMoreItems",
        "onConnected",
        "onDisconnected",
        "onReadyRead",
        "onError",
        "QAbstractSocket::SocketError",
        "socketError"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'connected'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'disconnected'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'error'
        QtMocHelpers::SignalData<void(const QString &)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 5 },
        }}),
        // Signal 'loginResponse'
        QtMocHelpers::SignalData<void(bool, const QString &, uint32_t)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 }, { 0x80000000 | 9, 10 },
        }}),
        // Signal 'registerResponse'
        QtMocHelpers::SignalData<void(bool, const QString &)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'createRoomResponse'
        QtMocHelpers::SignalData<void(bool, const QString &, uint32_t)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 }, { 0x80000000 | 9, 13 },
        }}),
        // Signal 'joinRoomResponse'
        QtMocHelpers::SignalData<void(bool, const QString &, uint32_t)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 }, { 0x80000000 | 9, 15 },
        }}),
        // Signal 'leaveRoomResponse'
        QtMocHelpers::SignalData<void(bool, const QString &)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'roomListReceived'
        QtMocHelpers::SignalData<void(const QVector<RoomData> &)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 18, 19 },
        }}),
        // Signal 'roomStatsReceived'
        QtMocHelpers::SignalData<void(uint32_t, uint32_t, uint32_t, uint32_t, int64_t, uint32_t)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 21 }, { 0x80000000 | 9, 22 }, { 0x80000000 | 9, 23 }, { 0x80000000 | 9, 24 },
            { 0x80000000 | 25, 26 }, { 0x80000000 | 9, 27 },
        }}),
        // Signal 'itemsReceived'
        QtMocHelpers::SignalData<void(const QVector<ItemData> &)>(28, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 29, 30 },
        }}),
        // Signal 'createItemResponse'
        QtMocHelpers::SignalData<void(bool, const QString &, uint32_t)>(31, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 }, { 0x80000000 | 9, 32 },
        }}),
        // Signal 'deleteItemResponse'
        QtMocHelpers::SignalData<void(bool, const QString &)>(33, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'startAuctionResponse'
        QtMocHelpers::SignalData<void(bool, const QString &)>(34, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'bidResponse'
        QtMocHelpers::SignalData<void(bool, const QString &)>(35, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'buyNowResponse'
        QtMocHelpers::SignalData<void(bool, const QString &)>(36, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'depositResponse'
        QtMocHelpers::SignalData<void(bool, const QString &, int64_t)>(37, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 }, { 0x80000000 | 25, 38 },
        }}),
        // Signal 'redeemResponse'
        QtMocHelpers::SignalData<void(bool, const QString &, int64_t)>(39, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 }, { 0x80000000 | 25, 38 },
        }}),
        // Signal 'userInfoReceived'
        QtMocHelpers::SignalData<void(const QString &, const QString &, const QString &, const QString &, int64_t)>(40, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 41 }, { QMetaType::QString, 42 }, { QMetaType::QString, 43 }, { QMetaType::QString, 44 },
            { 0x80000000 | 25, 45 },
        }}),
        // Signal 'historyReceived'
        QtMocHelpers::SignalData<void(const QVector<BidHistoryData> &)>(46, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 47, 48 },
        }}),
        // Signal 'notificationsReceived'
        QtMocHelpers::SignalData<void(const QVector<NotificationData> &)>(49, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 50, 51 },
        }}),
        // Signal 'markNotificationReadResponse'
        QtMocHelpers::SignalData<void(bool)>(52, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'uploadImageResponse'
        QtMocHelpers::SignalData<void(bool, const QString &, const QString &)>(53, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 }, { QMetaType::QString, 8 }, { QMetaType::QString, 54 },
        }}),
        // Signal 'bidNotification'
        QtMocHelpers::SignalData<void(uint32_t, int64_t, uint32_t, const QString &)>(55, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 32 }, { 0x80000000 | 25, 56 }, { 0x80000000 | 9, 57 }, { QMetaType::QString, 58 },
        }}),
        // Signal 'outbidNotification'
        QtMocHelpers::SignalData<void(uint32_t, const QString &, int64_t, const QString &)>(59, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 32 }, { QMetaType::QString, 60 }, { 0x80000000 | 25, 61 }, { QMetaType::QString, 62 },
        }}),
        // Signal 'chatMessageReceived'
        QtMocHelpers::SignalData<void(uint32_t, const QString &, const QString &)>(63, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 64 }, { QMetaType::QString, 65 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'userLeftRoom'
        QtMocHelpers::SignalData<void(uint32_t, uint32_t, const QString &)>(66, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 10 }, { 0x80000000 | 9, 13 }, { QMetaType::QString, 41 },
        }}),
        // Signal 'timerUpdate'
        QtMocHelpers::SignalData<void(uint32_t, uint32_t)>(67, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 32 }, { 0x80000000 | 9, 68 },
        }}),
        // Signal 'itemSold'
        QtMocHelpers::SignalData<void(uint32_t, uint32_t, const QString &, int64_t)>(69, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 32 }, { 0x80000000 | 9, 57 }, { QMetaType::QString, 58 }, { 0x80000000 | 25, 70 },
        }}),
        // Signal 'auctionFinished'
        QtMocHelpers::SignalData<void(bool)>(71, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 72 },
        }}),
        // Slot 'onConnected'
        QtMocHelpers::SlotData<void()>(73, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDisconnected'
        QtMocHelpers::SlotData<void()>(74, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onReadyRead'
        QtMocHelpers::SlotData<void()>(75, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onError'
        QtMocHelpers::SlotData<void(QAbstractSocket::SocketError)>(76, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 77, 78 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<NetworkClient, qt_meta_tag_ZN13NetworkClientE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject NetworkClient::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13NetworkClientE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13NetworkClientE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN13NetworkClientE_t>.metaTypes,
    nullptr
} };

void NetworkClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<NetworkClient *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->connected(); break;
        case 1: _t->disconnected(); break;
        case 2: _t->error((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->loginResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3]))); break;
        case 4: _t->registerResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 5: _t->createRoomResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3]))); break;
        case 6: _t->joinRoomResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3]))); break;
        case 7: _t->leaveRoomResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 8: _t->roomListReceived((*reinterpret_cast<std::add_pointer_t<QList<RoomData>>>(_a[1]))); break;
        case 9: _t->roomStatsReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[6]))); break;
        case 10: _t->itemsReceived((*reinterpret_cast<std::add_pointer_t<QList<ItemData>>>(_a[1]))); break;
        case 11: _t->createItemResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3]))); break;
        case 12: _t->deleteItemResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 13: _t->startAuctionResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 14: _t->bidResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 15: _t->buyNowResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 16: _t->depositResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[3]))); break;
        case 17: _t->redeemResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[3]))); break;
        case 18: _t->userInfoReceived((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[5]))); break;
        case 19: _t->historyReceived((*reinterpret_cast<std::add_pointer_t<QList<BidHistoryData>>>(_a[1]))); break;
        case 20: _t->notificationsReceived((*reinterpret_cast<std::add_pointer_t<QList<NotificationData>>>(_a[1]))); break;
        case 21: _t->markNotificationReadResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 22: _t->uploadImageResponse((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 23: _t->bidNotification((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 24: _t->outbidNotification((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 25: _t->chatMessageReceived((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 26: _t->userLeftRoom((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 27: _t->timerUpdate((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[2]))); break;
        case 28: _t->itemSold((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[4]))); break;
        case 29: _t->auctionFinished((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 30: _t->onConnected(); break;
        case 31: _t->onDisconnected(); break;
        case 32: _t->onReadyRead(); break;
        case 33: _t->onError((*reinterpret_cast<std::add_pointer_t<QAbstractSocket::SocketError>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 33:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QAbstractSocket::SocketError >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)()>(_a, &NetworkClient::connected, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)()>(_a, &NetworkClient::disconnected, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(const QString & )>(_a, &NetworkClient::error, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & , uint32_t )>(_a, &NetworkClient::loginResponse, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & )>(_a, &NetworkClient::registerResponse, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & , uint32_t )>(_a, &NetworkClient::createRoomResponse, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & , uint32_t )>(_a, &NetworkClient::joinRoomResponse, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & )>(_a, &NetworkClient::leaveRoomResponse, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(const QVector<RoomData> & )>(_a, &NetworkClient::roomListReceived, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(uint32_t , uint32_t , uint32_t , uint32_t , int64_t , uint32_t )>(_a, &NetworkClient::roomStatsReceived, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(const QVector<ItemData> & )>(_a, &NetworkClient::itemsReceived, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & , uint32_t )>(_a, &NetworkClient::createItemResponse, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & )>(_a, &NetworkClient::deleteItemResponse, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & )>(_a, &NetworkClient::startAuctionResponse, 13))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & )>(_a, &NetworkClient::bidResponse, 14))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & )>(_a, &NetworkClient::buyNowResponse, 15))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & , int64_t )>(_a, &NetworkClient::depositResponse, 16))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & , int64_t )>(_a, &NetworkClient::redeemResponse, 17))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(const QString & , const QString & , const QString & , const QString & , int64_t )>(_a, &NetworkClient::userInfoReceived, 18))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(const QVector<BidHistoryData> & )>(_a, &NetworkClient::historyReceived, 19))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(const QVector<NotificationData> & )>(_a, &NetworkClient::notificationsReceived, 20))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool )>(_a, &NetworkClient::markNotificationReadResponse, 21))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool , const QString & , const QString & )>(_a, &NetworkClient::uploadImageResponse, 22))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(uint32_t , int64_t , uint32_t , const QString & )>(_a, &NetworkClient::bidNotification, 23))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(uint32_t , const QString & , int64_t , const QString & )>(_a, &NetworkClient::outbidNotification, 24))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(uint32_t , const QString & , const QString & )>(_a, &NetworkClient::chatMessageReceived, 25))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(uint32_t , uint32_t , const QString & )>(_a, &NetworkClient::userLeftRoom, 26))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(uint32_t , uint32_t )>(_a, &NetworkClient::timerUpdate, 27))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(uint32_t , uint32_t , const QString & , int64_t )>(_a, &NetworkClient::itemSold, 28))
            return;
        if (QtMocHelpers::indexOfMethod<void (NetworkClient::*)(bool )>(_a, &NetworkClient::auctionFinished, 29))
            return;
    }
}

const QMetaObject *NetworkClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *NetworkClient::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13NetworkClientE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int NetworkClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 34)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 34;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 34)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 34;
    }
    return _id;
}

// SIGNAL 0
void NetworkClient::connected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void NetworkClient::disconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void NetworkClient::error(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void NetworkClient::loginResponse(bool _t1, const QString & _t2, uint32_t _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2, _t3);
}

// SIGNAL 4
void NetworkClient::registerResponse(bool _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1, _t2);
}

// SIGNAL 5
void NetworkClient::createRoomResponse(bool _t1, const QString & _t2, uint32_t _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1, _t2, _t3);
}

// SIGNAL 6
void NetworkClient::joinRoomResponse(bool _t1, const QString & _t2, uint32_t _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1, _t2, _t3);
}

// SIGNAL 7
void NetworkClient::leaveRoomResponse(bool _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1, _t2);
}

// SIGNAL 8
void NetworkClient::roomListReceived(const QVector<RoomData> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void NetworkClient::roomStatsReceived(uint32_t _t1, uint32_t _t2, uint32_t _t3, uint32_t _t4, int64_t _t5, uint32_t _t6)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1, _t2, _t3, _t4, _t5, _t6);
}

// SIGNAL 10
void NetworkClient::itemsReceived(const QVector<ItemData> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void NetworkClient::createItemResponse(bool _t1, const QString & _t2, uint32_t _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1, _t2, _t3);
}

// SIGNAL 12
void NetworkClient::deleteItemResponse(bool _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1, _t2);
}

// SIGNAL 13
void NetworkClient::startAuctionResponse(bool _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 13, nullptr, _t1, _t2);
}

// SIGNAL 14
void NetworkClient::bidResponse(bool _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 14, nullptr, _t1, _t2);
}

// SIGNAL 15
void NetworkClient::buyNowResponse(bool _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 15, nullptr, _t1, _t2);
}

// SIGNAL 16
void NetworkClient::depositResponse(bool _t1, const QString & _t2, int64_t _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 16, nullptr, _t1, _t2, _t3);
}

// SIGNAL 17
void NetworkClient::redeemResponse(bool _t1, const QString & _t2, int64_t _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 17, nullptr, _t1, _t2, _t3);
}

// SIGNAL 18
void NetworkClient::userInfoReceived(const QString & _t1, const QString & _t2, const QString & _t3, const QString & _t4, int64_t _t5)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 18, nullptr, _t1, _t2, _t3, _t4, _t5);
}

// SIGNAL 19
void NetworkClient::historyReceived(const QVector<BidHistoryData> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 19, nullptr, _t1);
}

// SIGNAL 20
void NetworkClient::notificationsReceived(const QVector<NotificationData> & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 20, nullptr, _t1);
}

// SIGNAL 21
void NetworkClient::markNotificationReadResponse(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 21, nullptr, _t1);
}

// SIGNAL 22
void NetworkClient::uploadImageResponse(bool _t1, const QString & _t2, const QString & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 22, nullptr, _t1, _t2, _t3);
}

// SIGNAL 23
void NetworkClient::bidNotification(uint32_t _t1, int64_t _t2, uint32_t _t3, const QString & _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 23, nullptr, _t1, _t2, _t3, _t4);
}

// SIGNAL 24
void NetworkClient::outbidNotification(uint32_t _t1, const QString & _t2, int64_t _t3, const QString & _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 24, nullptr, _t1, _t2, _t3, _t4);
}

// SIGNAL 25
void NetworkClient::chatMessageReceived(uint32_t _t1, const QString & _t2, const QString & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 25, nullptr, _t1, _t2, _t3);
}

// SIGNAL 26
void NetworkClient::userLeftRoom(uint32_t _t1, uint32_t _t2, const QString & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 26, nullptr, _t1, _t2, _t3);
}

// SIGNAL 27
void NetworkClient::timerUpdate(uint32_t _t1, uint32_t _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 27, nullptr, _t1, _t2);
}

// SIGNAL 28
void NetworkClient::itemSold(uint32_t _t1, uint32_t _t2, const QString & _t3, int64_t _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 28, nullptr, _t1, _t2, _t3, _t4);
}

// SIGNAL 29
void NetworkClient::auctionFinished(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 29, nullptr, _t1);
}
QT_WARNING_POP
