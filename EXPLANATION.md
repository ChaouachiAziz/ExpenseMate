# ExpenseMate — Modular C University Mini-Project

## 1. Project overview

ExpenseMate is a console application for recording personal income and expenses. It supports transaction management, category management, search and filtering, financial summaries, statistics, monthly budgets, and file-based persistence.

The application is now organized as a **modular C project**. The program is divided into several `.c` files, each responsible for one part of the application. Shared structures and constants are defined in `expensemate.h`, while module-specific function declarations are placed in small headers.

This is still one normal C application: GCC compiles all source files and links them into one executable.

## 2. Project files and responsibilities

| File | Responsibility |
|---|---|
| `main.c` | Defines shared application state, displays the main menu, starts and closes the program. |
| `expensemate.h` | Shared constants, structures, and `extern` declarations for application state. |
| `input.c` / `input.h` | Reads keyboard input and validates numbers, dates, months, and text. |
| `categories.c` / `categories.h` | Adds, displays, renames, selects, and deletes categories. |
| `transactions.c` / `transactions.h` | Adds, displays, searches, modifies, and deletes linked-list transactions. |
| `statistics.c` / `statistics.h` | Calculates financial summaries and expense statistics. |
| `budgets.c` / `budgets.h` | Creates, displays, checks, and deletes monthly budgets. |
| `storage.c` / `storage.h` | Saves application data to files and loads it at startup. |
| `Makefile` | Provides short build and clean commands. |

The modular structure keeps each file focused. You can start reading with `main.c`, then open the module that implements the menu option you are interested in.

## 3. Data structures

### Category

```c
typedef struct {
    int id;
    char name[CATEGORY_NAME_LEN];
} Category;
```

A category has an integer ID and a name. Categories are stored in the fixed-size `categories` array. IDs are used instead of array positions so renaming or shifting an array element does not change the category referenced by a transaction.

### Transaction

```c
typedef struct Transaction {
    int id;
    char type;
    double amount;
    char date[DATE_LEN];
    int category_id;
    char description[DESCRIPTION_LEN];
    struct Transaction *next;
} Transaction;
```

A transaction is a linked-list node. The `next` pointer contains the address of the next node. The final node has `next == NULL`. `transaction_head` points to the first node.

### Budget

```c
typedef struct {
    char month[MONTH_LEN];
    int category_id;
    double amount;
} Budget;
```

A budget defines the maximum planned amount for a category in a particular month. Budgets are stored in the `budgets` array.

## 4. Shared state and header files

`expensemate.h` contains the common definitions used by multiple modules. For example, it declares:

```c
extern Category categories[MAX_CATEGORIES];
extern int category_count;
extern Transaction *transaction_head;
```

The keyword `extern` tells the compiler that these variables exist, but that they are defined in another source file. Their actual definitions appear once in `main.c`. This prevents each module from accidentally creating its own separate copy of the data.

Each module header, such as `transactions.h`, declares the functions provided by that module. Other source files include the header when they need to call those functions.

## 5. How the modules work

### 5.1 `main.c`

The `main()` function performs the startup and shutdown sequence:

1. Calls `load_all_data()` to read saved information.
2. Displays the main menu through `main_menu()`.
3. Saves all data before exiting.
4. Calls `free_transactions()` to release the dynamically allocated linked-list nodes.

`main_menu()` reads a menu choice and calls the relevant module function. For example, choice 1 calls `add_transaction()`, choice 6 calls `category_menu()`, and choice 9 calls `budget_menu()`.

### 5.2 Input module — `input.c`

This module avoids repeating keyboard-input code in every feature.

- `read_line()` reads a complete line and rejects overlong input.
- `read_nonempty_line()` requires a non-empty string.
- `read_int()` converts a complete line to an integer using `strtol()`.
- `read_int_range()` checks that an integer is inside a specified range.
- `read_amount()` reads a positive numeric amount using `strtod()`.
- `is_valid_date()` checks a real calendar date in `YYYY-MM-DD` format, including leap years.
- `is_valid_month()` checks the `YYYY-MM` format and month range.
- `clean_field()` replaces the `|` separator in user text so it cannot break the text-file format.
- `same_text()` compares two strings without considering letter case.

The input functions return 1 when they successfully read a valid value and 0 when input is closed or unavailable. Output values are returned through pointers. For example, `read_int(prompt, &choice)` writes the selected number into `choice`.

