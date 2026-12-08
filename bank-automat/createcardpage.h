#ifndef CREATECARDPAGE_H
#define CREATECARDPAGE_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>

namespace Ui {
class CreateCardPage;
}

class CreateCardPage : public QWidget
{
    Q_OBJECT

public:
    explicit CreateCardPage(QWidget *parent = nullptr);
    ~CreateCardPage();
    void populateComboBox(QJsonObject);

public slots:
    void prepareCustomerListComboBox();
    void handleSubmitBtn();

private:
    Ui::CreateCardPage *ui;
    QNetworkAccessManager *manager;

signals:
    void requestOpenRegisterDashboard();
};

#endif // CREATECARDPAGE_H
