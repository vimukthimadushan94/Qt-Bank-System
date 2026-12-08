#include "createcardpage.h"
#include "ui_createcardpage.h"
#include "environment.h"

CreateCardPage::CreateCardPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CreateCardPage)
{
    ui->setupUi(this);
    ui->pin_code->setEchoMode(QLineEdit::Password);
    manager = new QNetworkAccessManager(this);
    connect(ui->cancleBtn,&QPushButton::clicked,this,&CreateCardPage::requestOpenRegisterDashboard);
    connect(ui->submitBtn,&QPushButton::clicked,this,&CreateCardPage::handleSubmitBtn);
}

CreateCardPage::~CreateCardPage()
{
    delete ui;
}

void CreateCardPage::populateComboBox(QJsonObject data)
{
    ui->customerListCombo->clear();

    QJsonArray customerArray = data["customers"].toArray();
    ui->customerListCombo->addItem("Select Customer", 0);
    for (const QJsonValue &value : customerArray) {
        QJsonObject customer = value.toObject();

        QString firstName = customer["first_name"].toString();
        QString lastName = customer["last_name"].toString();
        int customerId = customer["customer_id"].toInt();

        QString fullName = firstName + " " + lastName;
        qDebug()<<"Full Name:"<<fullName<<"Idd: "<<customerId;
        ui->customerListCombo->addItem(fullName, customerId);
    }
}

void CreateCardPage::prepareCustomerListComboBox()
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

void CreateCardPage::handleSubmitBtn()
{
    qDebug()<<"submitting";
    int customerId = ui->customerListCombo->currentData().toInt();
    QString accountType = ui->accountType->currentText();
    QString cardNumber = ui->card_number->text();
    int creditLimit = ui->credit_limit->text().toInt();
    QString pinCode = ui->pin_code->text();

    if (customerId < 1 ) {
        QMessageBox::warning(
            this, "Warning",
            "Select valid customer form list",
            QMessageBox::Ok
            );
        return;
    }

    qDebug() << "Selected Customer ID:" << customerId<<"Type: "<<accountType<<"cardNumber: "<<cardNumber<<"creditLimit: "<<creditLimit<<"pinCode"<<pinCode;
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);

    QUrl url(Environment::GetBaseUrl()+"/cards");
    QNetworkRequest request(url);

    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");


    QJsonObject json;
    json["customer_id"] = customerId;
    json["card_number"] = cardNumber;
    json["card_type"] = accountType;
    json["account_type"] = accountType;
    json["credit_limit"] = creditLimit;
    json["pin_hash"] = pinCode;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager->post(request, data);

    connect(reply, &QNetworkReply::finished, this, [reply, this]() {
        if (reply->error() == QNetworkReply::NoError) {
            qDebug() << "Success:" << reply->readAll();

            ui->card_number->text().clear();
            ui->credit_limit->text().clear();
            ui->pin_code->text().clear();

            QMessageBox::information(
                this, "Success",
                "Created Card Successfully",
                QMessageBox::Ok
                );

            emit requestOpenRegisterDashboard();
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
