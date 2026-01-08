#include "history_window.h"
#include "ui_history_window.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QPushButton>

HistoryWindow::HistoryWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::HistoryWindow)
    , m_currentFilter(HistoryFilter::All)
{
    ui->setupUi(this);
    setupConnections();
    
    // Set initial filter
    ui->allFilterButton->setChecked(true);
}

HistoryWindow::~HistoryWindow()
{
    delete ui;
}

void HistoryWindow::setupConnections()
{
    // Navigation
    connect(ui->homeButton, &QPushButton::clicked, this, &HistoryWindow::onHomeButtonClicked);
    connect(ui->roomsButton, &QPushButton::clicked, this, &HistoryWindow::onRoomsButtonClicked);
    connect(ui->accountButton, &QPushButton::clicked, this, &HistoryWindow::onAccountButtonClicked);
    
    // Filters
    connect(ui->allFilterButton, &QPushButton::clicked, this, &HistoryWindow::onFilterButtonClicked);
    connect(ui->bidsFilterButton, &QPushButton::clicked, this, &HistoryWindow::onFilterButtonClicked);
    connect(ui->roomsFilterButton, &QPushButton::clicked, this, &HistoryWindow::onFilterButtonClicked);
    connect(ui->depositsFilterButton, &QPushButton::clicked, this, &HistoryWindow::onFilterButtonClicked);
    connect(ui->redeemsFilterButton, &QPushButton::clicked, this, &HistoryWindow::onFilterButtonClicked);
}

void HistoryWindow::setHistoryItems(const QVector<HistoryItem> &items)
{
    m_allItems = items;
    refreshHistoryList();
}

void HistoryWindow::addHistoryItem(const HistoryItem &item)
{
    m_allItems.prepend(item);  // Add to beginning
    refreshHistoryList();
}

void HistoryWindow::setFilter(HistoryFilter filter)
{
    m_currentFilter = filter;
    
    // Update button states
    ui->allFilterButton->setChecked(filter == HistoryFilter::All);
    ui->bidsFilterButton->setChecked(filter == HistoryFilter::Bids);
    ui->roomsFilterButton->setChecked(filter == HistoryFilter::Rooms);
    ui->depositsFilterButton->setChecked(filter == HistoryFilter::Deposits);
    ui->redeemsFilterButton->setChecked(filter == HistoryFilter::Redeems);
    
    refreshHistoryList();
}

void HistoryWindow::resetNavigation()
{
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(false);
}

void HistoryWindow::onHomeButtonClicked()
{
    ui->homeButton->setChecked(true);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(false);
    emit navigateToHome();
}

void HistoryWindow::onRoomsButtonClicked()
{
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(true);
    ui->accountButton->setChecked(false);
    emit navigateToRooms();
}

void HistoryWindow::onAccountButtonClicked()
{
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(true);
    emit navigateToAccount();
}

void HistoryWindow::onFilterButtonClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    
    if (btn == ui->allFilterButton) {
        setFilter(HistoryFilter::All);
    } else if (btn == ui->bidsFilterButton) {
        setFilter(HistoryFilter::Bids);
    } else if (btn == ui->roomsFilterButton) {
        setFilter(HistoryFilter::Rooms);
    } else if (btn == ui->depositsFilterButton) {
        setFilter(HistoryFilter::Deposits);
    } else if (btn == ui->redeemsFilterButton) {
        setFilter(HistoryFilter::Redeems);
    }
}

