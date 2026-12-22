/* Monthly budget management using a fixed-size array. */
#include "budgets.h"
#include "categories.h"
#include "transactions.h"
#include "input.h"
#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

/* Calculate expenses for one category in one month. */
double expenses_for_category_month(int category_id, const char *month)
{
    Transaction *current;
    double total = 0.0;

    for (current = transaction_head; current != NULL; current = current->next) {
        /* The first seven characters of a transaction date are YYYY-MM. */
        if (current->type == 'E' && current->category_id == category_id &&
            strncmp(current->date, month, 7) == 0) {
            total += current->amount;
        }
    }
    return total;
}


/* Find a budget array entry using its category ID and month. */
int find_budget_index(int category_id, const char *month)
{
    int index;

    for (index = 0; index < budget_count; index++) {
        if (budgets[index].category_id == category_id &&
            strcmp(budgets[index].month, month) == 0) {
            return index;
        }
    }
    return -1;
}


/* Add a monthly budget or update the matching existing budget. */
int set_budget(void)
{
    char month[MONTH_LEN];
    int category_id;
    int existing_index;
    double amount;
    double spent;

    if (!read_month("Budget month (YYYY-MM): ", month) ||
        !choose_category(&category_id) ||
        !read_amount("Budget amount: ", &amount)) {
        return 0;
    }

    existing_index = find_budget_index(category_id, month);
    if (existing_index >= 0) {
        /* A matching month/category pair is updated instead of duplicated. */
        budgets[existing_index].amount = amount;
    } else {
        if (budget_count >= MAX_BUDGETS) {
            printf("The budget limit (%d) has been reached.\n", MAX_BUDGETS);
            return 0;
        }
        snprintf(budgets[budget_count].month, sizeof(budgets[budget_count].month),
                 "%s", month);
        budgets[budget_count].category_id = category_id;
        budgets[budget_count].amount = amount;
        budget_count++;
    }

    spent = expenses_for_category_month(category_id, month);
    printf("Budget saved. Expenses recorded for this category/month: %.2f\n", spent);
    if (spent > amount) {
        printf("Warning: the budget is already exceeded by %.2f.\n", spent - amount);
    } else {
        printf("Remaining budget: %.2f\n", amount - spent);
    }
    return 1;
}


/* Display budgets with actual spending and overrun information. */
void display_budgets(void)
{
    int index;
    double spent;
    double difference;

    printf("\n--- Monthly budgets ---\n");
    if (budget_count == 0) {
        printf("No budgets have been defined.\n");
        return;
    }

    printf("%-9s %-22s %-12s %-12s %s\n",
           "Month", "Category", "Budget", "Spent", "Status");
    printf("----------------------------------------------------------------------------\n");

    for (index = 0; index < budget_count; index++) {
        spent = expenses_for_category_month(budgets[index].category_id,
                                            budgets[index].month);
        difference = budgets[index].amount - spent;
        printf("%-9s %-22s %-12.2f %-12.2f ", budgets[index].month,
               category_name(budgets[index].category_id), budgets[index].amount, spent);
        if (difference < 0.0) {
            printf("OVER by %.2f\n", -difference);
        } else {
            printf("Remaining %.2f\n", difference);
        }
    }
}


/* Delete a selected budget and shift later array entries. */
int delete_budget(void)
{
    char month[MONTH_LEN];
    int category_id;
    int selected_index;
    int index;

    if (budget_count == 0) {
        printf("There are no budgets to delete.\n");
        return 0;
    }
    if (!read_month("Budget month (YYYY-MM): ", month) ||
        !choose_category(&category_id)) {
        return 0;
    }

    selected_index = find_budget_index(category_id, month);
    if (selected_index < 0) {
        printf("No budget exists for that category and month.\n");
        return 0;
    }

    /* Budgets are stored in an array, so deletion shifts later elements left. */
    for (index = selected_index; index < budget_count - 1; index++) {
        budgets[index] = budgets[index + 1];
    }
    budget_count--;
    printf("Budget deleted successfully.\n");
    return 1;
}


/* Display and handle the monthly-budget submenu. */
void budget_menu(void)
{
    int choice;
    int changed;

    do {
        printf("\n========== MONTHLY BUDGETS ==========\n");
        printf("1. Set or update a budget\n");
        printf("2. Display budgets and alerts\n");
        printf("3. Delete a budget\n");
        printf("0. Return to main menu\n");
        if (!read_int_range("Choice: ", 0, 3, &choice)) {
            return;
        }

        changed = 0;
        switch (choice) {
            case 1:
                changed = set_budget();
                break;
            case 2:
                display_budgets();
                break;
            case 3:
                changed = delete_budget();
                break;
            case 0:
                break;
        }
        if (changed) {
            save_all_data();
        }
    } while (choice != 0);
}


