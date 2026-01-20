#pragma once

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onDigitClicked();
    void onDotClicked();
    void onClearClicked();
    void onBackspaceClicked();

    void onOpClicked();      // + - * /
    void onEqualsClicked();

private:
    enum class Op { None, Add, Sub, Mul, Div };

    void setDisplayText(const QString& text);
    QString displayText() const;

    double displayValue() const;
    void setDisplayValue(double v);

    void applyPending(double rhs);
    static QString formatNumber(double v);

    Ui::MainWindow *ui{nullptr};

    // 状态
    double m_acc{0.0};            // 累积值/左操作数
    double m_lastRhs{0.0};        // 上一次等号的右操作数（用于重复 "=" )
    Op m_pending{Op::None};       // 待执行运算
    Op m_lastOp{Op::None};        // 上一次执行的运算（用于重复 "=" )

    bool m_typing{false};         // 当前是否在输入数字（而不是显示结果）
    bool m_error{false};          // 是否处于错误状态
};
