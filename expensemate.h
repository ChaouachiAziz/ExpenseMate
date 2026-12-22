/*
 * ExpenseMate shared definitions.
 * This header contains the data types, constants and shared application state
 * used by the separate source files. Function declarations are grouped into
 * their own module headers.
 */
#ifndef EXPENSEMATE_H
#define EXPENSEMATE_H

#define MAX_CATEGORIES 50
#define MAX_BUDGETS 200
#define CATEGORY_NAME_LEN 50
#define DESCRIPTION_LEN 100
#define DATE_LEN 11
#define MONTH_LEN 8
#define INPUT_LEN 256

#define CATEGORIES_FILE "categories.txt"
#define TRANSACTIONS_FILE "transactions.txt"
#define BUDGETS_FILE "budgets.txt"

/* A category uses a stable ID so existing transactions keep the same link
 * when a category is renamed or when the category array is shifted. */
typedef struct {
    int id;
    char name[CATEGORY_NAME_LEN];
} Category;

/* Each transaction is a node in a singly linked list. The next pointer
 * stores the address of the following transaction. */
typedef struct Transaction {
    int id;
    char type;                 /* 'I' = income, 'E' = expense */
    double amount;
    char date[DATE_LEN];       /* YYYY-MM-DD */
    int category_id;
    char description[DESCRIPTION_LEN];
    struct Transaction *next;
} Transaction;

/* A budget applies to one category during one YYYY-MM month. */
typedef struct {
    char month[MONTH_LEN];
    int category_id;
    double amount;
} Budget;

/* The actual variables are defined once in main.c. Other files access them
 * through these extern declarations rather than making duplicate copies. */
extern Category categories[MAX_CATEGORIES];
extern int category_count;
extern Budget budgets[MAX_BUDGETS];
extern int budget_count;
extern Transaction *transaction_head;
extern int next_transaction_id;
extern int next_category_id;

#endif
