#ifndef DEPOSITPAGE_H
#define DEPOSITPAGE_H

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
class DepositPage;
}

class DepositPage : public QWidget
{
    Q_OBJECT

public:
    explicit DepositPage(QWidget *parent = nullptr);
    ~DepositPage();
    void setAccountId(int);
    int getAccountId();

public slots:
    void setAccountIdSlot(int);
    void hadleSubmit(QString);

private:
    Ui::DepositPage *ui;
    int accountId;

    QNetworkAccessManager *manager;

signals:
    void requestSetAccountId(int);
    void requestShowDashhboard();
};

#endif // DEPOSITPAGE_H
