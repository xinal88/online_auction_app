#include "signup_window.h"
#include "ui_signup_window.h"
#include "../common/custom_dialog.h"

SignUpWindow::SignUpWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SignUpWindow)
{
    ui->setupUi(this);
    setupConnections();
}

SignUpWindow::~SignUpWindow()
{
    delete ui;
}

void SignUpWindow::setupConnections()
{
    connect(ui->signUpButton, &QPushButton::clicked, this, &SignUpWindow::onSignUpClicked);
    connect(ui->signInLabel, &QLabel::linkActivated, this, &SignUpWindow::onSignInLinkClicked);
}

void SignUpWindow::onSignUpClicked()
{
    if (!validateInput()) {
        return;
    }
    
    QString email = ui->emailLineEdit->text();
    QString password = ui->passwordLineEdit->text();
    QString bankAccount = ui->bankAccountLineEdit->text();
    QString bankName = ui->bankNameLineEdit->text();
    
    emit signUpRequested(email, password, bankAccount, bankName);
}

void SignUpWindow::onSignInLinkClicked()
{
    emit signInRequested();
}

bool SignUpWindow::validateInput()
{
    if (ui->emailLineEdit->text().isEmpty()) {
        CustomDialog::showWarning(this, "Validation Error", "Please enter your email.");
        return false;
    }
    
    if (ui->passwordLineEdit->text().isEmpty()) {
        CustomDialog::showWarning(this, "Validation Error", "Please create a password.");
        return false;
    }
    
    if (ui->passwordLineEdit->text() != ui->confirmPasswordLineEdit->text()) {
        CustomDialog::showWarning(this, "Validation Error", "Passwords do not match.");
        return false;
    }
    
    if (ui->bankAccountLineEdit->text().isEmpty()) {
        CustomDialog::showWarning(this, "Validation Error", "Please enter your bank account number.");
        return false;
    }
    
    if (ui->bankNameLineEdit->text().isEmpty()) {
        CustomDialog::showWarning(this, "Validation Error", "Please enter your bank name.");
        return false;
    }
    
    return true;
}
