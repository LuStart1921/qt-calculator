#pragma once

#include <string>
#include <vector>

struct Sequence {
    std::string keys;
    std::string expected;
};

// S = change sign, E = clear entry, C = clear all, < = backspace.
inline const std::vector<Sequence> sequences = {
    {"2+3*4=", "20"},
    {"5+2===", "11"},
    {"5+2=*=", "7"},
    {"5+2=*=3=", "21"},
    {"8+-3=", "5"},
    {"1/0.0000000000001=", "1e+13"},
    {"1/10000000000000=", "1e-13"},
    {std::string(310, '9'), "Out of range"},
    {std::string(33, '9') + "E3+4=", "7"},
    {"1/0=", "Division by zero"},
    {"1/0=42", "42"},
    {"0.1+0.2=", "0.3"},
    {"12<.5.2", "1.52"},
    {"12+3C4=", "4"},
    {"5*2S=", "-10"},
    {"5*S2=", "-10"},
    {"5+2=S", "-7"},
    {"123+456E7=", "130"},
    {"200+10%=", "220"},
    {"200-10%=", "180"},
    {"200*10%=", "20"},
    {"200/10%=", "2000"},
    {"25%", "0.25"},
};
