#ifndef ACTIVITYFILTER_H
#define ACTIVITYFILTER_H

#include "sessionmanager.h"
#include <QObject>
#include <QEvent>

class ActivityFilter : public QObject
{
    Q_OBJECT
public:
    explicit ActivityFilter(SessionManager *session,QObject *parent = nullptr);;

protected:
    bool eventFilter(QObject *obj,QEvent *event);

private:
    SessionManager *sessionManager;
};

#endif // ACTIVITYFILTER_H
