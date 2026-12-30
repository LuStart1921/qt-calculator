#pragma once

#include <string>

class Calculator
{
public:
    void press(char key);
    std::string display() const;
    std::string hint() const;

private:
    enum class State { Result, Waiting, Typing, Operand, DivisionByZero, OutOfRange };
    State state = State::Result;
    std::string entry;
    double value = 0;
    double left = 0;
    char pending = 0;
    char repeat = 0;
    double repeatValue = 0;

    bool hasError() const;
    void fail(State error);
    void evaluate(char op, double rhs);
    void edit(char key);
};
