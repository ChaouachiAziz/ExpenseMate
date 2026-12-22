# ExpenseMate — Modular Edition

ExpenseMate is a beginner-friendly, modular C11 console application for tracking income, expenses, categories, statistics, and monthly budgets.

## Project layout

- `main.c` — application entry point and main menu
- `expensemate.h` — shared structures, constants, and application-state declarations
- `input.c` / `input.h` — keyboard input and validation
- `categories.c` / `categories.h` — category operations
- `transactions.c` / `transactions.h` — linked-list transaction operations
- `statistics.c` / `statistics.h` — financial summaries and statistics
- `budgets.c` / `budgets.h` — monthly budget operations
- `storage.c` / `storage.h` — text-file persistence

## Compile with GCC

```bash
gcc -Wall -Wextra -std=c11 main.c input.c categories.c transactions.c statistics.c budgets.c storage.c -o expensemate
```

Run on Linux/macOS:

```bash
./expensemate
```

Run on Windows with MinGW:

```powershell
gcc -Wall -Wextra -std=c11 main.c input.c categories.c transactions.c statistics.c budgets.c storage.c -o expensemate.exe
.\expensemate.exe
```

You can also build using `make` and remove generated object files with `make clean`.

The program creates `categories.txt`, `transactions.txt`, and `budgets.txt` in the current working directory the first time it saves data.

See [EXPLANATION.md](EXPLANATION.md) for the code walkthrough, C concepts, linked-list diagrams, test scenarios, and professor defense questions.
