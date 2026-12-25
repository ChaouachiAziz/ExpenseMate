/* Loading and saving application data in three plain-text files. */
#include "storage.h"
#include "input.h"
#include "categories.h"
#include "transactions.h"
#include "budgets.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

/* Write all category records to categories.txt. */
int save_categories(void)
{
    FILE *file = fopen(CATEGORIES_FILE, "w");
    int index;

    if (file == NULL) {
        perror("Could not open categories file for writing");
        return 0;
    }

    for (index = 0; index < category_count; index++) {
        fprintf(file, "%d|%s\n", categories[index].id, categories[index].name);
    }
    if (fclose(file) != 0) {
        perror("Could not close categories file");
        return 0;
    }
    return 1;
}


/* Write all transaction nodes to transactions.txt. */
int save_transactions(void)
{
    FILE *file = fopen(TRANSACTIONS_FILE, "w");
    Transaction *current;

    if (file == NULL) {
        perror("Could not open transactions file for writing");
        return 0;
    }

    for (current = transaction_head; current != NULL; current = current->next) {
        fprintf(file, "%d|%c|%.2f|%s|%d|%s\n", current->id, current->type,
                current->amount, current->date, current->category_id,
                current->description);
    }
    if (fclose(file) != 0) {
        perror("Could not close transactions file");
        return 0;
    }
    return 1;
}


/* Write all budget records to budgets.txt. */
int save_budgets(void)
{
    FILE *file = fopen(BUDGETS_FILE, "w");
    int index;

    if (file == NULL) {
        perror("Could not open budgets file for writing");
        return 0;
    }

    for (index = 0; index < budget_count; index++) {
        fprintf(file, "%s|%d|%.2f\n", budgets[index].month,
                budgets[index].category_id, budgets[index].amount);
    }
    if (fclose(file) != 0) {
        perror("Could not close budgets file");
        return 0;
    }
    return 1;
}


/* Save categories, transactions, and budgets. */
void save_all_data(void)
{
    int categories_saved = save_categories();
    int transactions_saved = save_transactions();
    int budgets_saved = save_budgets();

    if (categories_saved && transactions_saved && budgets_saved) {
        printf("Data saved successfully.\n");
    } else {
        printf("Warning: one or more data files could not be saved.\n");
    }
}


/* Load category records from categories.txt. */
void load_categories(void)
{
    FILE *file = fopen(CATEGORIES_FILE, "r");
    char line[INPUT_LEN];
    int id;
    char name[CATEGORY_NAME_LEN];

    if (file == NULL) {
        /* A missing file is normal on the first run. */
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL && category_count < MAX_CATEGORIES) {
        if (sscanf(line, "%d|%49[^\n]", &id, name) == 2 && id > 0 && name[0] != '\0') {
            if (find_category_index(id) < 0) {
                categories[category_count].id = id;
                snprintf(categories[category_count].name,
                         sizeof(categories[category_count].name), "%s", name);
                category_count++;
                if (id >= next_category_id) {
                    next_category_id = id + 1;
                }
            }
        }
    }
    fclose(file);
}


/* Load valid transaction records and rebuild the linked list. */
void load_transactions(void)
{
    FILE *file = fopen(TRANSACTIONS_FILE, "r");
    char line[INPUT_LEN * 2];
    int id;
    char type;
    double amount;
    char date[DATE_LEN];
    int category_id;
    char description[DESCRIPTION_LEN];
    Transaction *new_node;

    if (file == NULL) {
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "%d|%c|%lf|%10[^|]|%d|%99[^\n]",
                   &id, &type, &amount, date, &category_id, description) != 6) {
            continue;
        }
        type = (char)toupper((unsigned char)type);
        if (id <= 0 || (type != 'I' && type != 'E') || !(amount > 0.0) ||
            amount > 1000000000.0 || !is_valid_date(date) ||
            find_category_index(category_id) < 0 || find_transaction(id) != NULL) {
            continue;
        }

        new_node = malloc(sizeof(Transaction));
        if (new_node == NULL) {
            printf("Warning: not enough memory to load all transactions.\n");
            break;
        }

        new_node->id = id;
        new_node->type = type;
        new_node->amount = amount;
        snprintf(new_node->date, sizeof(new_node->date), "%s", date);
        new_node->category_id = category_id;
        snprintf(new_node->description, sizeof(new_node->description), "%s",
                 description);
        new_node->next = NULL;
        append_transaction(new_node);
        if (id >= next_transaction_id) {
            next_transaction_id = id + 1;
        }
    }
    fclose(file);
}


/* Load valid monthly budget records into the budget array. */
void load_budgets(void)
{
    FILE *file = fopen(BUDGETS_FILE, "r");
    char line[INPUT_LEN];
    char month[MONTH_LEN];
    int category_id;
    double amount;

    if (file == NULL) {
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL && budget_count < MAX_BUDGETS) {
        if (sscanf(line, "%7[^|]|%d|%lf", month, &category_id, &amount) == 3 &&
            is_valid_month(month) && find_category_index(category_id) >= 0 &&
            amount > 0.0 && amount <= 1000000000.0 &&
            find_budget_index(category_id, month) < 0) {
            snprintf(budgets[budget_count].month,
                     sizeof(budgets[budget_count].month), "%s", month);
            budgets[budget_count].category_id = category_id;
            budgets[budget_count].amount = amount;
            budget_count++;
        }
    }
    fclose(file);
}


/* Load files in dependency order and create defaults when needed. */
void load_all_data(void)
{
    load_categories();
    if (category_count == 0) {
        seed_default_categories();
        printf("Default categories created for the first run.\n");
    }
    load_transactions();
    load_budgets();
}


