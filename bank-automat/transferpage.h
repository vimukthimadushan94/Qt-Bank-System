#ifndef TRANSFERPAGE_H
#define TRANSFERPAGE_H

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
class TransferPage;
}

class TransferPage : public QWidget
{
    Q_OBJECT

public:
    explicit TransferPage(QWidget *parent = nullptr);
    ~TransferPage();
    void populateComboBox(QJsonObject);
    int getAccountId();
    void setAccountId(int);

public slots:
    void prepareAccountListComboBox();
    void handleTransferSubmit(QString);
    //void setOwnDebitAccountDetails();
    void setAccountIdSlot(int);

signals:
    void requestGetOwnDebitAccount();
    void requestShowDashboard();
    void requestSetAccuontId(int);
private:
    Ui::TransferPage *ui;

    //QJsonObject ownDebitAccount;
    int accountId;
    QNetworkAccessManager *manager;
};

#endif // TRANSFERPAGE_H
