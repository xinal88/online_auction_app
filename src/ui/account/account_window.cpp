#include "account_window.h"
#include "ui_account_window.h"
#include "../common/custom_dialog.h"
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

AccountWindow::AccountWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::AccountWindow)
{
    ui->setupUi(this);
    setupConnections();
}

AccountWindow::~AccountWindow()
{
    delete ui;
}

void AccountWindow::setupConnections()
{
    // Balance actions
    connect(ui->depositButton, &QPushButton::clicked, this, &AccountWindow::onDepositClicked);
    connect(ui->redeemButton, &QPushButton::clicked, this, &AccountWindow::onRedeemClicked);
    
    // Edit actions
    connect(ui->editProfileButton, &QPushButton::clicked, this, &AccountWindow::onEditProfileClicked);
    connect(ui->editBankButton, &QPushButton::clicked, this, &AccountWindow::onEditBankClicked);
    
    // View history
    connect(ui->viewHistoryButton, &QPushButton::clicked, this, &AccountWindow::onViewHistoryClicked);
    
    // Navigation
    connect(ui->homeButton, &QPushButton::clicked, this, &AccountWindow::onHomeButtonClicked);
    connect(ui->roomsButton, &QPushButton::clicked, this, &AccountWindow::onRoomsButtonClicked);
    connect(ui->accountButton, &QPushButton::clicked, this, &AccountWindow::onAccountButtonClicked);
}

void AccountWindow::setAccountInfo(const AccountInfo &info)
{
    m_accountInfo = info;
    
    ui->usernameValueLabel->setText(info.username);
    ui->emailValueLabel->setText(info.email);
    ui->balanceLabel->setText(QString("$ %1").arg(info.balance, 0, 'f', 0));
    ui->bankNameValueLabel->setText(info.bankName);
    ui->accountNumberValueLabel->setText(info.accountNumber);
}

void AccountWindow::updateBalance(double newBalance)
{
    m_accountInfo.balance = newBalance;
    ui->balanceLabel->setText(QString("$ %1").arg(newBalance, 0, 'f', 0));
}

void AccountWindow::resetNavigation()
{
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(true);
}

void AccountWindow::onHomeButtonClicked()
{
    ui->homeButton->setChecked(true);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(false);
    emit navigateToHome();
}

void AccountWindow::onRoomsButtonClicked()
{
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(true);
    ui->accountButton->setChecked(false);
    emit navigateToRooms();
}

void AccountWindow::onAccountButtonClicked()
{
    // Already on account page, do nothing
    ui->homeButton->setChecked(false);
    ui->roomsButton->setChecked(false);
    ui->accountButton->setChecked(true);
}

void AccountWindow::onDepositClicked()
{
    showDepositDialog();
}

void AccountWindow::onRedeemClicked()
{
    showRedeemDialog();
}

void AccountWindow::onViewHistoryClicked()
{
    emit viewHistoryRequested();
}

void AccountWindow::onEditProfileClicked()
{
    showEditProfileDialog();
}

void AccountWindow::onEditBankClicked()
{
    showEditBankDialog();
}

