#include "login.h"
#include "ui_login.h"
// #include "mainwindow.h"

#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QTimer>
#include <QLabel>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QSettings>
#include <QLineEdit>
#include <QDebug>
#include <QJsonArray>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QPushButton>

LogIn::LogIn(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LogIn)
{
    ui->setupUi(this);

    // Hasło ma być ukryte.
    ui->PasswordInput->setEchoMode(QLineEdit::Password);

    // Konfiguracja adresu API.
    QSettings settings("PracaInz", "KubernetesManager");

    apiBaseUrl = QUrl(
        settings.value(
                    "api/baseUrl",
                    "https://api.twoja-domena.local/"
                    ).toString()
        );

    if (!apiBaseUrl.path().endsWith('/')) {
        apiBaseUrl.setPath(apiBaseUrl.path() + '/');
    }

    // Jeden manager sieciowy dla całego okna.
    networkManager = new QNetworkAccessManager(this);

    // Informacja o stanie połączenia.
    connectionStatusLabel = new QLabel(this);
    connectionStatusLabel->setGeometry(110, 148, 250, 20);
    connectionStatusLabel->setText("Łączenie z API...");
    connectionStatusLabel->setStyleSheet(
        "color: orange; font-size: 10px;"
        );

    // Automatyczne ponawianie połączenia.
    connectionTimer = new QTimer(this);
    connectionTimer->setInterval(5000);

    connect(connectionTimer, &QTimer::timeout,
            this, &LogIn::checkApiConnection);

    // Do momentu połączenia nie można się logować.
    ui->UsernameInput->setEnabled(false);
    ui->PasswordInput->setEnabled(false);
    ui->Blogin->setEnabled(false);

    // Pierwsza próba połączenia.
    QTimer::singleShot(0, this, &LogIn::checkApiConnection);
}

LogIn::~LogIn()
{
    delete ui;
}

void LogIn::checkApiConnection()
{
    if (connectionRequestPending) {
        return;
    }

    connectionRequestPending = true;

    QUrl healthUrl = apiBaseUrl.resolved(
        QUrl("api/v1/health")
        );

    QNetworkRequest request(healthUrl);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
    request.setHeader(
        QNetworkRequest::ContentTypeHeader,
        "application/json"
        );

    QNetworkReply *reply = networkManager->get(request);

    connect(reply, &QNetworkReply::finished,
            this, [this, reply]() {

                connectionRequestPending = false;

                bool connected = false;
                QString message;

                if (reply->error() == QNetworkReply::NoError) {

                    const QByteArray response = reply->readAll();

                    QJsonParseError parseError;
                    QJsonDocument document =
                        QJsonDocument::fromJson(response, &parseError);

                    if (parseError.error == QJsonParseError::NoError
                        && document.isObject()) {

                        QJsonObject json = document.object();

                        connected =
                            json.value("status").toString() == "ok";

                        if (connected) {
                            message = "Połączono z API";
                        } else {
                            message = "API działa, ale nie jest gotowe";
                        }
                    } else {
                        message = "Nieprawidłowa odpowiedź API";
                    }

                } else {
                    message = "Brak połączenia z API";
                    qDebug() << "API error:" << reply->errorString();
                }

                reply->deleteLater();

                setConnectionStatus(connected, message);
            });
}

void LogIn::setConnectionStatus(
    bool connected,
    const QString &message)
{
    apiConnected = connected;

    connectionStatusLabel->setText(message);

    if (connected) {

        connectionStatusLabel->setStyleSheet(
            "color: green; font-size: 10px;"
            );

        ui->UsernameInput->setEnabled(true);
        ui->PasswordInput->setEnabled(true);
        ui->Blogin->setEnabled(true);

        connectionTimer->stop();

    } else {

        connectionStatusLabel->setStyleSheet(
            "color: red; font-size: 10px;"
            );

        ui->UsernameInput->setEnabled(false);
        ui->PasswordInput->setEnabled(false);
        ui->Blogin->setEnabled(false);

        connectionTimer->start();
    }
}

void LogIn::on_Blogin_clicked()
{
    if (!apiConnected) {
        QMessageBox::warning(
            this,
            "Brak połączenia",
            "Aplikacja nie jest połączona z API."
            );
        return;
    }

    if (loginRequestPending) {
        return;
    }

    QString username = ui->UsernameInput->text().trimmed();
    QString password = ui->PasswordInput->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(
            this,
            "Logowanie",
            "Wprowadź login i hasło."
            );
        return;
    }

    performLogin(username, password);
}

void LogIn::performLogin(
    const QString &username,
    const QString &password)
{
    loginRequestPending = true;
    ui->Blogin->setEnabled(false);

    QUrl loginUrl = apiBaseUrl.resolved(
        QUrl("api/v1/auth/login")
        );

    QNetworkRequest request(loginUrl);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);

    request.setHeader(
        QNetworkRequest::ContentTypeHeader,
        "application/json"
        );

    QJsonObject json;
    json.insert("login", username);
    json.insert("password", password);

    QByteArray requestData =
        QJsonDocument(json).toJson(QJsonDocument::Compact);

    QNetworkReply *reply =
        networkManager->post(request, requestData);

    connect(reply, &QNetworkReply::finished, this, [this, reply]()
    {
        loginRequestPending = false;
        ui->Blogin->setEnabled(apiConnected);

        QByteArray responseData = reply->readAll();

        if (reply->error() != QNetworkReply::NoError) {

            int statusCode =
                reply->attribute(
                         QNetworkRequest::HttpStatusCodeAttribute
                         ).toInt();

            if (statusCode == 401) {
                QMessageBox::warning(
                    this,
                    "Logowanie",
                    "Nieprawidłowy login lub hasło."
                    );
            } else {
                QMessageBox::critical(
                    this,
                    "Błąd logowania",
                    "Nie udało się zalogować.\n"
                        + reply->errorString()
                    );
            }

            reply->deleteLater();
            return;
        }

        QJsonParseError parseError;

        QJsonDocument document =
            QJsonDocument::fromJson(responseData, &parseError);

        if (parseError.error != QJsonParseError::NoError
            || !document.isObject()) {

            QMessageBox::critical(
                this,
                "Błąd API",
                "Serwer zwrócił nieprawidłową odpowiedź."
                );

            reply->deleteLater();
            return;
        }

        QJsonObject json = document.object();

        QString accessToken =
            json.value("accessToken").toString();

        QString refreshToken =
            json.value("refreshToken").toString();

        if (accessToken.isEmpty() || refreshToken.isEmpty()) {

            QMessageBox::critical(
                this,
                "Błąd API",
                "Serwer nie zwrócił wymaganych tokenów."
                );

            reply->deleteLater();
            return;
        }

        m_accessToken = accessToken;
        m_refreshToken = refreshToken;
        m_loggedUser = ui->UsernameInput->text().trimmed();

        ui->PasswordInput->clear();

        reply->deleteLater();

        emit loginSuccessful();

        accept();
    });
}

QString LogIn::accessToken() const
{
    return m_accessToken;
}

QString LogIn::refreshToken() const
{
    return m_refreshToken;
}

QString LogIn::loggedUser() const
{
    return m_loggedUser;
}