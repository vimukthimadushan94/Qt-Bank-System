#include "card.h"
#include <QDebug>

Card::Card(QObject *parent)
    : QObject{parent}
{}

void Card::setAtutherize(QString token)
{
    isAutherized=true;
    token=token;
}

void Card::setCardNumber(QString cardNum)
{
    cardNumber = cardNum;
}

QString Card::getCardNumber()
{
    return cardNumber;
}


