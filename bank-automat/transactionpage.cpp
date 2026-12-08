#include "transactionpage.h"
#include "ui_transactionpage.h"
#include <QStandardItemModel>
#include "environment.h"

TransactionPage::TransactionPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TransactionPage)
{
    ui->setupUi(this);
    manager = new QNetworkAccessManager(this);
    connect(ui->backBtn,&QPushButton::clicked,this,&TransactionPage::requestShowDashboard);
}

TransactionPage::~TransactionPage()
{
    delete ui;
}

int TransactionPage::getAccountId()
{
    return accountId;
}

void TransactionPage::setAccountId(int accId)
{
    accountId=accId;
}

void TransactionPage::setAccountIdSlot(int accId)
{
    setAccountId(accId);
}

void TransactionPage::prepareTable()
{
    ui->tableView->setModel(nullptr);

    QSettings settings("uni_project", "bank_atm");
    QString accessToken = settings.value("access_token").toString();

    QUrl url(Environment::GetBaseUrl() + "/transaction/" + QString::number(getAccountId()));
    QNetworkRequest request(url);

    request.setRawHeader("Content-Type", "application/json");
    request.setRawHeader("Accept", "application/json");
    request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());

    QNetworkReply *reply = manager->get(request);

    connect(reply, &QNetworkReply::finished, [this, reply]() {

        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            QMessageBox::warning(this, "Error", "Failed to load transactions.");
            reply->deleteLater();
            return;
        }

        QByteArray response_data = reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_obj = json_doc.object();

        QJsonArray transactionsArray = json_obj["transactions"].toArray();

        QStandardItemModel *model = new QStandardItemModel(this);
        model->setColumnCount(4);
        model->setHorizontalHeaderLabels({"Type", "Amount", "Description", "Date"});

        for (int i = 0; i < transactionsArray.size(); i++) {

            QJsonObject obj = transactionsArray[i].toObject();

            QString type = obj["transaction_type"].toString();
            QString amountStr = obj["amount"].toString();
            QString description = obj["description"].toString();
            QString dateStr = obj["transaction_date"].toString();


            QString amount = "€ " + amountStr;

            QDateTime dt = QDateTime::fromString(dateStr, Qt::ISODate);
            dt = dt.toLocalTime();
            QString formattedDate = dt.toString("yyyy-MM-dd hh:mm");

            QStandardItem *typeItem = new QStandardItem(type);

            QStandardItem *amountItem = new QStandardItem(amount);
            amountItem->setTextAlignment(Qt::AlignRight);
            amountItem->setForeground(QBrush(Qt::darkGreen));

            QStandardItem *descItem = new QStandardItem(description);
            QStandardItem *dateItem = new QStandardItem(formattedDate);

            QList<QStandardItem*> row;
            row << typeItem << amountItem << descItem << dateItem;

            model->appendRow(row);
        }

        ui->tableView->setModel(model);

        QHeaderView *header = ui->tableView->horizontalHeader();

        header->setSectionResizeMode(0, QHeaderView::Fixed);
        header->setSectionResizeMode(1, QHeaderView::Fixed);
        header->setSectionResizeMode(2, QHeaderView::Stretch);
        header->setSectionResizeMode(3, QHeaderView::Fixed);

        ui->tableView->setColumnWidth(0, 100);
        ui->tableView->setColumnWidth(1, 100);
        ui->tableView->setColumnWidth(3, 150);

        ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->tableView->setSortingEnabled(false);

        reply->deleteLater();
    });

}


