#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QPushButton>
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    const auto bind = [this](QPushButton *button, char key) {
        connect(button, &QPushButton::clicked, this, [this, key] { press(key); });
    };
    const QList<QPushButton*> digitButtons = {
        ui->btn0, ui->btn1, ui->btn2, ui->btn3, ui->btn4,
        ui->btn5, ui->btn6, ui->btn7, ui->btn8, ui->btn9
    };
    for (auto* b : digitButtons) {
        bind(b, b->text().at(0).toLatin1());
    }

    bind(ui->btnDot, '.');
    bind(ui->btnClear, 'C');
    bind(ui->btnBack, '<');
    bind(ui->btnAdd, '+');
    bind(ui->btnSub, '-');
    bind(ui->btnMul, '*');
    bind(ui->btnDiv, '/');
    bind(ui->btnEq, '=');
    bind(ui->btnSign, 'S');
    bind(ui->btnCE, 'E');
    bind(ui->btnPercent, '%');
    press('C');
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::press(char key)
{
    calculator.press(key);
    ui->display->setText(QString::fromStdString(calculator.display()));
    ui->hint->setText(QString::fromStdString(calculator.hint()));
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier)) {
        QMainWindow::keyPressEvent(event);
        return;
    }
    const int key = event->key();
    switch (key) {
    case Qt::Key_Enter:
    case Qt::Key_Return: press('='); break;
    case Qt::Key_Escape: press('C'); break;
    case Qt::Key_Delete: press('E'); break;
    case Qt::Key_Backspace: press('<'); break;
    case Qt::Key_Comma:
    case Qt::Key_Period: press('.'); break;
    case Qt::Key_Plus:
    case Qt::Key_Minus:
    case Qt::Key_Asterisk:
    case Qt::Key_Slash:
    case Qt::Key_Percent:
    case Qt::Key_Equal: press(static_cast<char>(key)); break;
    default:
        if (key >= Qt::Key_0 && key <= Qt::Key_9)
            press(static_cast<char>(key));
        else
            QMainWindow::keyPressEvent(event);
    }
}