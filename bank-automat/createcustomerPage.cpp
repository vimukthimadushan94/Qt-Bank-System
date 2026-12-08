#include "createcustomerPage.h"
#include "ui_createcustomerPage.h"
#include "environment.h"

CreateCustomerPage::CreateCustomerPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CreateCustomerPage)
{
    ui->setupUi(this);
    connect(ui->submitBtn,&QPushButton::clicked,this,&CreateCustomerPage::onSubmitClicked);
    connect(ui->cancelBtn,&QPushButton::clicked,this,&CreateCustomerPage::navigateToRegisterDashboardPage);
}

CreateCustomerPage::~CreateCustomerPage()
{
    delete ui;
}

void CreateCustomerPage::createCustomer(QString firstName,
                                          QString lastName,
                                          QString address)
{
    qDebug()<<firstName<<lastName<<address;
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);

    QUrl url(Environment::GetBaseUrl()+"/customers");
    QNetworkRequest request(url);

    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");


    QJsonObject json;
    json["first_name"] = firstName;
    json["last_name"] = lastName;
    json["address"] = address;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager->post(request, data);

    connect(reply, &QNetworkReply::finished, this, [reply, this]() {
        if (reply->error() == QNetworkReply::NoError) {
            qDebug() << "Success:" << reply->readAll();
            QMessageBox::information(
                this, "Success",
                "Created customer successfully",
                QMessageBox::Ok
                );

            ui->first_name->clear();
            ui->last_name->clear();
            ui->address->clear();

            emit navigateToRegisterDashboardPage();
        } else {
            qDebug() << "Error:" << reply->errorString();
            QMessageBox::warning(
                this, "Warning",
                "Please fill all the details",
                QMessageBox::Ok
                );
        }
        reply->deleteLater();
    });

}

void CreateCustomerPage::onSubmitClicked()
{
    QString firstName = ui->first_name->text();
    QString lastName = ui->last_name->text();
    QString address = ui->address->text();

    createCustomer(firstName, lastName, address);
}
