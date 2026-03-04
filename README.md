# Truth Table Generator & Boolean Expression Evaluator

Console application that helps you work with boolean algebra expressions:

- Build **truth tables** for logical expressions
- Evaluate expressions with variables (A–Z) or constants (0/1)
- View theoretical materials about Boolean algebra
- Supports operators: `!` (NOT), `&` (AND), `|` (OR), `->` (Implication), `<->` (Equivalence)

## Features

- Infix → postfix conversion (Shunting-yard algorithm)
- Expression syntax validation
- Interactive menu with colored output (cross-platform fallback)
- Modular code structure (easy to extend / test)

## Build & Run

```bash
# From project root
mkdir build && cd build
cmake ..
cmake --build . --config Release

# Run
./truthtable          # Linux / macOS
truthtable.exe        # Windows