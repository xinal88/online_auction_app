#ifndef AUCTION_ROOM_SELLER_H
#define AUCTION_ROOM_SELLER_H

#include <QMainWindow>
#include <QVector>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class AuctionRoomSeller; }
QT_END_NAMESPACE

struct SellerItem {
    int itemId;
    QString name;
    QString description;
    double startingPrice;
    double buyNowPrice;
    int duration;
    QString status;
    QString imageUrl;
};

// Forward declaration for network data
struct ItemData;

class AuctionRoomSeller : public QMainWindow
{
    Q_OBJECT

public:
    AuctionRoomSeller(QWidget *parent = nullptr);
    ~AuctionRoomSeller();
    
    void setRoomName(const QString &name);
    void setRoomStats(int totalItems, int pendingItems, const QString &status);
    void setRoomStats(uint32_t totalItems, uint32_t activeItems, uint32_t soldItems,
                     uint32_t participants, int64_t revenue, uint32_t totalBids);
    void setItems(const QVector<SellerItem> &items);
    void setItems(const QVector<ItemData> &items);
    
    // Real-time updates
    void updateBid(uint32_t itemId, int64_t newPrice, const QString &winnerName);
    void updateTimer(uint32_t itemId, uint32_t remainingSec);
    void addChatMessage(const QString &senderName, const QString &message);
    void showItemSold(const QString &winnerName, int64_t finalPrice);

    // Called when server confirms auction started
    void onAuctionStarted();

signals:
    void backToRoomsRequested();
    void startAuctionRequested();
    void addItemRequested();
    void createItemRequested(const QString &name, const QString &description,
                            int64_t startPrice, int64_t buyNowPrice, uint32_t duration,
                            const QString &imagePath);
    void deleteItemRequested(uint32_t itemId);
    void sendChatRequested(const QString &message);
    void auctionStarted();
    void auctionCompleted();
    void roomVisibilityChanged(bool isPrivate, const QString &password);

private slots:
    void onBackClicked();
    void onStartAuctionClicked();
    void onAddItemClicked();
    void onPrivateButtonClicked();
    void onTimerTick();

private:
    Ui::AuctionRoomSeller *ui;
    void setupConnections();
    void refreshItemsList();
    void startItemTimer();
    void updatePrivateButton();
    
    QVector<SellerItem> m_items;
    bool m_isPrivate;
    QString m_roomPassword;
    bool m_isAuctionRunning;
    QTimer *m_auctionTimer;
    int m_currentItemIndex;
    int m_remainingTime;
};

#endif // AUCTION_ROOM_SELLER_H
