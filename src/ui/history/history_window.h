#ifndef HISTORY_WINDOW_H
#define HISTORY_WINDOW_H

#include <QMainWindow>
#include <QVector>
#include <QDateTime>

QT_BEGIN_NAMESPACE
namespace Ui { class HistoryWindow; }
QT_END_NAMESPACE

enum class HistoryFilter {
    All,
    Bids,
    Rooms,
    Deposits,
    Redeems
};

struct HistoryItem {
    HistoryFilter type;
    QString description;
    QDateTime timestamp;
    double amount;
    QString status;
};

class HistoryWindow : public QMainWindow
{
    Q_OBJECT

public:
    HistoryWindow(QWidget *parent = nullptr);
    ~HistoryWindow();
    
    void setHistoryItems(const QVector<HistoryItem> &items);
    void addHistoryItem(const HistoryItem &item);
    void setFilter(HistoryFilter filter);
    void resetNavigation();  // Reset navigation to Account active

signals:
    void navigateToHome();
    void navigateToRooms();
    void navigateToAccount();

private slots:
    void onFilterButtonClicked();
    void onHomeButtonClicked();
    void onRoomsButtonClicked();
    void onAccountButtonClicked();

private:
    Ui::HistoryWindow *ui;
    void setupConnections();
    void refreshHistoryList();
    QWidget* createHistoryCard(const HistoryItem &item);
    QString getTypeIcon(HistoryFilter type) const;
    QString getTypeName(HistoryFilter type) const;
    QString getTypeBadgeStyle(HistoryFilter type) const;
    
    QVector<HistoryItem> m_allItems;
    HistoryFilter m_currentFilter;
};

#endif // HISTORY_WINDOW_H
