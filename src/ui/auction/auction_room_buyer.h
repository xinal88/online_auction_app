#ifndef AUCTION_ROOM_BUYER_H
#define AUCTION_ROOM_BUYER_H

#include <QMainWindow>
#include <QTimer>
#include <QNetworkAccessManager>
#include <QLabel>

QT_BEGIN_NAMESPACE
namespace Ui { class AuctionRoomBuyer; }
QT_END_NAMESPACE

struct AuctionItem {
    int itemId;
    QString name;
    QString description;
    double currentBid;
    double buyNowPrice;
    QString highestBidder;
    int timeRemaining;
    QString imageUrl;
};

class AuctionRoomBuyer : public QMainWindow
{
    Q_OBJECT

public:
    AuctionRoomBuyer(QWidget *parent = nullptr);
    ~AuctionRoomBuyer();
    
    void setRoomName(const QString &name);
    void setCurrentItem(const AuctionItem &item);
    void updateTimer(int seconds);
    void updateTimer(uint32_t itemId, uint32_t remainingSec);
    void addActivityMessage(const QString &message);
    void onNewBid(double amount, const QString &bidder);
    
    // Real-time updates
    void updateBid(uint32_t itemId, int64_t newPrice, const QString &winnerName);
    void addChatMessage(const QString &senderName, const QString &message);
    void showItemSold(const QString &winnerName, int64_t finalPrice);

signals:
    void exitRoomRequested();
    void placeBidRequested(double amount);
    void buyNowRequested();
    void sendMessageRequested(const QString &message);
    void sendChatRequested(const QString &message);

private slots:
    void onExitClicked();
    void onPlaceBidClicked();
    void onBuyNowClicked();
    void onQuickBidClicked();
    void onTimerTick();

private:
    Ui::AuctionRoomBuyer *ui;
    void setupConnections();
    void setupQuickBidButtons();
    bool validateBidAmount();
    void resetTimerTo30Seconds();
    void loadImageForLabel(QLabel *label, const QString &url);

    QTimer *m_countdownTimer;
    QNetworkAccessManager *m_networkManager;
    int m_remainingSeconds;
    double m_currentBid;
    bool m_warningShown;
};

#endif // AUCTION_ROOM_BUYER_H