void HistoryWindow::refreshHistoryList()
{
    // Clear existing items
    QLayout *layout = ui->historyContainer->layout();
    if (layout) {
        QLayoutItem *item;
        while ((item = layout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
    } else {
        layout = new QVBoxLayout(ui->historyContainer);
        layout->setSpacing(16);
        layout->setContentsMargins(0, 0, 0, 0);
    }
    
    // Filter items
    QVector<HistoryItem> filteredItems;
    if (m_currentFilter == HistoryFilter::All) {
        filteredItems = m_allItems;
    } else {
        for (const HistoryItem &item : m_allItems) {
            if (item.type == m_currentFilter) {
                filteredItems.append(item);
            }
        }
    }
    
    // Add filtered items
    if (filteredItems.isEmpty()) {
        QLabel *emptyLabel = new QLabel("No activity found");
        emptyLabel->setAlignment(Qt::AlignCenter);
        emptyLabel->setStyleSheet(
            "QLabel { "
            "  color: #999999; "
            "  font-size: 14px; "
            "  padding: 64px; "
            "}"
        );
        layout->addWidget(emptyLabel);
    } else {
        for (const HistoryItem &item : filteredItems) {
            QWidget *card = createHistoryCard(item);
            layout->addWidget(card);
        }
    }
    
    // Add stretch - cast to QVBoxLayout
    QVBoxLayout *vboxLayout = qobject_cast<QVBoxLayout*>(layout);
    if (vboxLayout) {
        vboxLayout->addStretch();
    }
}

QWidget* HistoryWindow::createHistoryCard(const HistoryItem &item)
{
    QFrame *card = new QFrame();
    card->setStyleSheet(
        "QFrame { "
        "  background-color: #ffffff; "
        "  border: 1px solid #e0e0e0; "
        "  border-radius: 4px; "
        "  padding: 20px; "
        "}"
        "QFrame:hover { "
        "  border-color: #000000; "
        "}"
    );
    
    QHBoxLayout *mainLayout = new QHBoxLayout(card);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // Left side - Type badge, description, timestamp
    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->setSpacing(8);
    
    // Type badge and status
    QHBoxLayout *badgeLayout = new QHBoxLayout();
    badgeLayout->setSpacing(8);
    
    QLabel *typeBadge = new QLabel(QString("%1 %2").arg(getTypeIcon(item.type)).arg(getTypeName(item.type)));
    typeBadge->setStyleSheet(getTypeBadgeStyle(item.type));
    badgeLayout->addWidget(typeBadge);
    
    if (!item.status.isEmpty()) {
        QLabel *statusLabel = new QLabel(QString("• %1").arg(item.status));
        statusLabel->setStyleSheet("QLabel { font-size: 12px; color: #999999; }");
        badgeLayout->addWidget(statusLabel);
    }
    
    badgeLayout->addStretch();
    leftLayout->addLayout(badgeLayout);
    
    // Description
    QLabel *descLabel = new QLabel(item.description);
    descLabel->setStyleSheet("QLabel { font-size: 14px; color: #000000; font-weight: 500; }");
    descLabel->setWordWrap(true);
    leftLayout->addWidget(descLabel);
    
    // Timestamp
    QLabel *timeLabel = new QLabel(item.timestamp.toString("yyyy-MM-dd HH:mm"));
    timeLabel->setStyleSheet("QLabel { font-size: 13px; color: #666666; }");
    leftLayout->addWidget(timeLabel);
    
    mainLayout->addLayout(leftLayout, 1);
    
    // Right side - Amount (if applicable)
    if (item.amount != 0) {
        QLabel *amountLabel = new QLabel();
        QString amountText;
        QString amountColor = "#000000";
        
        if (item.type == HistoryFilter::Deposits || item.type == HistoryFilter::Bids) {
            if (item.type == HistoryFilter::Deposits) {
                amountText = QString("+$%1").arg(item.amount, 0, 'f', 0);
                amountColor = "#000000";
            } else {
                amountText = QString("-$%1").arg(item.amount, 0, 'f', 0);
                amountColor = "#666666";
            }
        } else {
            amountText = QString("-$%1").arg(item.amount, 0, 'f', 0);
            amountColor = "#666666";
        }
        
        amountLabel->setText(amountText);
        amountLabel->setStyleSheet(QString("QLabel { font-size: 18px; font-weight: 600; color: %1; }").arg(amountColor));
        amountLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        mainLayout->addWidget(amountLabel);
    }
    
    return card;
}

QString HistoryWindow::getTypeIcon(HistoryFilter type) const
{
    switch (type) {
        case HistoryFilter::Deposits:
        case HistoryFilter::Redeems:
            return "$";
        case HistoryFilter::Bids:
            return "🕐";
        case HistoryFilter::Rooms:
            return "🕐";
        default:
            return "•";
    }
}

QString HistoryWindow::getTypeName(HistoryFilter type) const
{
    switch (type) {
        case HistoryFilter::Bids:
            return "Bid";
        case HistoryFilter::Rooms:
            return "Join";
        case HistoryFilter::Deposits:
            return "Deposit";
        case HistoryFilter::Redeems:
            return "Redeem";
        default:
            return "Activity";
    }
}

QString HistoryWindow::getTypeBadgeStyle(HistoryFilter type) const
{
    QString baseStyle = "QLabel { padding: 4px 8px; font-size: 12px; font-weight: 600; border-radius: 2px; ";
    
    switch (type) {
        case HistoryFilter::Deposits:
            return baseStyle + "background-color: #f0f0f0; color: #333333; }";
        case HistoryFilter::Redeems:
            return baseStyle + "background-color: #f0f0f0; color: #333333; }";
        case HistoryFilter::Bids:
            return baseStyle + "background-color: #f5f5f5; color: #666666; }";
        case HistoryFilter::Rooms:
            return baseStyle + "background-color: #f5f5f5; color: #666666; }";
        default:
            return baseStyle + "background-color: #000000; color: #ffffff; }";
    }
}
