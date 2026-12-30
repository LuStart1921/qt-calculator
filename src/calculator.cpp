#include "calculator.h"

#include <charconv>
#include <cmath>

namespace {
std::string format(double number)
{
    if (number == 0)
        return "0";
    char buffer[64];
    auto result = std::to_chars(buffer, buffer + sizeof buffer, number,
                                std::chars_format::general, 12);
    return {buffer, result.ptr};
}
}

std::string Calculator::display() const
{
    if (state == State::DivisionByZero)
        return "Division by zero";
    if (state == State::OutOfRange)
        return "Out of range";
    return state == State::Typing ? entry : format(value);
}

std::string Calculator::hint() const
{
    return pending ? format(left) + " " + pending : "";
}

bool Calculator::hasError() const
{
    return state == State::DivisionByZero || state == State::OutOfRange;
}

void Calculator::fail(State error)
{
    *this = Calculator{};
    state = error;
}

void Calculator::evaluate(char op, double rhs)
{
    switch (op) {
    case '+': value = left + rhs; break;
    case '-': value = left - rhs; break;
    case '*': value = left * rhs; break;
    case '/':
        if (rhs == 0) {
            fail(State::DivisionByZero);
            return;
        }
        value = left / rhs;
        break;
    }
    if (!std::isfinite(value))
        fail(State::OutOfRange);
}

void Calculator::edit(char key)
{
    if (state != State::Typing) {
        if (key == '<')
            return;
        entry = "0";
        state = State::Typing;
        repeat = 0;
    }
    if (key == '<') {
        entry.pop_back();
        if (entry.empty() || entry == "-")
            entry = "0";
    } else if (key == '.') {
        if (entry.find('.') == std::string::npos)
            entry += '.';
    } else if (key == 'S') {
        if (entry.front() == '-')
            entry.erase(0, 1);
        else
            entry.insert(0, 1, '-');
    } else {
        if (entry == "0" || entry == "-0")
            entry.pop_back();
        entry += key;
    }
    const char *end = entry.data() + entry.size();
    const auto parsed = std::from_chars(entry.data(), end, value);
    if (entry.size() > 32 || parsed.ec != std::errc{} || parsed.ptr != end)
        fail(State::OutOfRange);
}

void Calculator::press(char key)
{
    const bool numeric = (key >= '0' && key <= '9') || key == '.';
    // A stream of excess digits must not silently become a new number.
    if (key == 'C' || (hasError() && key == 'E') || (numeric && state == State::DivisionByZero))
        *this = Calculator{};
    if (hasError())
        return;

    if (numeric || key == '<' || (key == 'S' && (state == State::Typing || state == State::Waiting))) {
        edit(key);
    } else if (key == 'E') {
        state = State::Typing;
        entry = "0";
        value = 0;
        repeat = 0;
    } else if (key == 'S') {
        value = -value;
        repeat = 0;
    } else if (key == '%' && state != State::Waiting) {
        value /= 100;
        if (pending == '+' || pending == '-')
            value *= left;
        if (!std::isfinite(value)) {
            fail(State::OutOfRange);
            return;
        }
        repeat = 0;
        state = pending ? State::Operand : State::Result;
    } else if (key == '+' || key == '-' || key == '*' || key == '/') {
        if (pending && state != State::Waiting)
            evaluate(pending, value);
        if (hasError())
            return;
        left = value;
        pending = key;
        repeat = 0;
        state = State::Waiting;
    } else if (key == '=' && state != State::Waiting) {
        if (pending) {
            repeat = pending;
            repeatValue = value;
            pending = 0;
        } else {
            left = value;
        }
        if (repeat)
            evaluate(repeat, repeatValue);
        if (!hasError())
            state = State::Result;
    }
}