### 5.3 Category module — `categories.c`

Category functions operate on the shared `categories` array.

- `seed_default_categories()` creates the initial Food, Transportation, Housing, Entertainment, and Health categories when no category data is saved.
- `find_category_index()` searches the array by category ID and returns the matching array index, or `-1` if it is not found.
- `category_name()` returns a category name for display.
- `category_is_used()` checks whether a category is referenced by any transaction or budget.
- `add_category()` appends a category to the array if there is room and its name is not duplicated.
- `rename_category()` changes the name while keeping its ID unchanged.
- `delete_category()` refuses to remove a category that is still used. If it can be deleted, later array elements are shifted left.
- `category_menu()` provides the category submenu.

The category module calls `save_all_data()` after successful changes so that the changes persist after the program closes.

### 5.4 Transaction module — `transactions.c`

Transactions are stored in a singly linked list, not in a fixed-size array.

- `append_transaction()` inserts a new node at the end of the list.
- `find_transaction()` walks through the list until it finds a matching transaction ID.
- `display_transaction()` prints one transaction.
- `display_transactions()` traverses and prints the complete history.
- `add_transaction()` validates the details, allocates a node with `malloc()`, fills its fields, and appends it.
- `modify_transaction()` finds a node and updates its stored values.
- `delete_transaction()` unlinks a node from the list and then calls `free()` on it.
- `search_transactions()` filters by transaction type, date, or category.
- `free_transactions()` releases every remaining node at shutdown.

#### How the linked list works

Imagine three transaction nodes:

```text
transaction_head
      |
      v
+---------+------+    +---------+------+    +---------+------+
| node 1  | next | -> | node 2  | next | -> | node 3  | NULL |
+---------+------+    +---------+------+    +---------+------+
```

Each node stores its transaction data and a pointer to the next node. Nodes do not need to occupy adjacent memory locations.

**Insertion:** `append_transaction()` first handles the empty-list case. If the list is not empty, it follows `next` pointers until it reaches the final node, then stores the new node's address in that node's `next` field.

**Search:** `find_transaction()` starts at `transaction_head`. It compares each node's ID with the requested ID and moves forward using `current = current->next`. It returns the node's address when found, or `NULL` if it reaches the end.

**Modification:** `modify_transaction()` searches for a node and changes fields in that existing node. It does not need to allocate a replacement node.

**Deletion:** deletion must preserve the links. When the first node is removed, the head pointer moves to the second node. Otherwise, the previous node's `next` pointer is changed to skip the deleted node. The removed node is then released with `free()`.

**Memory cleanup:** `free_transactions()` saves the next node's address before freeing the current node. This matters because the current node cannot be accessed after `free()`.

### 5.5 Statistics module — `statistics.c`

This module calculates values from the transaction list.

- `display_financial_summary()` adds all income values and all expense values, then calculates `balance = income - expenses`.
- `display_expenses_by_category()` loops through the category array. For each category it traverses the linked list and adds expenses assigned to that category.
- `display_monthly_expenses()` asks for a year and then totals expenses separately for each month of that year.
- `statistics_menu()` lets the user select the statistics view.

The calculations do not store duplicate totals. They are recalculated from the transaction records so the displayed values reflect the current data.

### 5.6 Budget module — `budgets.c`

Budgets are stored in the fixed-size `budgets` array.

- `find_budget_index()` searches by both category ID and month.
- `expenses_for_category_month()` totals expenses for one category in one month by traversing the transaction list.
- `set_budget()` adds a new budget or updates the existing budget for that category and month.
- `display_budgets()` displays each budget, its actual spending, and the remaining amount or overrun.
- `delete_budget()` removes an entry by shifting later array elements left.
- `budget_menu()` provides the budget submenu.

The application reports an overrun when actual spending is greater than the budget amount.

### 5.7 Storage module — `storage.c`

The application uses plain-text files so the data can be inspected without a database program.

| File | Stored content |
|---|---|
| `categories.txt` | Category ID and category name. |
| `transactions.txt` | Transaction ID, type, amount, date, category ID, and description. |
| `budgets.txt` | Month, category ID, and budget amount. |

A vertical bar (`|`) separates fields. Each record occupies one line.

