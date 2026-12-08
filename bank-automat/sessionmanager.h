#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include <QObject>
#include <QDebug>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include <QTimer>
#include <QSettings>

class SessionManager : public QObject
{
    Q_OBJECT
public:
    explicit SessionManager(QObject *parent = nullptr);

    void setToken(const QString &token);
    QString getToken();
    void validateToken();
    QString cardNumber;
    QString cardType;
    QString loginStatus;

public slots:
    void handleLoginRequest(QString);
    void handleLogOut();

    void startAppTimer();
    void startLoginTimer();
    void stopAppTimer();
    void stopLoginTimer();

signals:
    void sessionValid();
    void sessionInvalid();
    void showMultiCardDashboard();
    void showAccountDashboard(QString);
    void loggedOut();
    void showHomePage();

private:
    QString accessToken;
    QNetworkAccessManager *manager;
    QTimer *idleTimer;
    QTimer *loginTimer;

};

#endif // SESSIONMANAGER_H
