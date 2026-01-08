#include "custom_dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QGraphicsDropShadowEffect>

CustomDialog::CustomDialog(QWidget *parent)
    : QDialog(parent)
{
}

void CustomDialog::showSuccess(QWidget *parent, const QString &title, const QString &message)
{
    show(parent, Success, title, message);
}

void CustomDialog::showError(QWidget *parent, const QString &title, const QString &message)
{
    show(parent, Error, title, message);
}

void CustomDialog::showWarning(QWidget *parent, const QString &title, const QString &message)
{
    show(parent, Warning, title, message);
}

void CustomDialog::showInfo(QWidget *parent, const QString &title, const QString &message)
{
    show(parent, Info, title, message);
}

bool CustomDialog::showConfirm(QWidget *parent, const QString &title, const QString &message)
{
    QDialog *dialog = new QDialog(parent);
    dialog->setModal(true);
    dialog->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    dialog->setAttribute(Qt::WA_TranslucentBackground);
    
    // Main container with shadow
    QWidget *container = new QWidget(dialog);
    container->setStyleSheet(
        "QWidget { "
        "  background-color: #ffffff; "
        "  border-radius: 12px; "
        "}"
    );
    
    // Add shadow effect
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(30);
    shadow->setXOffset(0);
    shadow->setYOffset(4);
    shadow->setColor(QColor(0, 0, 0, 40));
    container->setGraphicsEffect(shadow);
    
    QVBoxLayout *containerLayout = new QVBoxLayout(container);
    containerLayout->setSpacing(24);
    containerLayout->setContentsMargins(40, 40, 40, 40);
    
    // Icon
    QLabel *iconLabel = new QLabel();
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setFixedSize(80, 80);
    iconLabel->setStyleSheet("background-color: #ff9800; color: #ffffff; border-radius: 40px; font-size: 48px; font-weight: bold;");
    iconLabel->setText("?");
    containerLayout->addWidget(iconLabel, 0, Qt::AlignCenter);
    
    // Title
    QLabel *titleLabel = new QLabel(title);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "QLabel { "
        "  color: #000000; "
        "  font-size: 24px; "
        "  font-weight: 600; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
    );
    titleLabel->setWordWrap(true);
    containerLayout->addWidget(titleLabel);
    
    // Message
    QLabel *messageLabel = new QLabel(message);
    messageLabel->setAlignment(Qt::AlignCenter);
    messageLabel->setStyleSheet(
        "QLabel { "
        "  color: #424242; "
        "  font-size: 15px; "
        "  font-weight: 400; "
        "  line-height: 1.6; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
    );
    messageLabel->setWordWrap(true);
    messageLabel->setMaximumWidth(400);
    containerLayout->addWidget(messageLabel);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(16);
    
    QPushButton *noButton = new QPushButton("No");
    noButton->setStyleSheet(
        "QPushButton { "
        "  background-color: #f5f5f5; "
        "  color: #000000; "
        "  border: 1px solid #e0e0e0; "
        "  border-radius: 6px; "
        "  padding: 14px 32px; "
        "  font-size: 15px; "
        "  font-weight: 600; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "  min-width: 100px; "
        "}"
        "QPushButton:hover { "
        "  background-color: #eeeeee; "
        "  border-color: #bdbdbd; "
        "}"
    );
    noButton->setCursor(Qt::PointingHandCursor);
    connect(noButton, &QPushButton::clicked, dialog, &QDialog::reject);
    
    QPushButton *yesButton = new QPushButton("Yes");
    yesButton->setStyleSheet(
        "QPushButton { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  border: none; "
        "  border-radius: 6px; "
        "  padding: 14px 32px; "
        "  font-size: 15px; "
        "  font-weight: 600; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "  min-width: 100px; "
        "}"
        "QPushButton:hover { "
        "  background-color: #2c2c2c; "
        "}"
        "QPushButton:pressed { "
        "  background-color: #1a1a1a; "
        "}"
    );
    yesButton->setCursor(Qt::PointingHandCursor);
    connect(yesButton, &QPushButton::clicked, dialog, &QDialog::accept);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(noButton);
    buttonLayout->addWidget(yesButton);
    buttonLayout->addStretch();
    containerLayout->addLayout(buttonLayout);
    
    // Set container as dialog content
    QVBoxLayout *dialogLayout = new QVBoxLayout(dialog);
    dialogLayout->setContentsMargins(20, 20, 20, 20);
    dialogLayout->addWidget(container);
    
    dialog->setMinimumWidth(480);
    dialog->adjustSize();
    
    bool result = (dialog->exec() == QDialog::Accepted);
    delete dialog;
    return result;
}

