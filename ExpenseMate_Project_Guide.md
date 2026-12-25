# ExpenseMate — Project Structure & Code Navigation Guide

This guide is a map of the **current modular ExpenseMate project**. Its purpose is to help you understand where things are declared, where they are implemented, how the files communicate, and what the important C instructions are doing.

You do **not** need to read every source file from top to bottom. Start with the menu flow in this guide, then open only the function involved in the feature you want to understand.

> **How to use this guide:** In Code::Blocks or VS Code, press `Ctrl + F`, search for the function name shown below, and open the matching `.c` or `.h` file. The `.h` file normally contains the declaration; the `.c` file contains the implementation.

---

## 1. The whole project in one picture

```text
                         USER
                           |
                           v
                        main.c
                  main() / main_menu()
                           |
          +----------------+----------------+
          |                |                |
          v                v                v
     input.c/.h       transactions.c/.h   categories.c/.h
   keyboard input      linked-list data    category array
   and validation      add/edit/delete     add/rename/delete
          |                |                |
          |                +-------+--------+
          |                        |
          |                        v
          |                  budgets.c/.h
          |                 monthly budgets
          |                        |
          +----------------+-------+
                           |
              +------------+------------+
              |                         |
              v                         v
       statistics.c/.h             storage.c/.h
       totals and reports          save/load files
              |                         |
              +------------+------------+
                           |
                           v
                categories.txt
                transactions.txt
                budgets.txt
```

The diagram is conceptual: modules call one another through functions declared in header files. They also share the application's data structures and state, which are described in `expensemate.h`.

### The one-sentence purpose of each file

| File | Its job | Think of it as... |
|---|---|---|
| `main.c` | Starts the program, loads data, displays the main menu, routes choices | The coordinator |
| `expensemate.h` | Defines shared structures, constants, and declarations for shared variables | The common vocabulary and shared data map |
| `input.c` / `input.h` | Reads and validates keyboard input | The input assistant |
| `categories.c` / `categories.h` | Manages categories in an array | The category manager |
| `transactions.c` / `transactions.h` | Manages transactions in a linked list | The transaction manager |
| `statistics.c` / `statistics.h` | Calculates financial totals and reports | The calculator/reporting module |
| `budgets.c` / `budgets.h` | Creates, displays, calculates, and deletes monthly budgets | The budget manager |
| `storage.c` / `storage.h` | Saves data to and loads data from text files | The persistence manager |
| `README.md` | Brief project introduction and run instructions | The project front page |
| `EXPLANATION.md` | Longer explanation of the application and C concepts | The general learning document |
| `PROJECT_GUIDE.md` | Shows how the actual files and functions connect | Your code navigation map |

---

## 2. First understand the difference between `.h` and `.c`

This is the key to navigating a modular C program.

### Header file (`.h`) — declaration / promise

For example, `transactions.h` contains:

```c
Transaction *find_transaction(int transaction_id);
int add_transaction(void);
int delete_transaction(void);
```

These lines tell the compiler and other source files:

- A function named `find_transaction` exists.
- It accepts an integer transaction ID.
- It returns a pointer to a `Transaction`.
- The other functions exist and return an integer status.

A function declaration ends with a semicolon. It does not contain the function's instructions.

### Source file (`.c`) — implementation / actual work

`transactions.c` contains the real function:

```c
Transaction *find_transaction(int transaction_id)
{
    Transaction *current = transaction_head;

    while (current != NULL) {
        if (current->id == transaction_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}
```

This is where the search actually happens.

### How one file uses another

At the top of `main.c`, you see:

```c
#include "transactions.h"
```

That makes the declarations from `transactions.h` available to `main.c`. So `main.c` can call `add_transaction()` without containing its implementation.

The implementation is compiled from `transactions.c` and linked with the other `.c` files to produce one executable.

**Remember:** A header usually declares; a source file implements. You do not compile a header on its own.

---

## 3. The shared foundation: `expensemate.h`

