#include "transferpage.h"
#include "ui_transferpage.h"
#include "environment.h"

TransferPage::TransferPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TransferPage)
{
    ui->setupUi(this);
    manager = new QNetworkAccessManager(this);
    ui->numberPadWidget->setAsPassword(false);
    connect(ui->numberPadWidget,&NumberPad::submitPressed,this,&TransferPage::handleTransferSubmit);
    //connect(this,&TransferPage::requestGetOwnDebitAccount,this,&TransferPage::setOwnDebitAccountDetails);
    connect(this,&TransferPage::requestSetAccuontId,this,&TransferPage::setAccountIdSlot);
}

TransferPage::~TransferPage()
{
    delete ui;
}

void TransferPage::populateComboBox(QJsonObject data)
{
    ui->accountList->clear();

    QJsonArray accountsArray = data["accounts"].toArray();
    ui->accountList->addItem("Select Account To Transfer Money", 0);
    for (const QJsonValue &value : accountsArray) {
        QJsonObject account = value.toObject();

        QString firstName = account["first_name"].toString();
        QString lastName = account["last_name"].toString();
        int acountId = account["account_id"].toInt();

        QString fullName = "Account ID-" + QString::number(acountId) + " | " + firstName + " " + lastName;
        ui->accountList->addItem(fullName, acountId);
    }
}

int TransferPage::getAccountId()
{
    return accountId;
}

void TransferPage::setAccountId(int accId)
{
    accountId=accId;
}

void TransferPage::prepareAccountListComboBox()
{
    QSettings settings("uni_project", "bank_atm");
    QString accessToken = settings.value("access_token").toString();
    QUrl url(Environment::GetBaseUrl()+"/accounts/all");
    QNetworkRequest request(url);
    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");
    request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());

    QNetworkReply *reply = manager->get(request);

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
            populateComboBox(json_obj);

        }else{

            QMessageBox::warning(
                this, "Warning",
                "Card validation error!",
                QMessageBox::Ok
                );
        }

    });
}

void TransferPage::handleTransferSubmit(QString amount)
{
    qDebug()<<"transfer submitting"<<amount;
    QSettings settings("uni_project", "bank_atm");
    QString accessToken = settings.value("access_token").toString();
    QString url=Environment::GetBaseUrl()+"/transaction/transfer";
    QNetworkRequest request(url);
    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");
    request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());

    QJsonObject json;
    int toAccountId = ui->accountList->currentData().toInt();
    QString message = ui->message->text();
    double transferAmount = amount.toDouble();

    json["from_account_id"] = accountId;
    json["to_account_id"] = toAccountId;
    json["amount"] = transferAmount;
    json["description"] = message;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson(QJsonDocument::Compact);

    qDebug() << "Sending JSON:" << data;

    QNetworkReply *reply = manager->post(request, data);

    connect(reply, &QNetworkReply::finished, [this, reply](){

        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();

            QByteArray errorData = reply->readAll();
            qDebug() << "Server response:" << errorData;

            QString errorMessage = "Something went wrong";

            QJsonDocument errDoc = QJsonDocument::fromJson(errorData);
            if (errDoc.isObject()) {
                QJsonObject errObj = errDoc.object();
                if (errObj.contains("error")) {
                    errorMessage = errObj["error"].toString();
                }
            }

            QMessageBox::warning(
                this,
                "Error",
                errorMessage,
                QMessageBox::Ok
                );

            reply->deleteLater();
            return;
        }

        QByteArray response_data=reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_obj = json_doc.object();

        if(json_obj["status"]=="success"){
            QMessageBox::information(
                this, "Success",
                "Transfer successfull",
                QMessageBox::Ok
                );
            emit requestShowDashboard();
            ui->message->clear();
        }else{
            QMessageBox::warning(
                this, "Warning",
                "Transfer Error!",
                QMessageBox::Ok
                );
        }

    });
}

void TransferPage::setAccountIdSlot(int accId)
{
    setAccountId(accId);
}