- `save_categories()`, `save_transactions()`, and `save_budgets()` open their files in write mode and write the current data.
- `save_all_data()` calls all three save functions and reports whether saving succeeded.
- `load_categories()`, `load_transactions()`, and `load_budgets()` read records when the application starts.
- `load_all_data()` loads categories first, creates defaults if there are none, then loads transactions and budgets. This order matters because transactions and budgets refer to category IDs.

Transactions are reconstructed as linked-list nodes during loading. Each node is allocated using `malloc()` and attached using `append_transaction()`.

## 6. C concepts demonstrated

### Functions

The application uses functions to give each operation one clear responsibility. For example, `add_transaction()` handles data entry and creation, while `save_transactions()` handles writing transaction data to a file.

### Structures

`Category`, `Transaction`, and `Budget` group related values into one record type. A `Transaction` also contains a pointer to another `Transaction` node.

### Arrays

`categories` and `budgets` are fixed-size arrays. An index is used to access each element, and a count variable tracks how many positions are currently occupied.

### Pointers

Pointers are used for linked-list navigation, dynamic allocation, and output parameters. Examples include `Transaction *current` and passing `&choice` to an input function.

### Dynamic memory allocation

`malloc(sizeof(Transaction))` reserves memory for one transaction node. The program checks whether the result is `NULL` before using it. `free()` releases nodes when deleted or when the application exits.

### Linked lists

A linked list stores records in nodes connected through pointers. It can grow as new transaction nodes are allocated, without requiring a fixed maximum number of transactions in the source code.

### File handling

`fopen()`, `fprintf()`, `fgets()`, `sscanf()`, and `fclose()` are used to write and read the text data files.

## 7. Compilation and execution

### Option A — Compile directly with GCC

Run this command from the `ExpenseMate_Modular` directory:

```bash
gcc -Wall -Wextra -std=c11 main.c input.c categories.c transactions.c statistics.c budgets.c storage.c -o expensemate
```

Then run:

```bash
./expensemate
```

On Windows using MinGW:

```powershell
gcc -Wall -Wextra -std=c11 main.c input.c categories.c transactions.c statistics.c budgets.c storage.c -o expensemate.exe
.\expensemate.exe
```

### Option B — Use the Makefile

On Linux, macOS, or an environment with `make`:

```bash
make
./expensemate
```

To remove object files and the executable:

```bash
make clean
```

Keep the three `.txt` data files in the working directory from which you launch the program. The program opens them using relative paths.

## 8. Practical testing scenarios

Use a fresh project folder or temporarily move the existing `.txt` files to test the first-run behavior.

| Test | Action | Expected result |
|---|---|---|
| First launch | Run the program without data files. | Five default categories are created and saved. |
| Add income | Add income of 1,000.00 with a valid date and category. | A new income transaction appears in history. |
| Add expense | Add expense of 150.00. | The expense appears in history. |
| Summary | Open Financial summary after the previous two tests. | Total income is 1,000.00, expenses are 150.00, balance is 850.00. |
| Modify | Change the 150.00 expense to 175.00. | History and summary show the updated value. |
| Delete | Delete the modified transaction by ID. | It disappears from history and totals are recalculated. |
| Category search | Search by a category that has at least one transaction. | Only matching transactions are displayed. |
| Date search | Search by an exact date. | Transactions from that date are displayed. |
| Type search | Search for income only. | Expense transactions are excluded. |
| Add category | Add a category called `Education`. | It appears in the category list. |
| Rename category | Rename `Education` to `Study`. | The new name appears; its ID remains the same. |
| Delete unused category | Delete a category not referenced by any transaction or budget. | The category is removed from the list. |
| Protect used category | Try to delete a category used by a transaction. | The application refuses and explains why. |
| Set budget | Set a 100.00 budget for Food in a month. | The budget is displayed. |
| Budget overrun | Add Food expenses totaling more than 100.00 in that month. | The budget display reports the amount over budget. |
| Monthly statistics | Add expenses in two different months and select the year. | Monthly totals are displayed separately. |
| Persistence | Save, exit, and launch the program again. | Categories, transactions, and budgets are still present. |
| Input validation | Enter text where an integer is expected or an impossible date. | Invalid input is rejected and requested again. |

## 9. Possible professor defense questions and answers

1. **Why did you divide the application into several source files?**  
   Each file has one responsibility. This makes the program easier to read, test, maintain, and explain.

2. **What is the purpose of a header file?**  
   A header file shares declarations, such as structure definitions and function prototypes, between source files.

