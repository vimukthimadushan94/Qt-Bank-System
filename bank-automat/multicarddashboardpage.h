#ifndef MULTICARDDASHBOARDPAGE_H
#define MULTICARDDASHBOARDPAGE_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include <QSettings>
#include "dashboard.h"

namespace Ui {
class CreditCardDashboardPage;
}

class MultiCardDashboardPage : public QWidget
{
    Q_OBJECT

public:
    explicit MultiCardDashboardPage(QWidget *parent = nullptr);
    ~MultiCardDashboardPage();

private:
    Ui::CreditCardDashboardPage *ui;
    QNetworkAccessManager *manager;

signals:
    void requestShowAccountDashboard(QString);
    void requestGetOwnAccountDetails(QString);
};

#endif // MULTICARDDASHBOARDPAGE_H
