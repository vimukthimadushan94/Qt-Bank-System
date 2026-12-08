#include "dashboard.h"
#include "ui_dashboard.h"
#include "environment.h"

Dashboard::Dashboard(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Dashboard)
{
    ui->setupUi(this);
    manager = new QNetworkAccessManager(this);

    connect(ui->transferBtn,&QPushButton::clicked,this,&Dashboard::requestOpenTransferPage);
    connect(this,&Dashboard::reqestSetType,this,[=](QString type){
        ui->accountType->setText(type);
        setType(type);
    });

    connect(this,&Dashboard::requestGetAccountInfo,this,&Dashboard::showAccountInfo);
    connect(this,&Dashboard::requestSetAccountId,this,[=](int accId){
        emit setAccountId(accId);
    });
    connect(ui->withdrawBtn,&QPushButton::clicked,this,&Dashboard::showWidrawPage);
    connect(ui->depositBtn,&QPushButton::clicked,this,[=](){
        emit requestShowDepositPage();
    });

    connect(ui->transactionBtn,&QPushButton::clicked,this,&Dashboard::requestShowTransactionPage);
}

Dashboard::~Dashboard()
{
    delete ui;
}

void Dashboard::setType(QString type)
{
    accountType=type;
}

QString Dashboard::getAccountType()
{
    return accountType;
}

void Dashboard::setAccounId(int accountId)
{
    accountId = accountId;
}

int Dashboard::getAccountId()
{
    return accountId;
}

void Dashboard::showAccountInfo()
{
    qDebug()<<"fetching account info";
    QSettings settings("uni_project", "bank_atm");
    QString accessToken = settings.value("access_token").toString();
    QUrl url(Environment::GetBaseUrl()+"/accounts/get-own-account/"+accountType);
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
            QJsonArray accountArray = json_obj["account"].toArray();

            if (!accountArray.isEmpty()) {
                QJsonObject accountObj = accountArray[0].toObject();

                QString firstName = accountObj["first_name"].toString();
                QString lastName = accountObj["last_name"].toString();
                QString address = accountObj["address"].toString();
                QString balance = accountObj["balance"].toString();
                QString creditLimit = accountObj["credit_limit"].toString();
                int accountId = accountObj["account_id"].toInt();
                QString accountType = accountObj["account_type"].toString();

                emit setAccountId(accountId);

                QString accountInfoText = accountObj["account_type"].toString()+" account";
                QString accountHndlerInfo = "Owner Name: "+firstName+" "+lastName;
                qDebug()<<"accountImfo: "<<accountInfoText;
                qDebug()<<"accountHandler"<<accountHndlerInfo;
                ui->accountType->setText(accountInfoText);
                ui->balanceLbl->setText("Balance: € "+balance);
                ui->accountHolder->setText(accountHndlerInfo);
                ui->accountIdLbl->setText("Account ID: "+QString::number(accountId));
                if(accountType=="credit"){
                    ui->creditLimitAmount->setText("Credit Limit: "+creditLimit);
                }else{
                    ui->creditLimitAmount->setText("");
                }


            }else{
                QMessageBox::warning(
                    this, "Warning",
                    "Your card doesnt have connected accounts!",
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

void Dashboard::showWidrawPage()
{
    qDebug()<<"Acount ID: "<<getAccountId();
    emit requestShowWidrawPage(accountId);
}

void Dashboard::setAccountId(int accId)
{
    accountId = accId;
}

QString Dashboard::getType()
{
    return accountType;
}
