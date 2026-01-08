/****************************************************************************
** Meta object code from reading C++ file 'auction_room_buyer.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../auction/auction_room_buyer.h"
#include <QtNetwork/QSslError>
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'auction_room_buyer.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN16AuctionRoomBuyerE_t {};
} // unnamed namespace

template <> constexpr inline auto AuctionRoomBuyer::qt_create_metaobjectdata<qt_meta_tag_ZN16AuctionRoomBuyerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "AuctionRoomBuyer",
        "exitRoomRequested",
        "",
        "placeBidRequested",
        "amount",
        "buyNowRequested",
        "sendMessageRequested",
        "message",
        "sendChatRequested",
        "onExitClicked",
        "onPlaceBidClicked",
        "onBuyNowClicked",
        "onQuickBidClicked",
        "onTimerTick"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'exitRoomRequested'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'placeBidRequested'
        QtMocHelpers::SignalData<void(double)>(3, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 4 },
        }}),
        // Signal 'buyNowRequested'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'sendMessageRequested'
        QtMocHelpers::SignalData<void(const QString &)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 7 },
        }}),
        // Signal 'sendChatRequested'
        QtMocHelpers::SignalData<void(const QString &)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 7 },
        }}),
        // Slot 'onExitClicked'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onPlaceBidClicked'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onBuyNowClicked'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onQuickBidClicked'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onTimerTick'
        QtMocHelpers::SlotData<void()>(13, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<AuctionRoomBuyer, qt_meta_tag_ZN16AuctionRoomBuyerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject AuctionRoomBuyer::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16AuctionRoomBuyerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16AuctionRoomBuyerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16AuctionRoomBuyerE_t>.metaTypes,
    nullptr
} };

void AuctionRoomBuyer::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<AuctionRoomBuyer *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->exitRoomRequested(); break;
        case 1: _t->placeBidRequested((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 2: _t->buyNowRequested(); break;
        case 3: _t->sendMessageRequested((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 4: _t->sendChatRequested((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->onExitClicked(); break;
        case 6: _t->onPlaceBidClicked(); break;
        case 7: _t->onBuyNowClicked(); break;
        case 8: _t->onQuickBidClicked(); break;
        case 9: _t->onTimerTick(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomBuyer::*)()>(_a, &AuctionRoomBuyer::exitRoomRequested, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomBuyer::*)(double )>(_a, &AuctionRoomBuyer::placeBidRequested, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomBuyer::*)()>(_a, &AuctionRoomBuyer::buyNowRequested, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomBuyer::*)(const QString & )>(_a, &AuctionRoomBuyer::sendMessageRequested, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (AuctionRoomBuyer::*)(const QString & )>(_a, &AuctionRoomBuyer::sendChatRequested, 4))
            return;
    }
}

const QMetaObject *AuctionRoomBuyer::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AuctionRoomBuyer::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16AuctionRoomBuyerE_t>.strings))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int AuctionRoomBuyer::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void AuctionRoomBuyer::exitRoomRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void AuctionRoomBuyer::placeBidRequested(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void AuctionRoomBuyer::buyNowRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void AuctionRoomBuyer::sendMessageRequested(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void AuctionRoomBuyer::sendChatRequested(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}
QT_WARNING_POP
