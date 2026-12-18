# `expr_engine.cpp` — Beginner's Build Guide

A hand-coded C++ math expression engine built from scratch. It takes a math string like `x^2 + 3*x - 4`, turns it into tokens, reorders it into Reverse Polish Notation (RPN), and evaluates it for a given value of `x`.

No external math-parser libraries are used—only the C++ standard library.

---

## What It Supports Right Now

* **Numbers:** Integers and decimals (e.g., `2`, `3.14`, `12.`), with basic checks against multiple dots like `22.5.2`.
* **Variable:** `x` (substituted during evaluation, defaulting to `0`).
* **Brackets:** `(` and `)` for grouping, with mismatched-bracket error checking.
* **Operators:** `+`, `-`, `*`, `/`, and `^` (exponentiation).
* **Precedence & associativity:**
  * `^` — precedence `3`, **right-associative** (`2^3^2` groups as `2^(3^2) = 512`).
  * `*`, `/` — precedence `2`, **left-associative**.
  * `+`, `-` — precedence `1`, **left-associative**.

### Known Limitations (Planned Next)

* **Unary `+` and `-`** (such as `-3`, `2 + -3`, or `-x`) are not implemented yet.
* **Implicit multiplication** (such as `2x` or `(3+2)(3+3)`) is not implemented yet; use explicit `*`.
* **Built-in functions** (such as `sin`, `cos`, `ln`, `sqrt`) are not implemented yet.
* **Malformed sequences** (such as `1 + * 2`) are not fully rejected before evaluation.

---

## How the Engine Works (3 Steps)

1. **Tokenize (`tokenize`):** Scan the input string left-to-right with a `while` loop and group characters into `token` structs (`Number`, `Variable`, `Operator`, `Open_bracket`, `Close_bracket`). Skip whitespace and throw `std::runtime_error` on unexpected characters or invalid decimal dots.
2. **Convert to Postfix / RPN (`topostfix`):** Run the **Shunting-Yard algorithm** using an operator stack (`std::stack<token>`). Numbers and `x` go straight to the output; operators pop earlier operators according to precedence and associativity; `)` flushes until `(`.
3. **Evaluate RPN (`evalpostfix`):** Walk the postfix tokens with a value stack (`std::stack<token>`). Push numbers (and substitute `x`), and for each operator pop `b` (right operand) then `a` (left operand), compute the result, and push it back.

---

## Step-by-Step Build Tutorial

### 1. Define the `token` Struct
Create a `struct token` with an `enum class Type` (`Number`, `Operator`, `Open_bracket`, `Close_bracket`, `Variable`), a `double value`, and a `char op`. Using `enum class` keeps token names scoped and type-safe.

### 2. Write `tokenize(string &expr)`
* Maintain `size_t i = 0` and loop `while (i < expr.size())`.
* Skip spaces.
* Push a token for `x`, operators (`+`, `-`, `*`, `/`, `^`), `(`, and `)`.
* For digits, collect into `numstr` while tracking decimal points so multiple dots throw `runtime_error`, then convert with `std::stod`.
* Throw `runtime_error` for anything else.

### 3. Write `precedence` and `right_associative`
* Map `+`/`-` → `1`, `*`/`/` → `2`, `^` → `3`.
* Return `true` from `right_associative` for `'^'` and `false` for `+`, `-`, `*`, `/`.

### 4. Write `topostfix(vector<token> &infix)` (Shunting-Yard)
* `Number` or `Variable` → push to `output`.
* `Open_bracket` → push to `ops`.
* `Operator` → while `ops` is not empty and top is an operator, pop to `output` if:
  * `tok` is right-associative and `precedence(top) > precedence(tok)`, **or**
  * `tok` is left-associative and `precedence(top) >= precedence(tok)`.
  Then push `tok`.
* `Close_bracket` → pop until `Open_bracket` (throwing if `ops` empties first), then discard `Open_bracket`.
* After the loop, drain remaining `ops` to `output` (throwing if any `Open_bracket` remains).

### 5. Write `evalpostfix(vector<token> &postfix, double x = 0)`
* Push `Number` tokens onto `st`.
* Push `{Variable -> Number(x)}` when seeing `Variable`.
* On `Operator`, ensure `st.size() >= 2`, pop `b` first and `a` second, compute `a op b` (guarding division by zero), and push the result.
* Return the single remaining value (or throw if `st.size() != 1`).

### 6. Add a Quick `main()` Harness
Read a line with `std::getline`, wrap the pipeline in `try` / `catch (runtime_error &e)`, print the tokens and postfix order, and call `evalpostfix(postfix, 2.0)` to verify.

---

## Compile and Test

```bash
g++ -std=c++17 -Wall -Wextra expr_engine.cpp -o expr_engine
./expr_engine
