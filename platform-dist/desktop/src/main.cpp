#include "mainwindow.h"
#include "login.h"
#include "platformconnection.h"
#include <QApplication>
#include <QTimer>
#include <functional>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("PracaInz"));
    QCoreApplication::setApplicationName(QStringLiteral("KubernetesManager"));
    if (!initializePlatformConnection()) return 1;
    // Keep the process alive between closing the main window and showing login.
    app.setQuitOnLastWindowClosed(false);

    std::function<void()> showLogin;
    showLogin = [&]() {
        LogIn login;
        if (login.exec() != QDialog::Accepted ||
            login.accessToken().isEmpty() || login.refreshToken().isEmpty()) {
            app.quit();
            return;
        }
        auto *window = new MainWindow(login.accessToken(), login.refreshToken());
        window->setAttribute(Qt::WA_DeleteOnClose);
        QObject::connect(window, &MainWindow::sessionClosed, &app,
                         [&](bool returnToLogin) {
            if (returnToLogin)
                QTimer::singleShot(0, &app, showLogin);
            else
                app.quit();
        }, Qt::QueuedConnection);
        window->show();
    };
    QTimer::singleShot(0, &app, showLogin);
    return app.exec();
}
