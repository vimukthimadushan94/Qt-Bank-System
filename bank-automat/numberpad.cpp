#include "numberpad.h"
#include "ui_numberpad.h"

NumberPad::NumberPad(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::NumberPad)
{
    ui->setupUi(this);

    QList<QPushButton*> buttons = {
        ui->btn0, ui->btn1, ui->btn2,
        ui->btn3, ui->btn4, ui->btn5,
        ui->btn6, ui->btn7, ui->btn8,
        ui->btn9
    };

    for (QPushButton* btn : buttons) {
        connect(btn, &QPushButton::clicked, this, [=]() {
            ui->displayLineEdit->setText(ui->displayLineEdit->text() + btn->text());
        });
    }

    connect(ui->btnSubmit, &QPushButton::clicked, this, [=]() {
        qDebug()<<"pressing";
        emit submitPressed(ui->displayLineEdit->text());
        ui->displayLineEdit->clear();
    });

    connect(ui->btnClear, &QPushButton::clicked, this, [=]() {
        ui->displayLineEdit->clear();
    });

}

NumberPad::~NumberPad()
{
    delete ui;
}

void NumberPad::setAsPassword(bool isPassword)
{
    if (isPassword) {
        ui->displayLineEdit->setEchoMode(QLineEdit::Password);
    } else {
        ui->displayLineEdit->setEchoMode(QLineEdit::Normal);
    }
}