void AccountWindow::showDepositDialog()
{
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Deposit Funds");
    dialog->setModal(true);
    dialog->setFixedWidth(500);
    dialog->setStyleSheet(
        "QDialog { "
        "  background-color: #ffffff; "
        "  border: 1px solid #e0e0e0; "
        "}"
        "QLabel { "
        "  color: #000000; "
        "  font-size: 14px; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLabel#titleLabel { "
        "  font-size: 24px; "
        "  font-weight: 600; "
        "}"
        "QLineEdit { "
        "  background-color: #ffffff; "
        "  border: 1px solid #e0e0e0; "
        "  border-radius: 4px; "
        "  padding: 12px; "
        "  font-size: 15px; "
        "  color: #000000; "
        "}"
        "QLineEdit:focus { "
        "  border: 2px solid #000000; "
        "  padding: 11px; "
        "}"
        "QPushButton { "
        "  padding: 12px 24px; "
        "  font-size: 15px; "
        "  font-weight: 600; "
        "  border-radius: 4px; "
        "}"
        "QPushButton#depositBtn { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  border: none; "
        "}"
        "QPushButton#depositBtn:hover { "
        "  background-color: #2c2c2c; "
        "}"
        "QPushButton#cancelBtn { "
        "  background-color: #ffffff; "
        "  color: #000000; "
        "  border: 1px solid #e0e0e0; "
        "}"
        "QPushButton#cancelBtn:hover { "
        "  background-color: #f5f5f5; "
        "}"
    );
    
    QVBoxLayout *mainLayout = new QVBoxLayout(dialog);
    mainLayout->setSpacing(24);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    
    QLabel *titleLabel = new QLabel("Deposit Funds");
    titleLabel->setObjectName("titleLabel");
    mainLayout->addWidget(titleLabel);
    
    QLabel *amountLabel = new QLabel("Amount");
    mainLayout->addWidget(amountLabel);
    
    QLineEdit *amountInput = new QLineEdit();
    amountInput->setPlaceholderText("Enter amount");
    mainLayout->addWidget(amountInput);
    
    mainLayout->addSpacing(16);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);
    
    QPushButton *cancelBtn = new QPushButton("Cancel");
    cancelBtn->setObjectName("cancelBtn");
    cancelBtn->setCursor(Qt::PointingHandCursor);
    connect(cancelBtn, &QPushButton::clicked, dialog, &QDialog::reject);
    buttonLayout->addWidget(cancelBtn);
    
    QPushButton *depositBtn = new QPushButton("Deposit");
    depositBtn->setObjectName("depositBtn");
    depositBtn->setCursor(Qt::PointingHandCursor);
    connect(depositBtn, &QPushButton::clicked, [this, dialog, amountInput]() {
        QString amountText = amountInput->text();
        if (amountText.isEmpty()) {
            CustomDialog::showWarning(dialog, "Invalid Amount", "Please enter an amount.");
            return;
        }
        
        bool ok;
        double amount = amountText.toDouble(&ok);
        if (!ok || amount <= 0) {
            CustomDialog::showWarning(dialog, "Invalid Amount", "Please enter a valid positive amount.");
            return;
        }
        
        // Confirm deposit
        if (CustomDialog::showConfirm(dialog, "Confirm Deposit", 
            QString("Deposit $%1 to your account?").arg(amount, 0, 'f', 2))) {
            dialog->accept();
            emit depositRequested(amount);
            
            // Update balance display
            m_accountInfo.balance += amount;
            ui->balanceLabel->setText(QString("$ %1").arg(m_accountInfo.balance, 0, 'f', 0));
            
            CustomDialog::showSuccess(this, "Deposit Successful", 
                QString("$%1 has been added to your account.").arg(amount, 0, 'f', 2));
        }
    });
    buttonLayout->addWidget(depositBtn);
    
    mainLayout->addLayout(buttonLayout);
    
    dialog->exec();
    delete dialog;
}

