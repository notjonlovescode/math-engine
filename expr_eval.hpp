#pragma once
#include <string>
#include <vector>

struct token{
    enum class Type {Number, Operator, Open_bracket, Close_bracket, Variable, Unary_operator};
    Type type;
    double value = 0;
    char op = '\0';
};

void print_token_type(const token& t); // prints the token type for debugging
int precedence(const token& ops); // returns precedence
bool right_associative(const token& ch); // returns true for right associative
std::vector<token> topostfix(const std::vector<token>& infix); // infix to postfix
double evalpostfix(const std::vector<token>& postfix, double x = 0.0); // evalulate the post fix

