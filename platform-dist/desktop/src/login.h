#pragma once

#include <QDialog>
#include <QUrl>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class LogIn;
}
QT_END_NAMESPACE

class QNetworkAccessManager;
class QLabel;
class QTimer;
class QNetworkReply;

class LogIn : public QDialog
{
    Q_OBJECT

public:
    explicit LogIn(QWidget *parent = nullptr);
    ~LogIn();

    QString accessToken() const;
    QString refreshToken() const;
    QString loggedUser() const;

signals:
    void loginSuccessful();

private slots:
    void checkApiConnection();
    void on_Blogin_clicked();

private:
    Ui::LogIn *ui;

    QNetworkAccessManager *networkManager = nullptr;
    QTimer *connectionTimer = nullptr;
    QLabel *connectionStatusLabel = nullptr;

    QUrl apiBaseUrl;

    bool apiConnected = false;
    bool connectionRequestPending = false;
    bool loginRequestPending = false;

    QString m_accessToken;
    QString m_refreshToken;
    QString m_loggedUser;

    void setConnectionStatus(
        bool connected,
        const QString &message
        );

    void performLogin(
        const QString &username,
        const QString &password
        );
};