#include "withdrawpage.h"
#include "ui_withdrawpage.h"
#include "environment.h"

WithdrawPage::WithdrawPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WithdrawPage)
{
    ui->setupUi(this);
    manager = new QNetworkAccessManager(this);
    connect(this,&WithdrawPage::requestSetAccuontId,this,&WithdrawPage::setAccountIdSlot);
    connect(ui->numberPadWidget,&NumberPad::submitPressed,this,&WithdrawPage::hadleSubmit);
}

WithdrawPage::~WithdrawPage()
{
    delete ui;
}

void WithdrawPage::setAccountId(int accId)
{
    accountId = accId;
}

void WithdrawPage::setAccountIdSlot(int accId)
{
    qDebug()<<"settting account id in withraw"<<accId;
    setAccountId(accId);
}

void WithdrawPage::hadleSubmit(QString value)
{
    qDebug() << "amount:" << value << "accountId:" << accountId;

    QSettings settings("uni_project", "bank_atm");
    QString accessToken = settings.value("access_token").toString();

    QUrl url(Environment::GetBaseUrl()+"/transaction/withdraw/" + QString::number(accountId));
    QNetworkRequest request(url);

    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");
    request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());

    QJsonObject json;
    json["amount"] = value;
    json["description"] = "withdraw";

    QNetworkReply *reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, [this, reply]() {

        QByteArray response_data = reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_obj = json_doc.object();

        QString status = json_obj["status"].toString();

        if (status == "success") {
            QString newBalance = json_obj["new_balance"].toString();

            QMessageBox::information(
                this,
                "Success",
                "Withdrawal successful!\nNew Balance: " + newBalance,
                QMessageBox::Ok
                );
            emit requestShowDashhboard();
        }
        else {
            QString errorType = json_obj["type"].toString();
            QString message=json_obj["error"].toString();
            qDebug()<<"error type:"<<message;

            QMessageBox::warning(this, "Warning", message, QMessageBox::Ok);
        }

        reply->deleteLater();
    });
}
