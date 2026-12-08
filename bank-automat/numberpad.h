#ifndef NUMBERPAD_H
#define NUMBERPAD_H

#include <QWidget>

namespace Ui {
class NumberPad;
}

class NumberPad : public QWidget
{
    Q_OBJECT

public:
    explicit NumberPad(QWidget *parent = nullptr);
    ~NumberPad();

    void setAsPassword(bool isPassword);

signals:
    void submitPressed(QString value);

private:
    Ui::NumberPad *ui;
};

#endif // NUMBERPAD_H
