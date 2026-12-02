#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QHash>
#include <QByteArray>
#include <functional>
class QTreeWidget;
class QCloseEvent;
class QNetworkAccessManager;
class QPushButton;
class QLabel;
class QTableWidget;
class QJsonObject;
class QComboBox;
class QLayout;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    MainWindow(const QString &accessToken, QWidget *parent = nullptr);
    MainWindow(const QString &accessToken, const QString &refreshToken, QWidget *parent = nullptr);
    ~MainWindow() override;

    QString accessToken() const;

signals:
    void sessionClosed(bool returnToLogin);

private slots:

    void on_BaddResource_clicked();
    void createClientRequest();
    void scanHelmRequest();
    void browseValuesFile();
    void updateHelmControls();

private:
    Ui::MainWindow *ui;

    struct resourceRow
    {
        QLineEdit *key;
        QLineEdit *value;
    };
    QString m_accessToken;
    QString m_refreshToken;
    bool m_sessionBusy = false;
    bool m_allowClose = false;
    bool m_returnToLogin = false;
    bool m_closeNotified = false;
    void setupSessionMenu();
    bool operationPending() const;
    void setSessionBusy(bool busy);
    void refreshSession();
    void logoutSession(bool returnToLogin);
    void finishSession(bool returnToLogin);
    void closeEvent(QCloseEvent *event) override;
    QNetworkAccessManager *m_network = nullptr;
    QHash<QByteArray, QByteArray> m_requestKeys;
    bool m_creationPending = false;
    QWidget *m_helmPanel = nullptr;
    QLineEdit *m_chartName = nullptr;
    QLineEdit *m_releaseName = nullptr;
    QPushButton *m_scanButton = nullptr;
    QLabel *m_previewStatus = nullptr;
    QTableWidget *m_previewTable = nullptr;
    QByteArray m_previewFingerprint;
    QString m_previewId;
    quint64 m_previewGeneration = 0;
    int m_maxSelectedBackends = 16;
    void setupClientManagement();
    void reloadManagedClients();
    void loadClientResources();
    void cmRequest(const QByteArray &method,const QString &path,const QByteArray &body,std::function<void(const QByteArray&)> done);
    QTreeWidget *m_cmTree=nullptr;
    QLabel *m_cmStatus=nullptr;
    bool m_cmBusy=false;
    void setupResourceCreation();
    void updateResourceControls();
    void refreshClientNamespaces();
    void previewResourceDeployment();
    bool m_namespaceBusy = false;
    bool m_resourceBusy = false;
    QPushButton *m_namespaceRefresh = nullptr;
    void setupAdminManagement();
    void refreshAdmins();
    void updateAdminEditor();
    void adminRequest(const QByteArray &method, const QString &id, const QJsonObject &body);
    void setAdminBusy(bool busy);
    QTableWidget *m_adminTable = nullptr;
    QComboBox *m_adminDelete = nullptr, *m_adminMod = nullptr;
    QLineEdit *m_adminLogin = nullptr, *m_adminPassword = nullptr, *m_adminConfirmation = nullptr;
    QLineEdit *m_modLogin = nullptr, *m_modPassword = nullptr, *m_modConfirmation = nullptr;
    QPushButton *m_adminCreateButton = nullptr, *m_adminDeleteButton = nullptr, *m_adminSaveButton = nullptr, *m_adminRefreshButton = nullptr;
    QString m_currentAdminId;
    bool m_adminBusy = false;
    void setupHelmScan();
    void invalidateHelmPreview();
    void showHelmPreview(const QJsonObject &obj);
    void submitClientRequest(bool scanOnly);

    QList<resourceRow> resourceRows;
    int resourceCount = 0;
    int podCount = 0;
    int deploymentCount = 0;
    QList<QWidget*> resourceContainers;

    void updateResourceGrid();
    void resizeEvent(QResizeEvent *event) override;
    void addFields();
};
#endif // MAINWINDOW_H