void AccountWindow::showRedeemDialog()
{
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Redeem Funds");
    dialog->setModal(true);
    dialog->setFixedWidth(500);
    dialog->setStyleSheet(
        "QDialog { "
        "  background-color: #ffffff; "
        "  border: 1px solid #e0e0e0; "
        "}"
        "QLabel { "
        "  color: #000000; "
        "  font-size: 14px; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
        "QLabel#titleLabel { "
        "  font-size: 24px; "
        "  font-weight: 600; "
        "}"
        "QWidget#balanceCard { "
        "  background-color: #f9f9f9; "
        "  border: 1px solid #e0e0e0; "
        "  border-radius: 4px; "
        "  padding: 16px; "
        "}"
        "QLineEdit { "
        "  background-color: #ffffff; "
        "  border: 1px solid #e0e0e0; "
        "  border-radius: 4px; "
        "  padding: 12px; "
        "  font-size: 15px; "
        "  color: #000000; "
        "}"
        "QLineEdit:focus { "
        "  border: 2px solid #000000; "
        "  padding: 11px; "
        "}"
        "QPushButton { "
        "  padding: 12px 24px; "
        "  font-size: 15px; "
        "  font-weight: 600; "
        "  border-radius: 4px; "
        "}"
        "QPushButton#redeemBtn { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  border: none; "
        "}"
        "QPushButton#redeemBtn:hover { "
        "  background-color: #2c2c2c; "
        "}"
        "QPushButton#cancelBtn { "
        "  background-color: #ffffff; "
        "  color: #000000; "
        "  border: 1px solid #e0e0e0; "
        "}"
        "QPushButton#cancelBtn:hover { "
        "  background-color: #f5f5f5; "
        "}"
    );
    
    QVBoxLayout *mainLayout = new QVBoxLayout(dialog);
    mainLayout->setSpacing(24);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    
    QLabel *titleLabel = new QLabel("Redeem Funds");
    titleLabel->setObjectName("titleLabel");
    mainLayout->addWidget(titleLabel);
    
    // Available balance card
    QWidget *balanceCard = new QWidget();
    balanceCard->setObjectName("balanceCard");
    QVBoxLayout *balanceLayout = new QVBoxLayout(balanceCard);
    balanceLayout->setContentsMargins(16, 16, 16, 16);
    
    QLabel *balanceTitle = new QLabel("Available Balance");
    balanceTitle->setStyleSheet("font-size: 13px; color: #666666;");
    balanceLayout->addWidget(balanceTitle);
    
    QLabel *balanceAmount = new QLabel(QString("$%1").arg(m_accountInfo.balance, 0, 'f', 0));
    balanceAmount->setStyleSheet("font-size: 20px; font-weight: 600; color: #000000;");
    balanceLayout->addWidget(balanceAmount);
    
    mainLayout->addWidget(balanceCard);
    
    QLabel *amountLabel = new QLabel("Amount");
    mainLayout->addWidget(amountLabel);
    
    QLineEdit *amountInput = new QLineEdit();
    amountInput->setPlaceholderText("Enter amount");
    mainLayout->addWidget(amountInput);
    
    mainLayout->addSpacing(16);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);
    
    QPushButton *cancelBtn = new QPushButton("Cancel");
    cancelBtn->setObjectName("cancelBtn");
    cancelBtn->setCursor(Qt::PointingHandCursor);
    connect(cancelBtn, &QPushButton::clicked, dialog, &QDialog::reject);
    buttonLayout->addWidget(cancelBtn);
    
    QPushButton *redeemBtn = new QPushButton("Redeem");
    redeemBtn->setObjectName("redeemBtn");
    redeemBtn->setCursor(Qt::PointingHandCursor);
    connect(redeemBtn, &QPushButton::clicked, [this, dialog, amountInput]() {
        QString amountText = amountInput->text();
        if (amountText.isEmpty()) {
            CustomDialog::showWarning(dialog, "Invalid Amount", "Please enter an amount.");
            return;
        }
        
        bool ok;
        double amount = amountText.toDouble(&ok);
        if (!ok || amount <= 0) {
            CustomDialog::showWarning(dialog, "Invalid Amount", "Please enter a valid positive amount.");
            return;
        }
        
        if (amount > m_accountInfo.balance) {
            CustomDialog::showWarning(dialog, "Insufficient Balance", 
                QString("You only have $%1 available.").arg(m_accountInfo.balance, 0, 'f', 2));
            return;
        }
        
        // Confirm redeem
        if (CustomDialog::showConfirm(dialog, "Confirm Redeem", 
            QString("Redeem $%1 from your account?").arg(amount, 0, 'f', 2))) {
            dialog->accept();
            emit redeemRequested(amount);
            
            // Update balance display
            m_accountInfo.balance -= amount;
            ui->balanceLabel->setText(QString("$ %1").arg(m_accountInfo.balance, 0, 'f', 0));
            
            CustomDialog::showSuccess(this, "Redeem Successful", 
                QString("$%1 has been redeemed from your account.").arg(amount, 0, 'f', 2));
        }
    });
    buttonLayout->addWidget(redeemBtn);
    
    mainLayout->addLayout(buttonLayout);
    
    dialog->exec();
    delete dialog;
}

