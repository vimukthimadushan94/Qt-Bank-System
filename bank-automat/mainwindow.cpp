#include "mainwindow.h"
#include "card.h"
#include "./ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    sessionManager = new SessionManager(this);
    card = new Card(this);
    homePage = new HomePage(this);
    loginPage = new LoginPage(this);
    pReader = new Reader(this);
    dashboard = new Dashboard(this);
    multiCardDashPage= new MultiCardDashboardPage(this);
    createCustomerAccountPage = new CreateCustomerPage(this);
    createAccountPage = new CreateAccount(this);
    registerDashboard = new RegisterDashboard(this);
    createCardPage = new CreateCardPage(this);
    transferPage = new TransferPage(this);
    withdrawPage = new WithdrawPage(this);
    depositPage = new DepositPage(this);
    transactionPage = new TransactionPage(this);
    filter = new ActivityFilter(sessionManager);

    qApp->installEventFilter(filter);

    pReader->readInfo();


    if(sessionManager->getToken().isEmpty()){
        ui->logoutBtn->hide();
    }

    connect(pReader,&Reader::sendData,loginPage,&LoginPage::handleCardNumber);
    qDebug()<<"Aukesiko portti "<<pReader->open();

    connect(loginPage, &LoginPage::requestShowLogin, this, [=](QString cardNum) {
        qDebug()<<"card number in lambda"<<cardNum;
        sessionManager->startLoginTimer();
        sessionManager->loginStatus="ON_LOGIN_PAGE";
        card->setCardNumber(cardNum);
        ui->stackedWidget->setCurrentWidget(loginPage);
    });

    //semulate card reading by button...can remove later.
    connect(homePage, &HomePage::handleLoginBtnWithoutCard, this, [=](QString cardNum) {
        qDebug()<<"card number sending by button"<<cardNum;
        loginPage->setCurrentCardNumber(cardNum);
        ui->stackedWidget->setCurrentWidget(loginPage);
    });

    connect(homePage, &HomePage::handleRegisterBtn, this, [=]() {
        emit registerDashboard->requestShowRegisterDashboard();
    });

    connect(registerDashboard,&RegisterDashboard::requestShowHome,this,[=](){
        ui->stackedWidget->setCurrentWidget(homePage);
    });

    connect(registerDashboard,&RegisterDashboard::requestOpenCustomerRegisterPage,this,[=](){
        ui->stackedWidget->setCurrentWidget(createCustomerAccountPage);
    });

    connect(registerDashboard,&RegisterDashboard::requestOpenAccountPage,this,[=](){
        emit createAccountPage->prepareCustomerListComboBox();
        ui->stackedWidget->setCurrentWidget(createAccountPage);
    });

    connect(registerDashboard,&RegisterDashboard::requestShowRegisterDashboard,this,[=](){
        ui->stackedWidget->setCurrentWidget(registerDashboard);
    });

    connect(registerDashboard,&RegisterDashboard::requestOpenCardCreatePage,this,[=](){
        emit createCardPage->prepareCustomerListComboBox();
        ui->stackedWidget->setCurrentWidget(createCardPage);
    });

    connect(createCustomerAccountPage,&CreateCustomerPage::navigateToRegisterDashboardPage,this,[=](){
        ui->stackedWidget->setCurrentWidget(registerDashboard);
    });

    connect(createAccountPage,&CreateAccount::navigateToRegisterDashboard,this,[=](){
        ui->stackedWidget->setCurrentWidget(registerDashboard);
    });

    connect(createCardPage,&CreateCardPage::requestOpenRegisterDashboard,this,[=](){
        ui->stackedWidget->setCurrentWidget(registerDashboard);
    });

    connect(loginPage,&LoginPage::requestShowDashboard,sessionManager,&SessionManager::handleLoginRequest);

    connect(loginPage,&LoginPage::requestLogout,[=](){
        loginPage->resetNumberOfAttemps();
        ui->stackedWidget->setCurrentWidget(homePage);
    });

    connect(sessionManager, &SessionManager::showMultiCardDashboard, this, [=]() {
        ui->logoutBtn->show();
        ui->stackedWidget->setCurrentWidget(multiCardDashPage);
    });
    connect(sessionManager, &SessionManager::showAccountDashboard, this, [=](QString type) {
        emit dashboard->reqestSetType(type);
        emit dashboard->requestGetAccountInfo();
        ui->logoutBtn->show();
        ui->stackedWidget->setCurrentWidget(dashboard);
    });

    connect(ui->logoutBtn, &QPushButton::clicked,this, [=](){
        sessionManager->handleLogOut();
    });

    connect(sessionManager, &SessionManager::loggedOut,this, [=]() {
        qDebug() << "After token" << sessionManager->getToken();
        ui->logoutBtn->hide();
        ui->stackedWidget->setCurrentWidget(homePage);
    });

    connect(sessionManager, &SessionManager::showHomePage,this, [=]() {
        qDebug() << "show home after login page";
        ui->stackedWidget->setCurrentWidget(homePage);
    });

    connect(dashboard,&Dashboard::requestOpenTransferPage,[=](){
        emit transferPage->prepareAccountListComboBox();
        //emit transferPage->setOwnDebitAccountDetails();
        emit transferPage->requestSetAccuontId(dashboard->getAccountId());
        ui->stackedWidget->setCurrentWidget(transferPage);
    });

    connect(transferPage,&TransferPage::requestShowDashboard,this,[=](){
        emit dashboard->reqestSetType(dashboard->getAccountType());
        emit dashboard->requestGetAccountInfo();
        ui->stackedWidget->setCurrentWidget(dashboard);
    });

    connect(multiCardDashPage,&MultiCardDashboardPage::requestShowAccountDashboard,this,[=](QString type){
        emit dashboard->reqestSetType(type);
        emit dashboard->requestGetAccountInfo();
        ui->stackedWidget->setCurrentWidget(dashboard);
    });

    connect(dashboard,&Dashboard::requestShowWidrawPage,this,[=](int accountId){
        emit withdrawPage->requestSetAccuontId(accountId);
        ui->stackedWidget->setCurrentWidget(withdrawPage);
    });

    connect(withdrawPage,&WithdrawPage::requestShowDashhboard,this,[=](){
        emit dashboard->reqestSetType(dashboard->getAccountType());
        emit dashboard->requestGetAccountInfo();
        ui->stackedWidget->setCurrentWidget(dashboard);
    });

    connect(dashboard,&Dashboard::requestShowDepositPage,this,[=](){
        qDebug()<<"accountId: "<<dashboard->getAccountId();
        emit depositPage->requestSetAccountId(dashboard->getAccountId());
        ui->stackedWidget->setCurrentWidget(depositPage);
    });

    connect(depositPage,&DepositPage::requestShowDashhboard,this,[=](){
        emit dashboard->reqestSetType(dashboard->getAccountType());
        emit dashboard->requestGetAccountInfo();
        ui->stackedWidget->setCurrentWidget(dashboard);
    });

    connect(dashboard,&Dashboard::requestShowTransactionPage,this,[=](){
        emit transactionPage->setAccountIdSlot(dashboard->getAccountId());
        emit transactionPage->prepareTable();
        ui->stackedWidget->setCurrentWidget(transactionPage);
    });

    connect(transactionPage,&TransactionPage::requestShowDashboard,[=](){
        emit dashboard->reqestSetType(dashboard->getAccountType());
        emit dashboard->requestGetAccountInfo();
        ui->stackedWidget->setCurrentWidget(dashboard);
    });

    ui->stackedWidget->addWidget(homePage);
    ui->stackedWidget->addWidget(loginPage);
    ui->stackedWidget->addWidget(dashboard);
    ui->stackedWidget->addWidget(multiCardDashPage);
    ui->stackedWidget->addWidget(createCustomerAccountPage);
    ui->stackedWidget->addWidget(createAccountPage);
    ui->stackedWidget->addWidget(registerDashboard);
    ui->stackedWidget->addWidget(createCardPage);
    ui->stackedWidget->addWidget(transferPage);
    ui->stackedWidget->addWidget(withdrawPage);
    ui->stackedWidget->addWidget(depositPage);
    ui->stackedWidget->addWidget(transactionPage);

    ui->stackedWidget->setCurrentWidget(homePage);

}

MainWindow::~MainWindow()
{
    delete ui;
}


