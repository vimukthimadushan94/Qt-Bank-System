#include "multicarddashboardpage.h"
#include "ui_multicarddashboardpage.h"

MultiCardDashboardPage::MultiCardDashboardPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CreditCardDashboardPage)
{
    ui->setupUi(this);
    manager = new QNetworkAccessManager(this);

    connect(ui->debitBtn,&QPushButton::clicked,this,[=](){
        emit requestShowAccountDashboard("debit");
    });

    connect(ui->creditBtn,&QPushButton::clicked,this,[=](){
        emit requestShowAccountDashboard("credit");
    });
}

MultiCardDashboardPage::~MultiCardDashboardPage()
{
    delete ui;
}
