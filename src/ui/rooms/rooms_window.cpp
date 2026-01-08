#include "rooms_window.h"
#include "ui_rooms_window.h"
#include "../common/custom_dialog.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QDialog>
#include <QLineEdit>
#include <QCheckBox>
#include <QGraphicsDropShadowEffect>

RoomsWindow::RoomsWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::RoomsWindow)
{
    ui->setupUi(this);
    setupConnections();
    
    // Add sample rooms for testing
    UIRoomInfo room1;
    room1.roomId = 1;
    room1.name = "My Collectibles Auction";
    room1.status = "Live";
    room1.visibility = "Public";
    room1.participants = 15;
    room1.items = 4;
    m_rooms.append(room1);
    
    UIRoomInfo room2;
    room2.roomId = 2;
    room2.name = "Private Estate Sale";
    room2.status = "Upcoming";
    room2.visibility = "Private";
    room2.participants = 8;
    room2.items = 7;
    m_rooms.append(room2);
    
    refreshRoomsList();
}

RoomsWindow::~RoomsWindow()
{
    delete ui;
}

void RoomsWindow::setupConnections()
{
    connect(ui->createRoomButton, &QPushButton::clicked, this, &RoomsWindow::onCreateRoomClicked);
    connect(ui->homeButton, &QPushButton::clicked, this, &RoomsWindow::onHomeButtonClicked);
    connect(ui->accountButton, &QPushButton::clicked, this, &RoomsWindow::onAccountButtonClicked);
}

void RoomsWindow::onHomeButtonClicked()
{
    ui->homeButton->setChecked(true);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(false);
    emit navigateToHome();
}

void RoomsWindow::onAccountButtonClicked()
{
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(true);
    emit navigateToAccount();
}

void RoomsWindow::resetNavigation()
{
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(true);
    ui->accountButton->setChecked(false);
}

void RoomsWindow::setRooms(const QVector<UIRoomInfo> &rooms)
{
    m_rooms = rooms;
    refreshRoomsList();
}

void RoomsWindow::addRoom(const UIRoomInfo &room)
{
    m_rooms.append(room);
    refreshRoomsList();
}

void RoomsWindow::onCreateRoomClicked()
{
    // Create modal dialog with modern styling
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Create New Room");
    dialog->setModal(true);
    dialog->setMinimumWidth(540);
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
        "  font-size: 26px; "
        "  font-weight: 600; "
        "  margin-bottom: 8px; "
        "  color: #000000; "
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
        "QCheckBox { "
        "  color: #000000; "
        "  font-size: 14px; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "  spacing: 8px; "
        "}"
        "QCheckBox::indicator { "
        "  width: 18px; "
        "  height: 18px; "
        "  border-radius: 4px; "
        "  border: 2px solid #bdbdbd; "
        "}"
        "QCheckBox::indicator:checked { "
        "  background-color: #000000; "
        "  border-color: #000000; "
        "}"
        "QPushButton { "
        "  padding: 14px 32px; "
        "  font-size: 15px; "
        "  font-weight: 600; "
        "  border-radius: 6px; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QPushButton#createButton { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  border: none; "
        "  min-width: 120px; "
        "}"
        "QPushButton#createButton:hover { "
        "  background-color: #2c2c2c; "
        "}"
        "QPushButton#createButton:pressed { "
        "  background-color: #1a1a1a; "
        "}"
        "QPushButton#cancelButton { "
        "  background-color: #f5f5f5; "
        "  color: #000000; "
        "  border: 1px solid #e0e0e0; "
        "  min-width: 100px; "
        "}"
        "QPushButton#cancelButton:hover { "
        "  background-color: #eeeeee; "
        "  border-color: #bdbdbd; "
        "}"
    );
    
    QVBoxLayout *mainLayout = new QVBoxLayout(dialog);
    mainLayout->setSpacing(24);
    mainLayout->setContentsMargins(40, 40, 40, 40);
    
    // Title
    QLabel *titleLabel = new QLabel("Create New Room");
    titleLabel->setObjectName("titleLabel");
    mainLayout->addWidget(titleLabel);
    
    // Room Name
    QLabel *nameLabel = new QLabel("Room Name");
    mainLayout->addWidget(nameLabel);
    
    QLineEdit *nameInput = new QLineEdit();
    nameInput->setPlaceholderText("Enter room name");
    mainLayout->addWidget(nameInput);
    
    // Private checkbox
    QCheckBox *privateCheckbox = new QCheckBox("Make this room private");
    mainLayout->addWidget(privateCheckbox);
    
    // Password field (initially hidden)
    QLabel *passwordLabel = new QLabel("Room Password");
    passwordLabel->setVisible(false);
    mainLayout->addWidget(passwordLabel);
    
    QLineEdit *passwordInput = new QLineEdit();
    passwordInput->setPlaceholderText("Set a password");
    passwordInput->setEchoMode(QLineEdit::Password);
    passwordInput->setVisible(false);
    mainLayout->addWidget(passwordInput);
    
    // Show/hide password field based on checkbox
    connect(privateCheckbox, &QCheckBox::toggled, [passwordLabel, passwordInput](bool checked) {
        passwordLabel->setVisible(checked);
        passwordInput->setVisible(checked);
    });
    
    // Buttons
    mainLayout->addSpacing(20);
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(16);
    buttonLayout->addStretch();
    
    QPushButton *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("cancelButton");
    connect(cancelButton, &QPushButton::clicked, dialog, &QDialog::reject);
    buttonLayout->addWidget(cancelButton);
    
    QPushButton *createButton = new QPushButton("Create Room");
    createButton->setObjectName("createButton");
    createButton->setCursor(Qt::PointingHandCursor);
    connect(createButton, &QPushButton::clicked, [this, dialog, nameInput, privateCheckbox, passwordInput]() {
        QString roomName = nameInput->text().trimmed();
        if (roomName.isEmpty()) {
            CustomDialog::showWarning(dialog, "Validation Error", "Please enter a room name.");
            return;
        }
        
        if (privateCheckbox->isChecked() && passwordInput->text().isEmpty()) {
            CustomDialog::showWarning(dialog, "Validation Error", "Please set a password for private room.");
            return;
        }
        
        // Emit signal to create room on server
        emit createRoomRequested(roomName, "", privateCheckbox->isChecked(), passwordInput->text());
        dialog->accept();
    });
    buttonLayout->addWidget(createButton);
    buttonLayout->addStretch();
    
    mainLayout->addLayout(buttonLayout);
    
    dialog->exec();
    delete dialog;
}

