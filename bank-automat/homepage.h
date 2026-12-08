#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

namespace Ui {
class HomePage;
}

class HomePage : public QWidget
{
    Q_OBJECT

public:
    explicit HomePage(QWidget *parent = nullptr);
    ~HomePage();

signals:
    void handleLoginBtnWithoutCard(QString);
    void handleRegisterBtn();

private:
    Ui::HomePage *ui;
};

#endif // HOMEPAGE_H