void CustomDialog::show(QWidget *parent, DialogType type, const QString &title, const QString &message)
{
    QDialog *dialog = new QDialog(parent);
    dialog->setModal(true);
    dialog->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    dialog->setAttribute(Qt::WA_TranslucentBackground);
    
    // Main container with shadow
    QWidget *container = new QWidget(dialog);
    container->setStyleSheet(
        "QWidget { "
        "  background-color: #ffffff; "
        "  border-radius: 12px; "
        "}"
    );
    
    // Add shadow effect
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(30);
    shadow->setXOffset(0);
    shadow->setYOffset(4);
    shadow->setColor(QColor(0, 0, 0, 40));
    container->setGraphicsEffect(shadow);
    
    QVBoxLayout *containerLayout = new QVBoxLayout(container);
    containerLayout->setSpacing(24);
    containerLayout->setContentsMargins(40, 40, 40, 40);
    
    // Icon based on type
    QLabel *iconLabel = new QLabel();
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setFixedSize(80, 80);
    
    QString iconStyle;
    QString iconText;
    
    switch (type) {
        case Success:
            iconStyle = "background-color: #4CAF50; color: #ffffff; border-radius: 40px; font-size: 48px; font-weight: bold;";
            iconText = "✓";
            break;
        case Error:
            iconStyle = "background-color: #f44336; color: #ffffff; border-radius: 40px; font-size: 48px; font-weight: bold;";
            iconText = "✕";
            break;
        case Warning:
            iconStyle = "background-color: #ff9800; color: #ffffff; border-radius: 40px; font-size: 48px; font-weight: bold;";
            iconText = "!";
            break;
        case Info:
            iconStyle = "background-color: #2196F3; color: #ffffff; border-radius: 40px; font-size: 48px; font-weight: bold;";
            iconText = "i";
            break;
    }
    
    iconLabel->setStyleSheet(iconStyle);
    iconLabel->setText(iconText);
    containerLayout->addWidget(iconLabel, 0, Qt::AlignCenter);
    
    // Title
    QLabel *titleLabel = new QLabel(title);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "QLabel { "
        "  color: #000000; "
        "  font-size: 24px; "
        "  font-weight: 600; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
    );
    titleLabel->setWordWrap(true);
    containerLayout->addWidget(titleLabel);
    
    // Message
    QLabel *messageLabel = new QLabel(message);
    messageLabel->setAlignment(Qt::AlignCenter);
    messageLabel->setStyleSheet(
        "QLabel { "
        "  color: #424242; "
        "  font-size: 15px; "
        "  font-weight: 400; "
        "  line-height: 1.6; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "}"
    );
    messageLabel->setWordWrap(true);
    messageLabel->setMaximumWidth(400);
    containerLayout->addWidget(messageLabel);
    
    // OK Button
    QPushButton *okButton = new QPushButton("OK");
    okButton->setStyleSheet(
        "QPushButton { "
        "  background-color: #000000; "
        "  color: #ffffff; "
        "  border: none; "
        "  border-radius: 6px; "
        "  padding: 14px 48px; "
        "  font-size: 15px; "
        "  font-weight: 600; "
        "  font-family: 'Segoe UI', Arial, sans-serif; "
        "  min-width: 120px; "
        "}"
        "QPushButton:hover { "
        "  background-color: #2c2c2c; "
        "}"
        "QPushButton:pressed { "
        "  background-color: #1a1a1a; "
        "}"
    );
    okButton->setCursor(Qt::PointingHandCursor);
    connect(okButton, &QPushButton::clicked, dialog, &QDialog::accept);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(okButton);
    buttonLayout->addStretch();
    containerLayout->addLayout(buttonLayout);
    
    // Set container as dialog content
    QVBoxLayout *dialogLayout = new QVBoxLayout(dialog);
    dialogLayout->setContentsMargins(20, 20, 20, 20);
    dialogLayout->addWidget(container);
    
    dialog->setMinimumWidth(480);
    dialog->adjustSize();
    
    dialog->exec();
    delete dialog;
}
