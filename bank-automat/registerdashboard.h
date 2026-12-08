#ifndef REGISTERDASHBOARD_H
#define REGISTERDASHBOARD_H

#include <QWidget>

namespace Ui {
class RegisterDashboard;
}

class RegisterDashboard : public QWidget
{
    Q_OBJECT

public:
    explicit RegisterDashboard(QWidget *parent = nullptr);
    ~RegisterDashboard();

private:
    Ui::RegisterDashboard *ui;

signals:
    void requestOpenCustomerRegisterPage();
    void requestOpenAccountPage();
    void requestOpenCardCreatePage();
    void requestShowRegisterDashboard();
    void requestShowHome();

};

#endif // REGISTERDASHBOARD_H