Open `expensemate.h` first. Almost every module includes it, directly or through its own header.

### 3.1 Constants

Examples:

```c
#define MAX_CATEGORIES 50
#define MAX_BUDGETS 200
#define CATEGORY_NAME_LEN 50
#define DESCRIPTION_LEN 100
#define DATE_LEN 11
#define MONTH_LEN 8
```

These define the maximum sizes of fixed arrays and text fields. For example, `DATE_LEN` is 11 because a date such as `2026-12-25` has 10 visible characters plus the final `\0` string terminator.

The same header defines the data filenames:

```c
#define CATEGORIES_FILE "categories.txt"
#define TRANSACTIONS_FILE "transactions.txt"
#define BUDGETS_FILE "budgets.txt"
```

### 3.2 The three main structures

**`Category`**

```c
typedef struct {
    int id;
    char name[CATEGORY_NAME_LEN];
} Category;
```

A category has a numeric ID and a name. The ID is important: transactions and budgets store the category ID, not a copy of the category name.

**`Transaction`**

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

This structure represents one transaction **and one linked-list node**. The `next` member is a pointer to the next transaction node. The last node has `next == NULL`.

- `type == 'I'` means income.
- `type == 'E'` means expense.
- `category_id` connects the transaction to a category.
- `next` connects this node to the next node in the list.

**`Budget`**

```c
typedef struct {
    char month[MONTH_LEN];
    int category_id;
    double amount;
} Budget;
```

One budget belongs to one category in one month. For example, a budget record might mean: Entertainment, December 2026, limit 450.

### 3.3 Shared variables and `extern`

Near the bottom of `expensemate.h`:

```c
extern Category categories[MAX_CATEGORIES];
extern int category_count;
extern Budget budgets[MAX_BUDGETS];
extern int budget_count;
extern Transaction *transaction_head;
extern int next_transaction_id;
extern int next_category_id;
```

`extern` means: **the variable exists somewhere else; use that same variable rather than creating another one.**

The actual variables are created once in `main.c`:

```c
Category categories[MAX_CATEGORIES];
int category_count = 0;
Budget budgets[MAX_BUDGETS];
int budget_count = 0;
Transaction *transaction_head = NULL;
```

This matters because every module must work with the same category array, budget array, and transaction-list head.

---

## 4. How the application starts and moves between modules

Open `main.c`.

### `main()` — the program's starting point

**Declared/defined:** `main.c` (it is defined before it is used, so no separate header declaration is needed).

Its sequence is:

1. Print a loading message.
2. Call `load_all_data()` from the storage module.
3. Call `save_all_data()` once. This also creates the data files on a first run after default categories have been created.
4. Call `main_menu()`.
5. When the menu finishes, save once more.
6. Call `free_transactions()` to release all dynamically allocated transaction nodes.
7. Return `0` to the operating system.

### `main_menu()` — the traffic controller

**Defined:** `main.c`.

It repeatedly displays the main menu and uses a `switch` statement to call the right module:

| Menu option | Function called | Implemented in |
|---|---|---|
| 1. Add transaction | `add_transaction()` | `transactions.c` |
| 2. Modify transaction | `modify_transaction()` | `transactions.c` |
| 3. Delete transaction | `delete_transaction()` | `transactions.c` |
| 4. Transaction history | `display_transactions()` | `transactions.c` |
| 5. Search/filter | `search_transactions()` | `transactions.c` |
| 6. Category management | `category_menu()` | `categories.c` |
| 7. Financial summary | `display_financial_summary()` | `statistics.c` |
| 8. Statistics | `statistics_menu()` | `statistics.c` |
| 9. Budget management | `budget_menu()` | `budgets.c` |
| 10. Save now | `save_all_data()` | `storage.c` |
| 0. Save and exit | Exit the menu loop | `main.c` |

The variable `changed` records whether a transaction operation successfully changed data. When it is true, `main_menu()` calls `save_all_data()`.

