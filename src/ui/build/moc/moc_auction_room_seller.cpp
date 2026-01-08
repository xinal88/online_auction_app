/****************************************************************************
** Meta object code from reading C++ file 'auction_room_seller.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../auction/auction_room_seller.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'auction_room_seller.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN17AuctionRoomSellerE_t {};
} // unnamed namespace

template <> constexpr inline auto AuctionRoomSeller::qt_create_metaobjectdata<qt_meta_tag_ZN17AuctionRoomSellerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "AuctionRoomSeller",
        "backToRoomsRequested",
        "",
        "startAuctionRequested",
        "addItemRequested",
        "createItemRequested",
        "name",
        "description",
        "int64_t",
        "startPrice",
        "buyNowPrice",
        "uint32_t",
        "duration",
        "imagePath",
        "deleteItemRequested",
        "itemId",
        "sendChatRequested",
        "message",
        "auctionStarted",
        "auctionCompleted",
        "roomVisibilityChanged",
        "isPrivate",
        "password",
        "onBackClicked",
        "onStartAuctionClicked",
        "onAddItemClicked",
        "onPrivateButtonClicked",
        "onTimerTick"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'backToRoomsRequested'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'startAuctionRequested'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'addItemRequested'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'createItemRequested'
        QtMocHelpers::SignalData<void(const QString &, const QString &, int64_t, int64_t, uint32_t, const QString &)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 6 }, { QMetaType::QString, 7 }, { 0x80000000 | 8, 9 }, { 0x80000000 | 8, 10 },
            { 0x80000000 | 11, 12 }, { QMetaType::QString, 13 },
        }}),
        // Signal 'deleteItemRequested'
        QtMocHelpers::SignalData<void(uint32_t)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 11, 15 },
        }}),
        // Signal 'sendChatRequested'
        QtMocHelpers::SignalData<void(const QString &)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 17 },
        }}),
        // Signal 'auctionStarted'
        QtMocHelpers::SignalData<void()>(18, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'auctionCompleted'
        QtMocHelpers::SignalData<void()>(19, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'roomVisibilityChanged'
        QtMocHelpers::SignalData<void(bool, const QString &)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 21 }, { QMetaType::QString, 22 },
        }}),
        // Slot 'onBackClicked'
        QtMocHelpers::SlotData<void()>(23, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onStartAuctionClicked'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onAddItemClicked'
        QtMocHelpers::SlotData<void()>(25, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onPrivateButtonClicked'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onTimerTick'
        QtMocHelpers::SlotData<void()>(27, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<AuctionRoomSeller, qt_meta_tag_ZN17AuctionRoomSellerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject AuctionRoomSeller::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17AuctionRoomSellerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17AuctionRoomSellerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN17AuctionRoomSellerE_t>.metaTypes,
    nullptr
} };

void AuctionRoomSeller::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<AuctionRoomSeller *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->backToRoomsRequested(); break;
        case 1: _t->startAuctionRequested(); break;
        case 2: _t->addItemRequested(); break;
        case 3: _t->createItemRequested((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<int64_t>>(_a[4])),(*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[5])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[6]))); break;
        case 4: _t->deleteItemRequested((*reinterpret_cast<std::add_pointer_t<uint32_t>>(_a[1]))); break;
        case 5: _t->sendChatRequested((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 6: _t->auctionStarted(); break;
        case 7: _t->auctionCompleted(); break;
        case 8: _t->roomVisibilityChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 9: _t->onBackClicked(); break;
        case 10: _t->onStartAuctionClicked(); break;
        case 11: _t->onAddItemClicked(); break;
        case 12: _t->onPrivateButtonClicked(); break;
        case 13: _t->onTimerTick(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomSeller::*)()>(_a, &AuctionRoomSeller::backToRoomsRequested, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomSeller::*)()>(_a, &AuctionRoomSeller::startAuctionRequested, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomSeller::*)()>(_a, &AuctionRoomSeller::addItemRequested, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomSeller::*)(const QString & , const QString & , int64_t , int64_t , uint32_t , const QString & )>(_a, &AuctionRoomSeller::createItemRequested, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomSeller::*)(uint32_t )>(_a, &AuctionRoomSeller::deleteItemRequested, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomSeller::*)(const QString & )>(_a, &AuctionRoomSeller::sendChatRequested, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomSeller::*)()>(_a, &AuctionRoomSeller::auctionStarted, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomSeller::*)()>(_a, &AuctionRoomSeller::auctionCompleted, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomSeller::*)(bool , const QString & )>(_a, &AuctionRoomSeller::roomVisibilityChanged, 8))
            return;
    }
}

const QMetaObject *AuctionRoomSeller::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AuctionRoomSeller::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17AuctionRoomSellerE_t>.strings))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int AuctionRoomSeller::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 14;
    }
    return _id;
}

// SIGNAL 0
void AuctionRoomSeller::backToRoomsRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AuctionRoomSeller::startAuctionRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void AuctionRoomSeller::addItemRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AuctionRoomSeller::createItemRequested(const QString & _t1, const QString & _t2, int64_t _t3, int64_t _t4, uint32_t _t5, const QString & _t6)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2, _t3, _t4, _t5, _t6);
}

// SIGNAL 4
void AuctionRoomSeller::deleteItemRequested(uint32_t _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void AuctionRoomSeller::sendChatRequested(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void AuctionRoomSeller::auctionStarted()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void AuctionRoomSeller::auctionCompleted()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void AuctionRoomSeller::roomVisibilityChanged(bool _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1, _t2);
}
QT_WARNING_POP
