#pragma once
#include <QUrl>
#include <QNetworkRequest>
// Selected once at startup, never read from mutable registry URL settings.
bool initializePlatformConnection();
QUrl platformApiBaseUrl();
void configurePlatformRequest(QNetworkRequest &request);