Category and budget submenus also call `save_all_data()` themselves after successful changes. That is why you see save calls in more than one module.

---

## 5. Follow one feature from the menu to the code

This section shows the real paths through the project. These paths are often the easiest way to understand the architecture.

### Example A — Add an expense

```text
main.c: main_menu()
   |
   | menu option 1
   v
transactions.c: add_transaction()
   |
   +--> input.c: read_line()          reads I or E
   +--> input.c: read_amount()        reads a positive amount
   +--> input.c: read_date()          reads and validates date
   +--> categories.c: choose_category() selects a valid category ID
   +--> input.c: read_nonempty_line() reads the description
   |
   +--> malloc()                     reserves memory for one Transaction
   +--> append_transaction()         attaches the new node to the linked list
   |
   v
returns 1 to main_menu()
   |
   v
storage.c: save_all_data()
   |
   v
transactions.txt is rewritten with the updated list
```

Important details inside `add_transaction()` (`transactions.c`):

1. `Transaction *new_node;` declares a pointer that will hold the address of a new transaction structure.
2. `malloc(sizeof(Transaction))` requests enough memory for one complete `Transaction` structure. It returns an address, which is stored in `new_node`.
3. The program checks `new_node == NULL`. If allocation failed, it stops instead of using an invalid pointer.
4. The user fills the fields. Helper functions from `input.c` validate the values; `choose_category()` from `categories.c` returns a valid category ID through a pointer parameter.
5. The program assigns a new ID and sets `new_node->next = NULL`.
6. `append_transaction(new_node)` links the node into the list.
7. It returns `1` to report success. If an input step fails, it calls `free(new_node)` before returning, so the unused allocation is not leaked.

### Example B — Modify a transaction

```text
main_menu() in main.c
   -> modify_transaction() in transactions.c
       -> display_transactions()
       -> read_int() asks for transaction ID
       -> find_transaction(ID) searches the linked list
       -> selected points to the matching node
       -> selected->amount / selected->date / ... is updated
   -> return 1
   -> main_menu() calls save_all_data()
```

The important pointer is:

```c
Transaction *selected;
selected = find_transaction(transaction_id);
```

`selected` points directly to the matching node. Therefore, when the program executes `selected->amount = amount;`, it changes the actual transaction in the list. It is not modifying a detached copy.

Modifying a node does not require `malloc()` or `free()` because the node already exists; only one of its fields changes.

### Example C — Delete a transaction (the pointer-heavy one)

**Main function:** `delete_transaction()` in `transactions.c`.

The key declarations are:

```c
Transaction **link_pointer;
Transaction *removed;
```

- `removed` will point to the node that is about to be deleted.
- `link_pointer` is a **pointer to a pointer**. It points to the pointer that currently leads to the node being examined. That pointer may be `transaction_head` or a previous node's `next` member.

The search begins here:

```c
link_pointer = &transaction_head;
```

Read this as: "store the address of the head pointer in `link_pointer`."

The loop moves to the next link:

```c
link_pointer = &((*link_pointer)->next);
```

When the target is found:

```c
removed = *link_pointer;
*link_pointer = removed->next;
free(removed);
```

In plain English:

1. `removed = *link_pointer` remembers the node to remove.
2. `*link_pointer = removed->next` changes the pointer that led to that node so it now leads to the following node. This bypasses the target node.
3. `free(removed)` releases the memory used by the removed node.

Why use a pointer-to-pointer? It makes deleting the first node and deleting a later node follow the same logic. If the first node is deleted, the pointer being changed is `transaction_head`. If a later node is deleted, the pointer being changed is the previous node's `next` member.

Before:

```text
transaction_head
      |
      v
    [A] ---> [B] ---> [C] ---> NULL
              ^
           remove B
```

After changing A's `next` to C and freeing B:

```text
transaction_head
      |
      v
    [A] ------------> [C] ---> NULL
```

The list no longer points to B, and B's allocated memory has been released.

### Example D — Display transaction history

