# `expr_engine.cpp` 

A hand-coded C++ math expression engine built from scratch. It takes a math string like `x^2 + 3*(x+1) - 4`, turns it into tokens, reorders it into Reverse Polish Notation (RPN), and evaluates it for a given value of `x`.

No external math-parser libraries are used—only the C++ standard library.

## Operation support
`+`, `-`, `*`, `/`, unary `+` and unary `-`. 

## Functions 
`evaluate(string s, double x = 0)` here, s is the operation like s = `2(x+1) * 5(x^2 + 1) -5 -(x+1)`, and 'x' is the value like x = 2

