#ifndef ACCOUNT_WINDOW_H
#define ACCOUNT_WINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class AccountWindow; }
QT_END_NAMESPACE

struct AccountInfo {
    QString username;
    QString email;
    double balance;
    QString bankName;
    QString accountNumber;
};

class AccountWindow : public QMainWindow
{
    Q_OBJECT

public:
    AccountWindow(QWidget *parent = nullptr);
    ~AccountWindow();
    
    void setAccountInfo(const AccountInfo &info);
    void updateBalance(double newBalance);
    void resetNavigation();  // Reset navigation to Account active

signals:
    void depositRequested(double amount);
    void redeemRequested(double amount);
    void viewHistoryRequested();
    void navigateToHome();
    void navigateToRooms();
    void updateProfileRequested(const QString &username, const QString &email);
    void updateBankRequested(const QString &bankName, const QString &accountNumber);

private slots:
    void onDepositClicked();
    void onRedeemClicked();
    void onViewHistoryClicked();
    void onEditProfileClicked();
    void onEditBankClicked();
    void onHomeButtonClicked();
    void onRoomsButtonClicked();
    void onAccountButtonClicked();

private:
    Ui::AccountWindow *ui;
    void setupConnections();
    void showDepositDialog();
    void showRedeemDialog();
    void showEditProfileDialog();
    void showEditBankDialog();
    
    AccountInfo m_accountInfo;
};

#endif // ACCOUNT_WINDOW_H