```text
main_menu()
   -> display_transactions() in transactions.c
       -> current = transaction_head
       -> while current != NULL
            -> display_transaction(current)
            -> current = current->next
```

`current` is a temporary pointer used to walk through the list. The loop stops at `NULL`, which means there is no next node.

`display_transaction()` calls `category_name(transaction->category_id)` from `categories.c` to convert the stored category ID into a readable category name.

### Example E — Add a category

```text
main_menu()
   -> category_menu() in categories.c
       -> add_category()
           -> read_nonempty_line() in input.c
           -> check name against existing categories
           -> write a new Category into categories[category_count]
           -> assign next_category_id
           -> increase category_count
       -> save_all_data() in storage.c
```

Categories are stored in a fixed-size array, not in the linked list. Adding a category uses the next available array position. The unique ID is assigned separately from the array position.

Renaming changes the name but keeps the ID. This is important because existing transactions and budgets refer to the ID. Deleting is refused if any transaction or budget still uses that category.

### Example F — Display a budget and calculate what's left

```text
main_menu()
   -> budget_menu() in budgets.c
       -> display_budgets()
           -> for each Budget in the budgets array:
                -> expenses_for_category_month(category_id, month)
                     -> traverse transaction linked list
                     -> count only type 'E'
                     -> require same category ID
                     -> require same YYYY-MM month
                -> remaining = budget amount - spent
                -> print status
```

For example:

```text
Budget limit:       450
Matching expenses:  320
Remaining:          130
```

The original budget is **not** changed from 450 to 130. `display_budgets()` calculates the remaining amount when it displays the budget. This means adding, modifying, or deleting a matching expense changes the next displayed result automatically.

The expense must match all three conditions:

- Its type is `'E'` (expense), not `'I'` (income).
- Its `category_id` equals the budget's `category_id`.
- The first seven date characters match the budget month, for example `2026-12`.

### Example G — Save the application

```text
save_all_data() in storage.c
   |
   +--> save_categories()    -> categories.txt
   +--> save_transactions()  -> transactions.txt
   +--> save_budgets()       -> budgets.txt
```

Each save function opens its file in write mode (`"w"`), writes all current records, then closes the file.

---

## 6. Module-by-module function index

Use this as a lookup table. The declaration is in the `.h` file; the implementation is in the matching `.c` file unless noted otherwise.

### Input module — `input.h` / `input.c`

| Function | What it does | Important C idea |
|---|---|---|
| `read_line()` | Reads a line safely into a character array | `fgets`, buffer size, string terminator |
| `read_nonempty_line()` | Repeats until the user enters text | Loop and function reuse |
| `read_int()` | Converts text into an integer and checks it | `strtol`, `char *end_pointer`, output pointer `int *value` |
| `read_int_range()` | Ensures an integer is inside a range | Calls `read_int()` and checks bounds |
| `read_amount()` | Reads a positive monetary amount | `strtod`, `double *amount` |
| `read_date()` | Reads a date and validates it | Calls `is_valid_date()` |
| `read_month()` | Reads a month and validates it | Calls `is_valid_month()` |
| `is_valid_date()` | Checks `YYYY-MM-DD`, including month length and leap years | Character arrays, digit checks, conditions |
| `is_valid_month()` | Checks `YYYY-MM` and month range | String indexing |
| `clean_field()` | Replaces `|` entered by a user with `/` | Modifies a string through `char *` |
| `same_text()` | Compares text without case sensitivity | Pointer traversal through strings, `tolower()` |

The input functions often return `1` for success and `0` for failure. Functions such as `read_int()` and `read_amount()` use output parameters: the caller passes an address, and the function writes the accepted result into that variable.

### Category module — `categories.h` / `categories.c`

