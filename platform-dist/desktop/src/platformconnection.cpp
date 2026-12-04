#include "platformconnection.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QHostAddress>
#include <QAbstractSocket>
#include <QSslCertificate>
#include <QSslCertificateExtension>
#include <QSslConfiguration>
#include <QSslSocket>
#include <QCryptographicHash>
#include <QSaveFile>
#include <QStandardPaths>
#include <QVariant>
#include <QNetworkProxy>
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wincrypt.h>
#endif

namespace {
QUrl base;
QSslConfiguration tls;
const QString caName = QStringLiteral("Kubernetes Local Root CA");
QString fingerprint(const QSslCertificate &c) {
    return QString::fromLatin1(QCryptographicHash::hash(c.toDer(), QCryptographicHash::Sha256).toHex());
}
QUrl endpoint(const QSslCertificate &c) {
    const auto now = QDateTime::currentDateTimeUtc();
    if (c.isNull() || !c.isSelfSigned() || c.isBlacklisted() || c.effectiveDate() > now || c.expiryDate() <= now ||
        c.subjectInfo(QSslCertificate::CommonName) != QStringList{caName}) return {};
    bool isCA = false;
    for (const auto &ext : c.extensions())
        if (ext.oid() == QStringLiteral("2.5.29.19")) isCA = ext.value().toMap().value(QStringLiteral("ca")).toBool();
    if (!isCA) return {};
    const auto ips = c.subjectAlternativeNames().values(QSsl::IpAddressEntry);
    QUrl u;
    u.setScheme(QStringLiteral("https"));
    u.setPath(QStringLiteral("/"));
    if (ips.isEmpty()) {
        // Pre-upgrade CA: legacy fixed DNS name still works if LAN DNS exists.
        u.setHost(QStringLiteral("api.twoja-domena.local"));
    } else {
        QHostAddress ip;
        if (ips.size() != 1 || !ip.setAddress(ips.first()) || ip.protocol() != QAbstractSocket::IPv4Protocol || ip.isNull() || ip.isMulticast() || ip.isLoopback()) return {};
        u.setHost(ip.toString());
    }
    return u;
}
QSslCertificate readFile(const QString &path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly) || f.size() <= 0 || f.size() > 1024*1024) return {};
    const auto data=f.readAll();
    if (data.contains("PRIVATE KEY")) return {};
    auto certs=QSslCertificate::fromData(data, QSsl::Pem);
    if (certs.isEmpty()) certs=QSslCertificate::fromData(data, QSsl::Der);
    if (certs.size()!=1 || endpoint(certs.first()).isEmpty()) return {};
    return certs.first();
}
void addUnique(QList<QSslCertificate> &list, const QSslCertificate &c) {
    if (!endpoint(c).isEmpty() && !list.contains(c)) list.append(c);
}
QList<QSslCertificate> userRoots() {
    QList<QSslCertificate> certs;
#ifdef Q_OS_WIN
    HCERTSTORE store = CertOpenStore(CERT_STORE_PROV_SYSTEM_W, 0, 0,
        CERT_SYSTEM_STORE_CURRENT_USER | CERT_STORE_READONLY_FLAG | CERT_STORE_OPEN_EXISTING_FLAG, L"ROOT");
    if (store) {
        PCCERT_CONTEXT ctx=nullptr;
        while ((ctx=CertEnumCertificatesInStore(store,ctx))!=nullptr) {
            QSslCertificate c(QByteArray(reinterpret_cast<const char*>(ctx->pbCertEncoded), int(ctx->cbCertEncoded)), QSsl::Der);
            addUnique(certs,c);
        }
        CertCloseStore(store,0);
    }
#endif
    return certs;
}
QString savedFile() {
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)+QStringLiteral("/ca.crt");
}
QString description(const QSslCertificate &c) {
    return endpoint(c).toString()+QStringLiteral(" | SHA-256: ")+fingerprint(c);
}
}
QUrl platformApiBaseUrl() { return base; }
void configurePlatformRequest(QNetworkRequest &request) {
    request.setSslConfiguration(tls);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,QNetworkRequest::ManualRedirectPolicy);
}
bool initializePlatformConnection() {
    if (!QSslSocket::supportsSsl()) {
        QMessageBox::critical(nullptr,QObject::tr("TLS"),QObject::tr("Qt TLS backend is unavailable. Reinstall the complete Qt payload.")); return false;
    }
    QList<QSslCertificate> certs=userRoots();
    const bool chooseNew = QCoreApplication::arguments().contains(QStringLiteral("--choose-certificate"));
    const QString dir=QCoreApplication::applicationDirPath();
    for (const auto &path : QStringList{dir+"/ca.crt",dir+"/ca.cer",dir+"/ca.pem",dir+"/site/ca.crt",dir+"/site/ca.cer",savedFile()})
        addUnique(certs,readFile(path));
    QSslCertificate chosen;
    if (!chooseNew && certs.size()==1) chosen=certs.first();
    if (!chooseNew && certs.size()>1) {
        QStringList entries;
        for (const auto &c:certs) entries<<description(c);
        entries<<QObject::tr("Choose another certificate file...");
        bool ok=false;
        const auto value=QInputDialog::getItem(nullptr,QObject::tr("Platform certificate"),QObject::tr("Select the platform CA (compare SHA-256 with the installer):"),entries,0,false,&ok);
        if (!ok) return false;
        const int i=entries.indexOf(value);
        if (i>=0 && i<certs.size()) chosen=certs.at(i);
    }
    if (chosen.isNull()) {
        const auto path=QFileDialog::getOpenFileName(nullptr,QObject::tr("Choose public platform CA"),{},QObject::tr("Certificates (*.crt *.cer *.pem *.der);;All files (*)"));
        if (path.isEmpty()) return false;
        chosen=readFile(path);
        if (chosen.isNull()) {
            QMessageBox::critical(nullptr,QObject::tr("Platform certificate"),QObject::tr("Invalid, expired or unsupported platform root CA. Select the public CA exported by install.sh, not the server certificate or private key.")); return false;
        }
        if (QMessageBox::question(nullptr,QObject::tr("Trust platform CA"),QObject::tr("Confirm this CA came from your administrator.\n%1").arg(description(chosen)),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes) return false;
        const auto pathSaved=savedFile();
        QDir().mkpath(QFileInfo(pathSaved).absolutePath());
        QSaveFile out(pathSaved);
        if (!out.open(QIODevice::WriteOnly) || out.write(chosen.toPem())!=chosen.toPem().size() || !out.commit()) {
            QMessageBox::warning(nullptr,QObject::tr("Platform certificate"),QObject::tr("Certificate could not be saved. You can still use it for this session."));
        }
    }
    base=endpoint(chosen);
    tls=QSslConfiguration::defaultConfiguration();
    tls.setCaCertificates({chosen});
    tls.setPeerVerifyMode(QSslSocket::VerifyPeer);
    tls.setProtocol(QSsl::TlsV1_2OrLater);
    QSslConfiguration::setDefaultConfiguration(tls);
    // This is a private LAN management API, not an Internet proxy destination.
    QNetworkProxy::setApplicationProxy(QNetworkProxy(QNetworkProxy::NoProxy));
    return true;
}
