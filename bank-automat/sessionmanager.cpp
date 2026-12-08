#include "sessionmanager.h"
#include "environment.h"

SessionManager::SessionManager(QObject *parent)
    : QObject{parent}
{
    manager=new QNetworkAccessManager(this);
    idleTimer = new QTimer(this);
    loginTimer = new QTimer(this);

    idleTimer->setInterval(30000); // 30 seconds
    idleTimer->setSingleShot(true);

    loginTimer->setInterval(10000); // 10 seconds
    loginTimer->setSingleShot(true);

    connect(idleTimer, &QTimer::timeout,this, &SessionManager::handleLogOut);
    connect(loginTimer, &QTimer::timeout,this, &SessionManager::showHomePage);

}

void SessionManager::setToken(const QString &token)
{
    accessToken = token;
    QSettings settings("uni_project", "bank_atm");
    settings.setValue("access_token", token);
}

QString SessionManager::getToken()
{
    return accessToken;
}

void SessionManager::validateToken()
{
    if (accessToken.isEmpty())
        emit sessionValid();
    else
        emit sessionInvalid();
}

void SessionManager::handleLoginRequest(QString token)
{
    qDebug()<<"session manager login handle"<<token;
    setToken(token);

    QString url=Environment::GetBaseUrl()+"/cards/get-card-info";
    QNetworkRequest request(url);
    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");
    request.setRawHeader("Authorization", "Bearer " + token.toUtf8());

    QJsonObject json;

    QNetworkReply *reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, [this, reply](){

        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            return;
        }

        QByteArray response_data=reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_obj = json_doc.object();

        if(json_obj["status"]=="success"){
            QJsonObject card_obj = json_obj["card"].toObject();
            QString card_number = card_obj["card_number"].toString();
            QString card_type = card_obj["card_type"].toString();
            cardNumber =card_number;
            cardType=card_type;
            qDebug() << "Extracted Card Number:" << card_number <<"and card type"<<card_type;
            loginStatus="LOGGED_IN";
            if(cardType=="multi"){
                emit showMultiCardDashboard();
            }else if(cardType=="debit" || cardType=="credit"){
                emit showAccountDashboard(cardType);
            }else{
                emit sessionInvalid();
            }

        }else{
            qWarning() << "Error in else";
        }

    });
}

void SessionManager::handleLogOut()
{
    qDebug() << "Logging out...";
    loginStatus="LOG_OUT";
    accessToken.clear();
    QSettings settings("uni_project", "bank_atm");
    settings.remove("access_token");
    emit loggedOut();
}



void SessionManager::startAppTimer()
{
    idleTimer->start();
}

void SessionManager::startLoginTimer()
{
    loginTimer->start();
}

void SessionManager::stopAppTimer()
{
    idleTimer->stop();
}

void SessionManager::stopLoginTimer()
{
    loginTimer->stop();
}
