#ifndef HOME_WINDOW_H
#define HOME_WINDOW_H

#include <QMainWindow>
#include <QVector>
#include <QCheckBox>
#include "../rooms/rooms_window.h"  // For UIRoomInfo

QT_BEGIN_NAMESPACE
namespace Ui { class HomeWindow; }
class QFrame;
QT_END_NAMESPACE

struct AuctionItemInfo {
    int itemId;
    int roomId;
    QString name;
    QString description;
    QString imageUrl;
    double currentPrice;
    QString timeRemaining;
    QString roomName;
    QString status;  // "Live", "Upcoming", "Ended"
    bool isPrivate;
};

class HomeWindow : public QMainWindow
{
    Q_OBJECT

public:
    HomeWindow(QWidget *parent = nullptr);
    ~HomeWindow();
    
    void setUsername(const QString &username);
    void setAuctionItems(const QVector<AuctionItemInfo> &items);
    void refreshResults();
    void resetNavigation();  // Reset navigation to Home active

signals:
    void navigateToRooms();
    void navigateToAccount();
    void searchRequested(const QString &query);
    void joinRoomRequested(int roomId);
    void logoutRequested();

public slots:
    void setRooms(const QVector<UIRoomInfo> &rooms);

private slots:
    void onHomeButtonClicked();
    void onRoomsButtonClicked();
    void onAccountButtonClicked();
    void onSearchRequested();
    void onSearchModeChanged();
    void onAdvancedToggled();
    void onSearchButtonClicked();

private:
    Ui::HomeWindow *ui;
    void setupConnections();
    QFrame* createItemCard(const AuctionItemInfo &item);
    void applyFilters();
    void updateNavigation();
    
    QVector<AuctionItemInfo> m_allItems;
    QVector<AuctionItemInfo> m_filteredItems;
    bool m_showAdvanced;
    bool m_searchByRooms;
    QString m_username;
    
    // Filter checkboxes
    QCheckBox *m_upcomingCheck;
    QCheckBox *m_liveCheck;
    QCheckBox *m_endedCheck;
    QCheckBox *m_publicCheck;
    QCheckBox *m_privateCheck;
};

#endif // HOME_WINDOW_H
