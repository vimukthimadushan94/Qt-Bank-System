#include "registerdashboard.h"
#include "ui_registerdashboard.h"

RegisterDashboard::RegisterDashboard(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RegisterDashboard)
{
    ui->setupUi(this);
    connect(ui->registerBtn,&QPushButton::clicked,this,&RegisterDashboard::requestOpenCustomerRegisterPage);
    connect(ui->createAcountBtn,&QPushButton::clicked,this,&RegisterDashboard::requestOpenAccountPage);
    connect(ui->createCardBtn,&QPushButton::clicked,this,&RegisterDashboard::requestOpenCardCreatePage);
    connect(ui->homeBtn,&QPushButton::clicked,this,&RegisterDashboard::requestShowHome);
}

RegisterDashboard::~RegisterDashboard()
{
    delete ui;
}
