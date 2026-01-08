#ifndef SIGNUP_WINDOW_H
#define SIGNUP_WINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class SignUpWindow; }
QT_END_NAMESPACE

class SignUpWindow : public QMainWindow
{
    Q_OBJECT

public:
    SignUpWindow(QWidget *parent = nullptr);
    ~SignUpWindow();

signals:
    void signUpRequested(const QString &email, const QString &password, 
                        const QString &bankAccount, const QString &bankName);
    void signInRequested();

private slots:
    void onSignUpClicked();
    void onSignInLinkClicked();

private:
    Ui::SignUpWindow *ui;
    void setupConnections();
    bool validateInput();
};

#endif // SIGNUP_WINDOW_H
