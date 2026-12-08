#ifndef WITHDRAWPAGE_H
#define WITHDRAWPAGE_H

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
class WithdrawPage;
}

class WithdrawPage : public QWidget
{
    Q_OBJECT

public:
    explicit WithdrawPage(QWidget *parent = nullptr);
    ~WithdrawPage();

    void setAccountId(int);
    int getAccountId();

public slots:
    void setAccountIdSlot(int);
    void hadleSubmit(QString value);

private:
    Ui::WithdrawPage *ui;
    int accountId;

    QNetworkAccessManager *manager;

signals:
    void requestSetAccuontId(int);
    void requestShowDashhboard();
};

#endif // WITHDRAWPAGE_H
