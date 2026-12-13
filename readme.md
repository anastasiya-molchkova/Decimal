# C Fixed-Point Decimal Library

A static C library (`decimal.a`) implementing a 128-bit fixed-point decimal data type for high-precision arithmetic, type conversions, comparisons, and rounding without floating-point representation errors.

## Tech Stack
* **Language:** C (C11, compiled with `-Wall -Wextra -Werror`)
* **Testing & Coverage:** Check (`libcheck`, `checkmk`), `gcov`, `lcov`
* **Build & Static Analysis:** GNU Make, `cppcheck`, `clang-format`

## Key Engineering Highlights
* **128-Bit & 256-Bit Bitwise Architecture:** Designed bit-level storage using C unions and bitfields (`96-bit` mantissa, `8-bit` scale factor up to $10^{-28}$, and sign bit), backed by an extended 256-bit `big_decimal` intermediate representation to prevent overflow during scale alignment and banker's rounding.
* **Type Conversions & Edge-Case Handling:** Implemented bidirectional conversions (`int`, `float` via scientific notation parsing) with strict validation against `NaN`, `Infinity`, `INT_MIN`/`INT_MAX` boundaries, and precision loss.
* **Comparison & Rounding Engine:** Built normalized scale-alignment comparison operators and mathematical rounding routines (`truncate`, `floor`, `round`).
* **Team Leadership & Quality Assurance:** Led a team of developers, coordinated module integration, conducted full codebase reviews, and maintained high test coverage using `checkmk` and `gcov`/`lcov`.

## Quick Start

### Prerequisites
* GCC compiler and GNU Make
* `check` (`libcheck-dev`) and `lcov` (for running unit tests and coverage reports)

### Build & Test
```bash
# Build the static library (decimal.a)
make

# Build and run unit test suite
make test

# Generate HTML code coverage report
make gcov_report
```