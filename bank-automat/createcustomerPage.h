#ifndef CREATECUSTOMERPAGE_H
#define CREATECUSTOMERPAGE_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QMessageBox>

namespace Ui {
class CreateCustomerPage;
}

class CreateCustomerPage : public QWidget
{
    Q_OBJECT

public:
    explicit CreateCustomerPage(QWidget *parent = nullptr);
    ~CreateCustomerPage();
    void createCustomer(QString, QString, QString);

public slots:
    void onSubmitClicked();

private:
    Ui::CreateCustomerPage *ui;

signals:
    void navigateToRegisterDashboardPage();

};

#endif // CREATECUSTOMERPAGE_H
