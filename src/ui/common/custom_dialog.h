#ifndef CUSTOM_DIALOG_H
#define CUSTOM_DIALOG_H

#include <QDialog>
#include <QString>

class CustomDialog : public QDialog
{
    Q_OBJECT

public:
    enum DialogType {
        Success,
        Error,
        Warning,
        Info
    };

    explicit CustomDialog(QWidget *parent = nullptr);
    
    static void showSuccess(QWidget *parent, const QString &title, const QString &message);
    static void showError(QWidget *parent, const QString &title, const QString &message);
    static void showWarning(QWidget *parent, const QString &title, const QString &message);
    static void showInfo(QWidget *parent, const QString &title, const QString &message);
    static bool showConfirm(QWidget *parent, const QString &title, const QString &message);

private:
    static void show(QWidget *parent, DialogType type, const QString &title, const QString &message);
};

#endif // CUSTOM_DIALOG_H
