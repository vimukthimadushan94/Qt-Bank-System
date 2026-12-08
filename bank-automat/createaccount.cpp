#include "createaccount.h"
#include "ui_createaccount.h"

CreateAccount::CreateAccount(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CreateAccount)
{
    ui->setupUi(this);
    manager = new QNetworkAccessManager(this);
    connect(ui->submitBtn,&QPushButton::clicked,this,&CreateAccount::createAccountSlot);
    connect(ui->cancelBtn,&QPushButton::clicked,this,&CreateAccount::navigateToRegisterDashboard);
}

CreateAccount::~CreateAccount()
{
    delete ui;
}

void CreateAccount::populateComboBox(QJsonObject data)
{
    ui->customerList->clear();

    QJsonArray customerArray = data["customers"].toArray();
    ui->customerList->addItem("Select Customer", 0);
    for (const QJsonValue &value : customerArray) {
        QJsonObject customer = value.toObject();

        QString firstName = customer["first_name"].toString();
        QString lastName = customer["last_name"].toString();
        int customerId = customer["customer_id"].toInt();

        QString fullName = firstName + " " + lastName;
        qDebug()<<"Full Name:"<<fullName<<"Idd: "<<customerId;
        ui->customerList->addItem(fullName, customerId);
    }
}

void CreateAccount::prepareCustomerListComboBox()
{
    qDebug()<<"loading customer data";
    QUrl url(Environment::GetBaseUrl()+"/customers");
    QNetworkRequest request(url);
    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");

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
            qDebug()<<"ddddddd";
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

void CreateAccount::createAccountSlot()
{
    int customerId = ui->customerList->currentData().toInt();
    QString accountType = ui->accountType->currentText();

    if (customerId < 1 ) {
        QMessageBox::warning(
            this, "Warning",
            "Select valid customer form list",
            QMessageBox::Ok
            );
        return;
    }

    qDebug() << "Selected Customer ID:" << customerId<<"Type: "<<accountType;
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);

    QUrl url("http://localhost:3000/accounts");
    QNetworkRequest request(url);

    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");


    QJsonObject json;
    json["customer_id"] = customerId;
    json["account_type"] = accountType;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager->post(request, data);

    connect(reply, &QNetworkReply::finished, this, [reply, this]() {
        if (reply->error() == QNetworkReply::NoError) {
            qDebug() << "Success:" << reply->readAll();
            QMessageBox::information(
                this, "Success",
                "Created Account Successfully",
                QMessageBox::Ok
                );
            emit navigateToRegisterDashboard();
        } else {
            qDebug() << "Error:" << reply->readAll();
            QMessageBox::warning(
                this, "Warning",
                "This user have account already",
                QMessageBox::Ok
                );
        }
        reply->deleteLater();
    });
}
