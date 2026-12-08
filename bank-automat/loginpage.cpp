#include "loginpage.h"
#include "numberpad.h"
#include "ui_loginpage.h"
#include "environment.h"

LoginPage::LoginPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginPage)
{
    ui->setupUi(this);
    noOfAttemps=0;
    manager=new QNetworkAccessManager(this);

    ui->numberPadWidget->setAsPassword(true);

    connect(ui->numberPadWidget,&NumberPad::submitPressed,this,&LoginPage::hadleLogin);
    connect(this,&LoginPage::resetNumberOfAttemps,this,[=](){
        qDebug()<<"resetting noOfattemps..";
        noOfAttemps = 0;
    });
}

LoginPage::~LoginPage()
{
    delete ui;
}

void LoginPage::hadleLogin(QString value)
{

    noOfAttemps++;
    if(noOfAttemps>3){
        QString url=Environment::GetBaseUrl()+"/cards/deactivate-card";
        QNetworkRequest request(url);
        request.setRawHeader("Content-Type", "application/json");
        request.setRawHeader("Accept", "application/json");

        QJsonObject json;

        json["card_number"] = currentCardNumber;

        QJsonDocument doc(json);
        QByteArray data = doc.toJson(QJsonDocument::Compact);

        qDebug() << "Sending JSON:" << data;

        QNetworkReply *reply = manager->post(request, data);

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
                QMessageBox::warning(
                    this, "Warning",
                    "You have entered wrong pin more than 3 times! card has been blocked",
                    QMessageBox::Ok
                    );
                emit requestLogout();
            }else{
                QMessageBox::warning(
                    this, "Warning",
                    "Card validation error!",
                    QMessageBox::Ok
                );
            }

        });

    }else{
        qDebug()<<"handle loggin function"<<value<<"----"<<noOfAttemps<<" and card NUm: "<<currentCardNumber;
        QString url=Environment::GetBaseUrl()+"/login";
        QNetworkRequest request(url);
        request.setRawHeader("Content-Type", "application/json");
        request.setRawHeader("Accept", "application/json");

        QJsonObject json;

        json["card_number"] = currentCardNumber;
        json["pin"] = value;

        QJsonDocument doc(json);
        QByteArray data = doc.toJson(QJsonDocument::Compact);

        qDebug() << "Sending JSON:" << data;

        QNetworkReply *reply = manager->post(request, data);

        connect(reply, &QNetworkReply::finished, [this, reply](){

            if (reply->error() != QNetworkReply::NoError) {
                qWarning() << "Network error:" << reply->errorString();
                reply->deleteLater();
                QMessageBox::warning(
                    this, "Warning",
                    "Please enter correct pin.",
                    QMessageBox::Ok
                    );
                return;
            }

            QByteArray response_data=reply->readAll();
            QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
            QJsonObject json_obj = json_doc.object();

            if(json_obj["status"]=="success"){
                qDebug()<<"Token :"<<json_obj["token"];
                emit resetNumberOfAttemps();
                emit requestShowDashboard(json_obj["token"].toString());
            }else{

                QMessageBox::warning(
                    this, "Warning",
                    "Card validation error!",
                    QMessageBox::Ok
                    );
            }

        });
    }



}

void LoginPage::setCurrentCardNumber(QString cardNo)
{
    currentCardNumber=cardNo;
}

void LoginPage::handleCardNumber(QByteArray cardNumber)
{
    qDebug()<<"reader..."<<cardNumber;
    QString url=Environment::GetBaseUrl()+"/cards/check-card-validity";
    QNetworkRequest request(url);
    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");

    QJsonObject json;

    QString cleanCard = QString::fromUtf8(cardNumber);
    cleanCard = cleanCard.trimmed();
    cleanCard.remove(QRegularExpression("[^0-9]"));
    qDebug() << "Clean card:" << cleanCard;
    json["card_number"] = cleanCard;
    currentCardNumber = cleanCard;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson(QJsonDocument::Compact);

    qDebug() << "Sending JSON:" << data;

    QNetworkReply *reply = manager->post(request, data);

    connect(reply, &QNetworkReply::finished, [this, reply,cleanCard](){

        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            QMessageBox::warning(
                this, "Warning",
                "Please read valid card!",
                QMessageBox::Ok
                );
            return;
        }

        QByteArray response_data=reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_obj = json_doc.object();

        if(json_obj["valid"]==true){
            QJsonObject card_obj = json_obj["card"].toObject();
            if (card_obj["is_active"].toInt() == 1) {
                emit requestShowLogin(cleanCard);
            } else {
                QMessageBox::warning(
                    this,
                    "Inactive",
                    "This card has been deactivated.",
                    QMessageBox::Ok
                );
            }

        }else{
            QMessageBox::warning(
                this, "Warning",
                "Card validation error!",
                QMessageBox::Ok
                );
        }

    });

}
