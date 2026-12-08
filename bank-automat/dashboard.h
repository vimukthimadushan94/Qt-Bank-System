#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include <QSettings>

namespace Ui {
class Dashboard;
}

class Dashboard : public QWidget
{
    Q_OBJECT

public:
    explicit Dashboard(QWidget *parent = nullptr);
    ~Dashboard();
    void setType(QString);
    QString getAccountType();
    void setAccounId(int);
    int getAccountId();

public slots:
    void showAccountInfo();
    void showWidrawPage();
    void setAccountId(int);

private:
    Ui::Dashboard *ui;
    QString accountType;
    QString getType();
    int accountId;

    QNetworkAccessManager *manager;

signals:
    void requestOpenTransferPage();
    void reqestSetType(QString);
    void requestGetAccountInfo();
    void requestShowWidrawPage(int);
    void requestSetAccountId(int);
    void requestShowDepositPage();
    void requestShowTransactionPage();
};

#endif // DASHBOARD_H