| Function | What it does | Who/what uses it |
|---|---|---|
| `seed_default_categories()` | Creates the five starter categories | `load_all_data()` on first run |
| `find_category_index()` | Finds the array position for a category ID; returns `-1` if missing | Transactions, budgets, statistics, storage |
| `category_name()` | Converts a category ID into its display name | Transaction and budget display |
| `category_is_used()` | Checks whether a transaction or budget refers to the category | `delete_category()` |
| `display_categories()` | Prints the category array | Category menu and selection |
| `choose_category()` | Lets the user select a valid category ID | Transaction and budget features |
| `add_category()` | Adds a new category to the array | `category_menu()` |
| `rename_category()` | Changes a name but preserves its ID | `category_menu()` |
| `delete_category()` | Deletes an unused category and shifts array entries | `category_menu()` |
| `category_menu()` | Controls the category submenu and saves successful changes | `main_menu()` |

### Transaction module — `transactions.h` / `transactions.c`

| Function | What it does | Important C idea |
|---|---|---|
| `find_transaction()` | Searches the linked list by transaction ID; returns node pointer or `NULL` | `Transaction *`, traversal |
| `append_transaction()` | Adds an already allocated node to the end of the list | `next` pointer and list traversal |
| `display_transaction()` | Prints one transaction | Pointer to a structure, `->` |
| `display_transactions()` | Prints every transaction | Linked-list traversal |
| `add_transaction()` | Validates details, allocates a node, appends it | `malloc`, `free`, pointers |
| `modify_transaction()` | Finds a node and changes one selected field | Modifying through a pointer |
| `delete_transaction()` | Unlinks one node and frees it | `Transaction **`, `free` |
| `free_transactions()` | Frees every remaining node at shutdown | Safe cleanup traversal |
| `search_transactions()` | Filters by exact date, category, or type | Linked-list traversal and conditions |

### Statistics module — `statistics.h` / `statistics.c`

| Function | What it does | Data structure / calculation |
|---|---|---|
| `display_financial_summary()` | Totals income, expenses and balance | Traverses transaction list; `income - expenses` |
| `display_expenses_by_category()` | Calculates expense totals for every category | `double totals[MAX_CATEGORIES]` array |
| `display_monthly_expenses()` | Calculates expense totals for 12 months of a chosen year | `double totals[12]` array |
| `statistics_menu()` | Displays the statistics submenu | Calls the two report functions |

### Budget module — `budgets.h` / `budgets.c`

| Function | What it does | Important detail |
|---|---|---|
| `expenses_for_category_month()` | Totals matching expenses from the transaction list | Filters type, category ID and `YYYY-MM` |
| `find_budget_index()` | Finds a budget using category ID + month | Returns array index or `-1` |
| `set_budget()` | Adds a budget or updates an existing month/category budget | Does not create duplicate pairs |
| `display_budgets()` | Calculates spent and remaining/overrun for each budget | Remaining is calculated, not stored |
| `delete_budget()` | Removes a budget and shifts later array entries | Array shifting |
| `budget_menu()` | Controls the budget submenu and saves changes | Calls `save_all_data()` |

### Storage module — `storage.h` / `storage.c`

| Function | What it does |
|---|---|
| `save_categories()` | Writes category IDs and names to `categories.txt` |
| `save_transactions()` | Traverses the linked list and writes transactions to `transactions.txt` |
| `save_budgets()` | Writes month/category/amount records to `budgets.txt` |
| `save_all_data()` | Calls all three save functions and reports success/failure |
| `load_categories()` | Reads and validates categories; updates the next category ID |
| `load_transactions()` | Reads valid transaction records, allocates nodes and rebuilds the linked list |
| `load_budgets()` | Reads valid budget records into the budget array |
| `load_all_data()` | Loads categories first, creates defaults if needed, then loads transactions and budgets |

---

## 7. The most important C concepts in this actual project

### 7.1 Structure (`struct`)

A structure groups fields that belong together. A `Transaction` groups its ID, type, amount, date, category, description, and next-node pointer.

When you have a normal structure variable, use the dot operator:

```c
some_transaction.amount
```

When you have a pointer to a structure, use the arrow operator:

```c
selected->amount
```

`selected->amount` is shorthand for `(*selected).amount`.