void AccountWindow::showEditProfileDialog()
{
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Edit Profile");
    dialog->setModal(true);
    dialog->setFixedWidth(500);
    dialog->setStyleSheet(
        "QDialog { background-color: #ffffff; border: 1px solid #e0e0e0; }"
        "QLabel { color: #000000; font-size: 14px; font-family: 'Segoe UI', Arial, sans-serif; }"
        "QLabel#titleLabel { font-size: 24px; font-weight: 600; }"
        "QLineEdit { background-color: #ffffff; border: 1px solid #e0e0e0; border-radius: 4px; padding: 12px; font-size: 15px; color: #000000; }"
        "QLineEdit:focus { border: 2px solid #000000; padding: 11px; }"
        "QPushButton { padding: 12px 24px; font-size: 15px; font-weight: 600; border-radius: 4px; }"
        "QPushButton#saveBtn { background-color: #000000; color: #ffffff; border: none; }"
        "QPushButton#saveBtn:hover { background-color: #2c2c2c; }"
        "QPushButton#cancelBtn { background-color: #ffffff; color: #000000; border: 1px solid #e0e0e0; }"
        "QPushButton#cancelBtn:hover { background-color: #f5f5f5; }"
    );
    
    QVBoxLayout *mainLayout = new QVBoxLayout(dialog);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    
    QLabel *titleLabel = new QLabel("Edit Profile Information");
    titleLabel->setObjectName("titleLabel");
    mainLayout->addWidget(titleLabel);
    
    QLabel *usernameLabel = new QLabel("Username");
    mainLayout->addWidget(usernameLabel);
    
    QLineEdit *usernameInput = new QLineEdit();
    usernameInput->setText(m_accountInfo.username);
    mainLayout->addWidget(usernameInput);
    
    QLabel *emailLabel = new QLabel("Email");
    mainLayout->addWidget(emailLabel);
    
    QLineEdit *emailInput = new QLineEdit();
    emailInput->setText(m_accountInfo.email);
    mainLayout->addWidget(emailInput);
    
    mainLayout->addSpacing(16);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);
    
    QPushButton *cancelBtn = new QPushButton("Cancel");
    cancelBtn->setObjectName("cancelBtn");
    cancelBtn->setCursor(Qt::PointingHandCursor);
    connect(cancelBtn, &QPushButton::clicked, dialog, &QDialog::reject);
    buttonLayout->addWidget(cancelBtn);
    
    QPushButton *saveBtn = new QPushButton("Save");
    saveBtn->setObjectName("saveBtn");
    saveBtn->setCursor(Qt::PointingHandCursor);
    connect(saveBtn, &QPushButton::clicked, [this, dialog, usernameInput, emailInput]() {
        QString username = usernameInput->text().trimmed();
        QString email = emailInput->text().trimmed();
        
        if (username.isEmpty() || email.isEmpty()) {
            CustomDialog::showWarning(dialog, "Invalid Input", "Please fill in all fields.");
            return;
        }
        
        if (CustomDialog::showConfirm(dialog, "Confirm Changes", "Save profile changes?")) {
            dialog->accept();
            emit updateProfileRequested(username, email);
            
            // Update display
            m_accountInfo.username = username;
            m_accountInfo.email = email;
            ui->usernameValueLabel->setText(username);
            ui->emailValueLabel->setText(email);
            
            CustomDialog::showSuccess(this, "Profile Updated", "Your profile has been updated successfully.");
        }
    });
    buttonLayout->addWidget(saveBtn);
    
    mainLayout->addLayout(buttonLayout);
    
    dialog->exec();
    delete dialog;
}

