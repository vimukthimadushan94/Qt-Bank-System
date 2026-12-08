#ifndef LOGINPAGE_H
#define LOGINPAGE_H
#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>

namespace Ui {
class LoginPage;
}

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);
    ~LoginPage();

    void hadleLogin(QString value);
    void setCurrentCardNumber(QString);

public slots:
    void handleCardNumber(QByteArray);

signals:
    void requestShowLogin(QString);
    void requestShowDashboard(QString);
    void resetNumberOfAttemps();
    void requestLogout();

private:
    Ui::LoginPage *ui;
    int noOfAttemps;
    QNetworkAccessManager *manager;
    QString currentCardNumber;

};

#endif // LOGINPAGE_H