### 7.2 Array

Categories and budgets use fixed-size arrays:

```c
Category categories[MAX_CATEGORIES];
Budget budgets[MAX_BUDGETS];
```

`category_count` and `budget_count` tell the program how many positions currently contain valid records. The array capacity may be 50, but there may currently be only 5 categories.

When an array item is deleted, later items are shifted left so there is no gap in the used portion of the array.

### 7.3 Pointer (`*`) and address (`&`)

A pointer stores a memory address.

```c
int choice;
read_int("Choice: ", &choice);
```

`&choice` means "the address of choice". `read_int()` receives that address as an `int *` and writes the user's accepted integer there.

In contrast:

```c
*link_pointer = removed->next;
```

The `*` means "access the pointer value stored at the address held in `link_pointer`, then replace it". This is how deletion reconnects the list.

### 7.4 Dynamic memory: `malloc()` and `free()`

The transaction list grows while the program runs, so the program allocates each node when needed:

```c
new_node = malloc(sizeof(Transaction));
```

The node remains allocated while it is part of the list. When the user deletes it, `free(removed)` releases it. At program exit, `free_transactions()` releases every node still in the list.

A useful rule: every successful `malloc()` must eventually have exactly one matching `free()` for that allocation.

### 7.5 Singly linked list

The head pointer is `transaction_head`. Each transaction has a `next` pointer. The list goes in one direction only:

```text
transaction_head -> node 1 -> node 2 -> node 3 -> NULL
```

There is no direct index such as `transactions[2]`. To find a transaction, the program starts at the head and follows `next` until it finds the ID or reaches `NULL`.

### 7.6 File handling

The program uses `FILE *` and standard C file functions:

- `fopen()` opens a file.
- `fprintf()` writes formatted records.
- `fgets()` reads a line.
- `sscanf()` separates fields from a saved line.
- `fclose()` closes the file.

The text files use `|` as a separator. `clean_field()` replaces a typed `|` in user text so that the saved fields do not become confused.

---

## 8. How the three data files are structured

The files are created in the program's **working directory** (normally the directory from which the executable runs). They are plain text files; you can open them with Notepad or a text editor while the application is closed.

### `categories.txt`

```text
1|Food
2|Transportation
3|Housing
4|Entertainment
5|Health
```

Each line is:

```text
category_id|category_name
```

### `transactions.txt`

Example:

```text
1|E|320.00|2026-12-25|4|Cinema tickets
2|I|1500.00|2026-12-25|1|Part-time income
```

Each line is:

```text
transaction_id|type|amount|date|category_id|description
```

### `budgets.txt`

Example:

```text
2026-12|4|450.00
```

Each line is:

```text
month|category_id|budget_amount
```

Notice that `budgets.txt` stores the **original limit**, not the remaining amount. The remaining amount is recalculated using the transactions currently in memory whenever the budget is displayed.

### Why is load order important?

`load_all_data()` loads in this order:

1. Categories.
2. Transactions.
3. Budgets.

Transactions and budgets contain category IDs. Therefore, categories must be loaded first so the program can check that those IDs exist.

---

## 9. Quick dependency map: who calls whom?

This is a practical reference when you are trying to find the source of a behaviour.

