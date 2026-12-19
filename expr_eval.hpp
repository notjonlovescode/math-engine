#pragma once
#include <string>
#include <vector>

struct token{
    enum class Type {Number, Operator, Open_bracket, Close_bracket, Variable, Unary_operator};
    Type type;
    double value = 0;
    char op = '\0';
};

double evaluate(const std::string &s, double x = 0.0); // calculate the value passed by string