3. **What does `#include "transactions.h"` do?**  
   It makes the declarations in that header available to the source file during compilation.

4. **What is the difference between a `.h` file and a `.c` file?**  
   A `.h` file usually contains declarations. A `.c` file contains the corresponding function implementations.

5. **Why is `expensemate.h` shared by several modules?**  
   It defines the common structures, constants, and shared-state declarations that multiple modules need.

6. **What does `extern` mean?**  
   It declares that a variable is defined elsewhere. In this project, the shared variables are defined once in `main.c`.

7. **What is a structure in C?**  
   A structure groups several related variables, possibly of different types, into one type. `Transaction` groups the ID, type, amount, date, category, description, and next pointer.

8. **Why is a linked list used for transactions?**  
   The number of transactions can grow while the program runs. A linked list lets the program allocate one node at a time instead of choosing a fixed transaction-array size.

9. **What is a node?**  
   A node is one element of a linked list. Here, it contains one transaction and a pointer to the next transaction.

10. **What is the head pointer?**  
    `transaction_head` points to the first node. If it is `NULL`, the list is empty.

11. **What does `next` store?**  
    It stores the memory address of the next node, or `NULL` if the current node is the last node.

12. **How does the program search for a transaction?**  
    It begins at the head, compares IDs, and follows each `next` pointer until it finds a match or reaches `NULL`.

13. **How do you add a node?**  
    The program allocates memory with `malloc()`, fills the node fields, and links it at the end of the list with `append_transaction()`.

14. **Why must the program check `malloc()`?**  
    Memory allocation can fail. If `malloc()` returns `NULL`, the program must not try to write through that pointer.

15. **What is the purpose of `free()`?**  
    It releases dynamically allocated memory so it is no longer reserved after a node is deleted or no longer needed.

16. **How is a node deleted from the middle of the list?**  
    The previous node is linked directly to the node after the one being removed. Then the removed node is passed to `free()`.

17. **Why do you save the next pointer before freeing a node?**  
    After `free(current)`, the memory cannot safely be accessed. Saving `current->next` first allows traversal to continue.

18. **Why are categories stored in an array?**  
    The project uses a simple fixed maximum for categories. Arrays make indexed access and display straightforward.

19. **Why are budgets also stored in an array?**  
    The project has a fixed maximum number of budget records, and array operations are easy to understand for this scope.

20. **What is the difference between an array and a linked list?**  
    Array elements are stored contiguously and accessed by index. Linked-list nodes can be in different memory locations and are reached through pointers.

21. **What is a pointer?**  
    A pointer is a variable that stores a memory address. The program uses pointers to connect transaction nodes and to let input functions write values into caller variables.

22. **Why do input functions use parameters such as `int *value`?**  
    C passes function arguments by value. Passing an address allows the function to write the result into the original variable.

23. **What does `NULL` represent?**  
    It is a null pointer constant, used here to indicate that a pointer does not point to a valid node.

24. **How does the application keep data after it exits?**  
    It writes records to text files and reloads them when the program starts again.

25. **Why do you load categories before transactions?**  
    Transaction records contain category IDs. Loading categories first allows the program to check that those IDs exist.

26. **What is the purpose of `fopen()`?**  
    It opens a file and returns a `FILE *` used for reading or writing. The program checks for `NULL` if opening fails.

27. **What is the difference between file modes `r` and `w`?**  
    `r` opens an existing file for reading. `w` opens a file for writing and replaces its previous contents.

28. **How is the balance calculated?**  
    The application adds all income amounts, adds all expense amounts, then subtracts expenses from income.

29. **What happens if a category is used by a transaction and the user tries to delete it?**  
    The operation is refused so the transaction does not become linked to a missing category.

30. **How would you add a new feature to this modular project?**  
    I would identify the module responsible for the feature, add its function declaration to the module header, implement it in the matching `.c` file, and connect it to the appropriate menu.

## 10. Important notes

- Amounts use `double` to keep the arithmetic easy to understand for this university project. A production financial system would normally use integer minor units (for example, millimes or cents) to avoid floating-point rounding issues.
- The data files use `|` as a separator. The input module replaces this character in user-entered text to preserve the file format.
- The program uses relative file paths. Run it from the folder where you want the three data files to be stored.
- This is a learning project, not a secure accounting product. The text files are not encrypted and there is no multi-user access control.
