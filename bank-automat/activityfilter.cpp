#include "activityfilter.h"


ActivityFilter::ActivityFilter(SessionManager *session, QObject *parent): QObject(parent), sessionManager(session) {}

bool ActivityFilter::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseMove ||
        event->type() == QEvent::KeyPress ||
        event->type() == QEvent::MouseButtonPress
        )
    {
        if(sessionManager->loginStatus=="ON_LOGIN_PAGE"){
            sessionManager->startLoginTimer();
            sessionManager->stopAppTimer();
        }else if(sessionManager->loginStatus=="LOGGED_IN"){
            sessionManager->stopLoginTimer();
            sessionManager->startAppTimer();
        }else if(sessionManager->loginStatus=="LOG_OUT"){
            sessionManager->stopAppTimer();
            sessionManager->stopLoginTimer();
        }

    }

    return QObject::eventFilter(obj, event);
}
