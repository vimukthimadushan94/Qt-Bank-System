#ifndef CARD_H
#define CARD_H

#include <QObject>

class Card : public QObject
{
    Q_OBJECT
public:
    explicit Card(QObject *parent = nullptr);
    bool isAutherized=false;

public slots:
    void setAtutherize(QString);
    void setCardNumber(QString);
    QString getCardNumber();

private:

    QString cardNumber;
    QString token;
};

#endif // CARD_H
