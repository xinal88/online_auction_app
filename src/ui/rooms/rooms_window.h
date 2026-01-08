#ifndef ROOMS_WINDOW_H
#define ROOMS_WINDOW_H

#include <QMainWindow>
#include <QVector>

QT_BEGIN_NAMESPACE
namespace Ui { class RoomsWindow; }
class QFrame;
QT_END_NAMESPACE

struct UIRoomInfo {
    int roomId;
    QString name;
    QString status;
    QString visibility;
    int participants;
    int items;
    uint32_t createdBy;
};

class RoomsWindow : public QMainWindow
{
    Q_OBJECT

public:
    RoomsWindow(QWidget *parent = nullptr);
    ~RoomsWindow();
    
    void setRooms(const QVector<UIRoomInfo> &rooms);
    void addRoom(const UIRoomInfo &room);
    void resetNavigation();  // Reset navigation to Rooms active

signals:
    void createRoomRequested(const QString &name, const QString &description,
                            bool isPrivate, const QString &pin);
    void refreshRequested();
    void manageRoomRequested(int roomId);
    void navigateToHome();
    void navigateToAccount();

private slots:
    void onCreateRoomClicked();
    void onHomeButtonClicked();
    void onAccountButtonClicked();

private:
    Ui::RoomsWindow *ui;
    void setupConnections();
    void refreshRoomsList();
    QFrame* createRoomCard(const UIRoomInfo &room);
    
    QVector<UIRoomInfo> m_rooms;
};

#endif // ROOMS_WINDOW_H
