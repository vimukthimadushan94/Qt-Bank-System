#ifndef CREATEACCOUNT_H
#define CREATEACCOUNT_H
#include "createcustomerPage.h"
#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include "environment.h"

namespace Ui {
class CreateAccount;
}

class CreateAccount : public QWidget
{
    Q_OBJECT

public:
    explicit CreateAccount(QWidget *parent = nullptr);
    ~CreateAccount();

    void populateComboBox(QJsonObject);

public slots:
    void prepareCustomerListComboBox();
    void createAccountSlot();

private:
    Ui::CreateAccount *ui;

    CreateCustomerPage *createCustomerPage;
    QNetworkAccessManager *manager;

signals:
    void navigateToRegisterDashboard();
};

#endif // CREATEACCOUNT_H
