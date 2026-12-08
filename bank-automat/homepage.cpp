#include "homepage.h"
#include "ui_homepage.h"
#include "reader.h"

HomePage::HomePage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::HomePage)
{
    ui->setupUi(this);
    ui->loginWithoutCardBtn->hide();
    //this->setAttribute(Qt::WA_StyledBackground, true);
    connect(ui->loginWithoutCardBtn, &QPushButton::clicked, this, [=]() {
        qDebug()<<"temp card num";
        emit handleLoginBtnWithoutCard("56456666");
    });

    connect(ui->registerBtn, &QPushButton::clicked, this, [=]() {
        qDebug()<<"register button clicked";
        emit handleRegisterBtn();
    });
}

HomePage::~HomePage()
{
    delete ui;
}