void AccountWindow::showEditBankDialog()
{
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("Edit Banking Information");
    dialog->setModal(true);
    dialog->setFixedWidth(500);
    dialog->setStyleSheet(
        "QDialog { background-color: #ffffff; border: 1px solid #e0e0e0; }"
        "QLabel { color: #000000; font-size: 14px; font-family: 'Segoe UI', Arial, sans-serif; }"
        "QLabel#titleLabel { font-size: 24px; font-weight: 600; }"
        "QLineEdit { background-color: #ffffff; border: 1px solid #e0e0e0; border-radius: 4px; padding: 12px; font-size: 15px; color: #000000; }"
        "QLineEdit:focus { border: 2px solid #000000; padding: 11px; }"
        "QPushButton { padding: 12px 24px; font-size: 15px; font-weight: 600; border-radius: 4px; }"
        "QPushButton#saveBtn { background-color: #000000; color: #ffffff; border: none; }"
        "QPushButton#saveBtn:hover { background-color: #2c2c2c; }"
        "QPushButton#cancelBtn { background-color: #ffffff; color: #000000; border: 1px solid #e0e0e0; }"
        "QPushButton#cancelBtn:hover { background-color: #f5f5f5; }"
    );
    
    QVBoxLayout *mainLayout = new QVBoxLayout(dialog);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(32, 32, 32, 32);
    
    QLabel *titleLabel = new QLabel("Edit Banking Information");
    titleLabel->setObjectName("titleLabel");
    mainLayout->addWidget(titleLabel);
    
    QLabel *bankNameLabel = new QLabel("Bank Name");
    mainLayout->addWidget(bankNameLabel);
    
    QLineEdit *bankNameInput = new QLineEdit();
    bankNameInput->setText(m_accountInfo.bankName);
    mainLayout->addWidget(bankNameInput);
    
    QLabel *accountNumberLabel = new QLabel("Account Number");
    mainLayout->addWidget(accountNumberLabel);
    
    QLineEdit *accountNumberInput = new QLineEdit();
    accountNumberInput->setText(m_accountInfo.accountNumber);
    mainLayout->addWidget(accountNumberInput);
    
    mainLayout->addSpacing(16);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);
    
    QPushButton *cancelBtn = new QPushButton("Cancel");
    cancelBtn->setObjectName("cancelBtn");
    cancelBtn->setCursor(Qt::PointingHandCursor);
    connect(cancelBtn, &QPushButton::clicked, dialog, &QDialog::reject);
    buttonLayout->addWidget(cancelBtn);
    
    QPushButton *saveBtn = new QPushButton("Save");
    saveBtn->setObjectName("saveBtn");
    saveBtn->setCursor(Qt::PointingHandCursor);
    connect(saveBtn, &QPushButton::clicked, [this, dialog, bankNameInput, accountNumberInput]() {
        QString bankName = bankNameInput->text().trimmed();
        QString accountNumber = accountNumberInput->text().trimmed();
        
        if (bankName.isEmpty() || accountNumber.isEmpty()) {
            CustomDialog::showWarning(dialog, "Invalid Input", "Please fill in all fields.");
            return;
        }
        
        if (CustomDialog::showConfirm(dialog, "Confirm Changes", "Save banking information changes?")) {
            dialog->accept();
            emit updateBankRequested(bankName, accountNumber);
            
            // Update display
            m_accountInfo.bankName = bankName;
            m_accountInfo.accountNumber = accountNumber;
            ui->bankNameValueLabel->setText(bankName);
            ui->accountNumberValueLabel->setText(accountNumber);
            
            CustomDialog::showSuccess(this, "Banking Info Updated", "Your banking information has been updated successfully.");
        }
    });
    buttonLayout->addWidget(saveBtn);
    
    mainLayout->addLayout(buttonLayout);
    
    dialog->exec();
    delete dialog;
}
