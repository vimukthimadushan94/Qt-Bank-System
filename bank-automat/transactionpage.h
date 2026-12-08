#ifndef TRANSACTIONPAGE_H
#define TRANSACTIONPAGE_H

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
class TransactionPage;
}

class TransactionPage : public QWidget
{
    Q_OBJECT

public:
    explicit TransactionPage(QWidget *parent = nullptr);
    ~TransactionPage();
    int getAccountId();
    void setAccountId(int);

public slots:
    void setAccountIdSlot(int);
    void prepareTable();

private:
    Ui::TransactionPage *ui;
    int accountId;

    QNetworkAccessManager *manager;

signals:
    void requestShowDashboard();
};

#endif // TRANSACTIONPAGE_H
