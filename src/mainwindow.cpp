#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QPushButton>
#include <QtGlobal>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 数字按钮 0-9
    const QList<QPushButton*> digitButtons = {
        ui->btn0, ui->btn1, ui->btn2, ui->btn3, ui->btn4,
        ui->btn5, ui->btn6, ui->btn7, ui->btn8, ui->btn9
    };
    for (auto* b : digitButtons) {
        connect(b, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    }

    connect(ui->btnDot, &QPushButton::clicked, this, &MainWindow::onDotClicked);
    connect(ui->btnClear, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(ui->btnBack, &QPushButton::clicked, this, &MainWindow::onBackspaceClicked);

    // 运算符
    connect(ui->btnAdd, &QPushButton::clicked, this, &MainWindow::onOpClicked);
    connect(ui->btnSub, &QPushButton::clicked, this, &MainWindow::onOpClicked);
    connect(ui->btnMul, &QPushButton::clicked, this, &MainWindow::onOpClicked);
    connect(ui->btnDiv, &QPushButton::clicked, this, &MainWindow::onOpClicked);

    connect(ui->btnEq, &QPushButton::clicked, this, &MainWindow::onEqualsClicked);

    setDisplayText("0");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setDisplayText(const QString &text)
{
    ui->display->setText(text);
}

QString MainWindow::displayText() const
{
    return ui->display->text();
}

double MainWindow::displayValue() const
{
    bool ok = false;
    const double v = displayText().toDouble(&ok);
    return ok ? v : 0.0;
}

QString MainWindow::formatNumber(double v)
{
    // 避免 -0
    if (std::abs(v) < 1e-12) v = 0.0;

    // 12 位有效数字足够应付普通计算器
    QString s = QString::number(v, 'g', 12);

    // 将 "1e+06" 这种保留也可以，若不想要科学计数法可改成 'f'
    return s;
}

void MainWindow::setDisplayValue(double v)
{
    setDisplayText(formatNumber(v));
}

void MainWindow::onDigitClicked()
{
    if (m_error) return;

    auto* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    const QString digit = btn->text(); // "0".."9"

    if (!m_typing || displayText() == "0") {
        setDisplayText(digit);
        m_typing = true;
        return;
    }

    setDisplayText(displayText() + digit);
}

void MainWindow::onDotClicked()
{
    if (m_error) return;

    if (!m_typing) {
        setDisplayText("0.");
        m_typing = true;
        return;
    }

    if (!displayText().contains('.')) {
        setDisplayText(displayText() + ".");
    }
}

void MainWindow::onClearClicked()
{
    m_acc = 0.0;
    m_lastRhs = 0.0;
    m_pending = Op::None;
    m_lastOp = Op::None;
    m_typing = false;
    m_error = false;
    setDisplayText("0");
}

void MainWindow::onBackspaceClicked()
{
    if (m_error) return;

    if (!m_typing) {
        // 显示结果状态下退格：不做事（也可选择清零）
        return;
    }

    QString s = displayText();
    if (s.size() <= 1) {
        setDisplayText("0");
        m_typing = false;
        return;
    }

    s.chop(1);
    if (s == "-" || s.isEmpty()) {
        setDisplayText("0");
        m_typing = false;
        return;
    }

    setDisplayText(s);
}

void MainWindow::applyPending(double rhs)
{
    switch (m_pending) {
    case Op::None:
        m_acc = rhs;
        break;
    case Op::Add:
        m_acc = m_acc + rhs;
        break;
    case Op::Sub:
        m_acc = m_acc - rhs;
        break;
    case Op::Mul:
        m_acc = m_acc * rhs;
        break;
    case Op::Div:
        if (std::abs(rhs) < 1e-12) {
            m_error = true;
            setDisplayText("Error");
            m_pending = Op::None;
            m_lastOp = Op::None;
            m_typing = false;
            return;
        }
        m_acc = m_acc / rhs;
        break;
    }
}

void MainWindow::onOpClicked()
{
    if (m_error) return;

    auto* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    Op op = Op::None;
    if (btn == ui->btnAdd) op = Op::Add;
    else if (btn == ui->btnSub) op = Op::Sub;
    else if (btn == ui->btnMul) op = Op::Mul;
    else if (btn == ui->btnDiv) op = Op::Div;

    const double current = displayValue();

    // 如果当前正在输入，先把输入并入累积（实现连续运算：2 + 3 + 4）
    if (m_typing) {
        applyPending(current);
        if (m_error) return;
        setDisplayValue(m_acc);
        m_typing = false;
    }

    // 记录新的待执行运算
    m_pending = op;
}

void MainWindow::onEqualsClicked()
{
    if (m_error) return;

    // 两种情况：
    // 1) 正在输入：用当前值作为 rhs 执行 pending，并记录 lastOp/lastRhs
    // 2) 不在输入：重复上一次等号（lastOp/lastRhs）
    if (m_typing) {
        const double rhs = displayValue();
        m_lastRhs = rhs;
        m_lastOp = m_pending;

        applyPending(rhs);
        if (m_error) return;

        setDisplayValue(m_acc);
        m_typing = false;
        m_pending = Op::None;
        return;
    }

    // 不在输入时按 "="：重复上一次运算（例如 5 + 2 = = =）
    if (m_lastOp == Op::None) return;

    // 将 lastOp 作为 pending 来执行
    m_pending = m_lastOp;
    applyPending(m_lastRhs);
    if (m_error) return;

    setDisplayValue(m_acc);
    m_typing = false;
    m_pending = Op::None;
}