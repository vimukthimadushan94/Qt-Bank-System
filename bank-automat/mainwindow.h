#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "activityfilter.h"
#include "depositpage.h"
#include "loginpage.h"
#include "homepage.h"
#include "reader.h"
#include "card.h"
#include "dashboard.h"
#include "sessionmanager.h"
#include "multicarddashboardpage.h"
#include "createcustomerPage.h"
#include "createaccount.h"
#include "registerdashboard.h"
#include "createcardpage.h"
#include "transactionpage.h"
#include "transferpage.h"
#include "withdrawpage.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;


private:
    Ui::MainWindow *ui;
    SessionManager *sessionManager;
    Reader * pReader;

    HomePage *homePage;
    LoginPage *loginPage;
    Dashboard *dashboard;
    MultiCardDashboardPage *multiCardDashPage;
    Card *card;
    CreateCustomerPage *createCustomerAccountPage;
    CreateAccount *createAccountPage;
    RegisterDashboard *registerDashboard;
    CreateCardPage *createCardPage;
    TransferPage *transferPage;
    WithdrawPage *withdrawPage;
    DepositPage *depositPage;
    TransactionPage *transactionPage;

    ActivityFilter *filter;
};
#endif // MAINWINDOW_H
