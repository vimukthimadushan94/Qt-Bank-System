#include "depositpage.h"
#include "ui_depositpage.h"
#include "environment.h"

DepositPage::DepositPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DepositPage)
{
    ui->setupUi(this);
    manager = new QNetworkAccessManager(this);
    connect(this,&DepositPage::requestSetAccountId,this,&DepositPage::setAccountIdSlot);
    connect(ui->numberPadWidget,&NumberPad::submitPressed,this,&DepositPage::hadleSubmit);
}

DepositPage::~DepositPage()
{
    delete ui;
}

void DepositPage::setAccountId(int accId)
{
    accountId=accId;
}

int DepositPage::getAccountId()
{
    return accountId;
}

void DepositPage::setAccountIdSlot(int accId)
{
    qDebug()<<"seting account id in diposit:"<<accId;
    setAccountId(accId);
}

void DepositPage::hadleSubmit(QString value)
{
    qDebug() << "amount:" << value << "accountId:" << getAccountId();

    QSettings settings("uni_project", "bank_atm");
    QString accessToken = settings.value("access_token").toString();

    QUrl url(Environment::GetBaseUrl()+"/transaction/deposit/" + QString::number(accountId));
    QNetworkRequest request(url);

    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");
    request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());

    QJsonObject json;
    json["amount"] = value;
    json["description"] = ui->message->text();

    QNetworkReply *reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, [this, reply]() {

        QByteArray response_data = reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_obj = json_doc.object();

        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();

            QString errorMsg = json_obj["message"].toString();
            if (errorMsg.isEmpty()) {
                errorMsg = "Server connection failed.";
            }

            QMessageBox::critical(this, "Error", errorMsg, QMessageBox::Ok);
            reply->deleteLater();
            return;
        }

        QString status = json_obj["status"].toString();

        if (status == "success") {
            QString newBalance = json_obj["new_balance"].toString();

            QMessageBox::information(
                this,
                "Success",
                "Deposit successful!\nNew Balance: " + newBalance,
                QMessageBox::Ok
                );
            emit requestShowDashhboard();
            ui->message->clear();
        }
        else {
            QString errorType = json_obj["error"].toString();

            QMessageBox::warning(this, "Warning", errorType, QMessageBox::Ok);
        }

        reply->deleteLater();
    });
}
