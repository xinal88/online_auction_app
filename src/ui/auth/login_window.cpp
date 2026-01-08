#include "login_window.h"
#include "ui_login_window.h"
#include "../common/custom_dialog.h"

LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
    setupConnections();
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

void LoginWindow::setupConnections()
{
    connect(ui->signInButton, &QPushButton::clicked, this, &LoginWindow::onSignInClicked);
    connect(ui->signUpLabel, &QLabel::linkActivated, this, &LoginWindow::onSignUpLinkClicked);
}

void LoginWindow::onSignInClicked()
{
    if (!validateInput()) {
        return;
    }
    
    QString email = ui->emailLineEdit->text();
    QString password = ui->passwordLineEdit->text();
    
    emit loginRequested(email, password);
}

void LoginWindow::onSignUpLinkClicked()
{
    emit signUpRequested();
}

bool LoginWindow::validateInput()
{
    if (ui->emailLineEdit->text().isEmpty()) {
        CustomDialog::showWarning(this, "Validation Error", "Please enter your email.");
        return false;
    }
    
    if (ui->passwordLineEdit->text().isEmpty()) {
        CustomDialog::showWarning(this, "Validation Error", "Please enter your password.");
        return false;
    }
    
    return true;
}
