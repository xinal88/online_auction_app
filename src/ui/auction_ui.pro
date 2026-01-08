QT += core gui widgets network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Output directories
DESTDIR = ../../build
OBJECTS_DIR = ../../build/obj
MOC_DIR = ../../build/moc
UI_DIR = ../../build/ui
RCC_DIR = ../../build/rcc

# Include paths
INCLUDEPATH += ../common

# Source files
SOURCES += \
    main.cpp \
    app_controller.cpp \
    network/network_client.cpp \
    common/custom_dialog.cpp \
    auth/login_window.cpp \
    auth/signup_window.cpp \
    home/home_window.cpp \
    rooms/rooms_window.cpp \
    auction/auction_room_buyer.cpp \
    auction/auction_room_seller.cpp \
    account/account_window.cpp \
    history/history_window.cpp

# Header files
HEADERS += \
    app_controller.h \
    network/network_client.h \
    common/custom_dialog.h \
    auth/login_window.h \
    auth/signup_window.h \
    home/home_window.h \
    rooms/rooms_window.h \
    auction/auction_room_buyer.h \
    auction/auction_room_seller.h \
    account/account_window.h \
    history/history_window.h

# UI files
FORMS += \
    auth/login_window.ui \
    auth/signup_window.ui \
    home/home_window.ui \
    rooms/rooms_window.ui \
    auction/auction_room_buyer.ui \
    auction/auction_room_seller.ui \
    account/account_window.ui \
    history/history_window.ui

# Windows-specific libraries for network byte order functions
win32: LIBS += -lws2_32

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
