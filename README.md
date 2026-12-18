# `expr_engine.cpp` 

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
g++ -std=c++17 -Wall -Wextra expr_engine.cpp -o expr_engine
./expr_engine