void RoomsWindow::refreshRoomsList()
{
    // Create container widget with white background
    QWidget *container = new QWidget();
    container->setStyleSheet("QWidget { background-color: #ffffff; }");
    
    QGridLayout *gridLayout = new QGridLayout(container);
    gridLayout->setSpacing(24);
    gridLayout->setContentsMargins(24, 24, 24, 24);
    
    int row = 0, col = 0;
    const int maxCols = 2;  // Changed to 2 columns to match reference
    
    for (const UIRoomInfo &room : m_rooms) {
        QFrame *roomCard = createRoomCard(room);
        gridLayout->addWidget(roomCard, row, col);
        
        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }
    
    // Add stretch to push cards to top
    gridLayout->setRowStretch(row + 1, 1);
    
    ui->roomsScrollArea->setWidget(container);
    ui->roomsScrollArea->setStyleSheet(
        "QScrollArea { "
        "  background-color: #ffffff; "
        "  border: none; "
        "}"
        "QScrollArea > QWidget > QWidget { background-color: #ffffff; }"
    );
}

QFrame* RoomsWindow::createRoomCard(const UIRoomInfo &room)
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
        "QLabel#roomName { "
        "  font-size: 18px; "
        "  font-weight: 600; "
        "  color: #000000; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLabel#roomOwner { "
        "  font-size: 13px; "
        "  color: #757575; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLabel#statusBadge { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  padding: 6px 14px; "
        "  font-size: 11px; "
        "  font-weight: 600; "
        "  border-radius: 3px; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLabel#visibilityBadge { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  padding: 6px 14px; "
        "  font-size: 11px; "
        "  font-weight: 600; "
        "  border-radius: 3px; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLabel#infoLabel { "
        "  font-size: 11px; "
        "  color: #9e9e9e; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLabel#infoValue { "
        "  font-size: 15px; "
        "  font-weight: 500; "
        "  color: #000000; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QPushButton { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  border: none; "
        "  border-radius: 4px; "
        "  padding: 14px; "
        "  font-size: 14px; "
        "  font-weight: 600; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QPushButton:hover { "
        "  background-color: #2c2c2c; "
        "}"
        "QPushButton:pressed { "
        "  background-color: #1a1a1a; "
        "}"
    );
    card->setMinimumSize(340, 240);
    card->setMaximumWidth(480);
    
    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setSpacing(12);
    cardLayout->setContentsMargins(20, 20, 20, 20);
    
    // Header with name and badges
    QHBoxLayout *headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(12);
    
    QVBoxLayout *nameLayout = new QVBoxLayout();
    nameLayout->setSpacing(6);
    QLabel *nameLabel = new QLabel(room.name);
    nameLabel->setObjectName("roomName");
    nameLayout->addWidget(nameLabel);
    
    QLabel *ownerLabel = new QLabel("by You");
    ownerLabel->setObjectName("roomOwner");
    nameLayout->addWidget(ownerLabel);
    
    headerLayout->addLayout(nameLayout, 1);
    
    // Badges container
    QWidget *badgesContainer = new QWidget();
    badgesContainer->setStyleSheet("QWidget { background: transparent; border: none; }");
    QVBoxLayout *badgesLayout = new QVBoxLayout(badgesContainer);
    badgesLayout->setSpacing(6);
    badgesLayout->setContentsMargins(0, 0, 0, 0);
    badgesLayout->setAlignment(Qt::AlignRight | Qt::AlignTop);
    
    QLabel *statusBadge = new QLabel(room.status);
    statusBadge->setObjectName("statusBadge");
    statusBadge->setAlignment(Qt::AlignCenter);
    if (room.status == "Live") {
        statusBadge->setStyleSheet("background-color: #000000; color: #ffffff; padding: 6px 14px; border-radius: 3px; border: none;");
    } else {
        statusBadge->setStyleSheet("background-color: #e5e5e5; color: #666666; padding: 6px 14px; border-radius: 3px; border: none;");
    }
    badgesLayout->addWidget(statusBadge);
    
    QLabel *visibilityBadge = new QLabel(room.visibility);
    visibilityBadge->setObjectName("visibilityBadge");
    visibilityBadge->setAlignment(Qt::AlignCenter);
    if (room.visibility == "Private") {
        visibilityBadge->setStyleSheet("background-color: #000000; color: #ffffff; padding: 6px 14px; border-radius: 3px; border: none;");
    } else {
        visibilityBadge->setStyleSheet("background-color: #ffffff; color: #000000; border: 1px solid #d4d4d4; padding: 6px 14px; border-radius: 3px;");
    }
    badgesLayout->addWidget(visibilityBadge);
    
    headerLayout->addWidget(badgesContainer);
    cardLayout->addLayout(headerLayout);
    
    // Info grid - no borders
    QWidget *infoContainer = new QWidget();
    infoContainer->setStyleSheet("QWidget { background: transparent; border: none; }");
    QGridLayout *infoGrid = new QGridLayout(infoContainer);
    infoGrid->setSpacing(16);
    infoGrid->setContentsMargins(0, 0, 0, 0);
    
    QLabel *participantsLabel = new QLabel("Participants");
    participantsLabel->setObjectName("infoLabel");
    participantsLabel->setStyleSheet("QLabel { border: none; background: transparent; }");
    infoGrid->addWidget(participantsLabel, 0, 0);
    
    QLabel *participantsValue = new QLabel(QString("👥 %1").arg(room.participants));
    participantsValue->setObjectName("infoValue");
    participantsValue->setStyleSheet("QLabel { border: none; background: transparent; }");
    infoGrid->addWidget(participantsValue, 1, 0);
    
    QLabel *itemsLabel = new QLabel("Items");
    itemsLabel->setObjectName("infoLabel");
    itemsLabel->setStyleSheet("QLabel { border: none; background: transparent; }");
    infoGrid->addWidget(itemsLabel, 0, 1);
    
    QLabel *itemsValue = new QLabel(QString::number(room.items));
    itemsValue->setObjectName("infoValue");
    itemsValue->setStyleSheet("QLabel { border: none; background: transparent; }");
    infoGrid->addWidget(itemsValue, 1, 1);
    
    cardLayout->addWidget(infoContainer);
    
    cardLayout->addStretch();
    
    // Manage button
    QPushButton *manageButton = new QPushButton("Manage Room");
    connect(manageButton, &QPushButton::clicked, [this, room]() {
        emit manageRoomRequested(room.roomId);
    });
    cardLayout->addWidget(manageButton);
    
    return card;
}