| If you want to understand... | Start here | Then follow |
|---|---|---|
| Main menu option 1 | `main.c` → `add_transaction()` | `transactions.c` → input helpers → `choose_category()` → `append_transaction()` → `storage.c` |
| Why a category appears in the transaction form | `transactions.c` → `add_transaction()` | `categories.c` → `choose_category()` → `display_categories()` |
| Why a category name appears instead of its number | `transactions.c` → `display_transaction()` | `categories.c` → `category_name()` |
| How a transaction is found | `transactions.c` → `find_transaction()` | `Transaction *current`, `current->next` |
| How transaction deletion works | `transactions.c` → `delete_transaction()` | `Transaction **link_pointer`, pointer relinking, `free()` |
| How a new category is added | `categories.c` → `add_category()` | `input.c` → `read_nonempty_line()`; then `storage.c` |
| Why a category cannot be deleted | `categories.c` → `delete_category()` | `category_is_used()` checks transactions and budgets |
| How balance is calculated | `statistics.c` → `display_financial_summary()` | Traverses `transaction_head` |
| How expenses by category are calculated | `statistics.c` → `display_expenses_by_category()` | `find_category_index()` and totals array |
| Why a budget has 130 remaining from 450 | `budgets.c` → `display_budgets()` | `expenses_for_category_month()` traverses transactions |
| How expenses affect a budget | `transactions.c` + `budgets.c` | Transaction amount/date/category change; budget recalculates spent on display |
| How records survive restart | `storage.c` → `save_all_data()` / `load_all_data()` | Three text files |
| Why transaction memory is released | `main.c` → `free_transactions()` | `transactions.c` cleanup loop |

---

## 10. A safe way to study the code without getting overwhelmed

Do not start by opening every file and reading every line. Study one small route at a time.

### Suggested order

1. **Start with `main.c`.** Understand `main()` and the `switch` in `main_menu()`. Do not worry about the called functions yet.
2. **Open `expensemate.h`.** Learn the three structures and the shared variables. This explains what the modules are operating on.
3. **Study adding a transaction.** Follow `add_transaction()` → input functions → `choose_category()` → `append_transaction()`.
4. **Study finding and deleting a transaction.** Focus on `find_transaction()` and especially `delete_transaction()`. Draw the nodes and arrows on paper.
5. **Study categories.** Understand the array, the category ID, and why rename preserves the ID.
6. **Study budgets.** Follow `display_budgets()` to `expenses_for_category_month()`. Compare the budget record with the transactions it counts.
7. **Study statistics.** Notice how the same transaction list is traversed for different calculations.
8. **Study storage last.** Follow what is written to each file, then how the records are reconstructed at startup.

### A practical exercise

Take one expense you add in the program and answer these questions:

1. Which function first receives the menu choice?
2. Which function allocates memory for the new transaction?
3. Which function attaches the node to the list?
4. Where is the category ID stored?
5. Which function writes the transaction to disk?
6. Which function finds that transaction after the program restarts?
7. Which function counts it against a monthly budget?

When you can answer those seven questions by naming the files and functions, you understand the main structure of ExpenseMate.

---

## 11. Important distinctions to remember for your defense

- **A declaration is not an implementation.** `transactions.h` announces functions; `transactions.c` defines what they do.
- **A category's array position is not its ID.** The ID remains the reference stored in transactions and budgets. The array position can change when items are shifted.
- **Transactions are not stored in an array.** They are dynamically allocated nodes connected by `next` pointers.
- **Categories and budgets are stored in fixed-size arrays.** Their current record counts are tracked separately.
- **The budget limit is not the remaining budget.** The limit is saved; spent is calculated from transactions; remaining is the difference.
- **`free()` does not delete a file or a transaction record from disk.** It releases memory. The updated list is persisted separately by `save_all_data()`.
- **`extern` does not create a second global variable.** It tells another source file to use the variable defined in `main.c`.
- **The header files are not compiled separately.** The `.c` files are compiled together and linked into one application.

---

## 12. Compile and run

From the project directory, compile all implementation files together:

```bash
gcc -Wall -Wextra -std=c11 main.c input.c categories.c transactions.c statistics.c budgets.c storage.c -o expensemate
```

On Windows PowerShell:

```powershell
.\expensemate.exe
```

On Linux/macOS:

```bash
./expensemate
```

Do not compile only `main.c`: it calls functions implemented in the other `.c` files. All seven source files must be included in the build.

---

**Final mental model:** `main.c` decides *which operation should happen*. The relevant module performs that operation. `expensemate.h` defines the shared data model. The input module validates what the user types. The storage module preserves the current state. The transaction linked list is the source of transaction history, totals, statistics, and budget spending calculations.
