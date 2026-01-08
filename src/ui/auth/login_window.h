#ifndef LOGIN_WINDOW_H
#define LOGIN_WINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginWindow; }
QT_END_NAMESPACE

class LoginWindow : public QMainWindow
{
    Q_OBJECT

public:
    LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

signals:
    void loginRequested(const QString &email, const QString &password);
    void signUpRequested();

private slots:
    void onSignInClicked();
    void onSignUpLinkClicked();

private:
    Ui::LoginWindow *ui;
    void setupConnections();
    bool validateInput();
};

#endif // LOGIN_WINDOW_H
