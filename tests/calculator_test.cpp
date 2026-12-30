#include "calculator.h"
#include "sequences.h"

#include <iostream>

int main()
{
    int failures = 0;
    for (const auto &s : sequences) {
        Calculator calculator;
        for (char key : s.keys)
            calculator.press(key);
        if (calculator.display() != s.expected) {
            std::cerr << s.keys << ": expected " << s.expected
                      << ", got " << calculator.display() << '\n';
            ++failures;
        }
    }
    std::cout << sequences.size() << " sequences, " << failures << " failures\n";
    return failures != 0;
}
