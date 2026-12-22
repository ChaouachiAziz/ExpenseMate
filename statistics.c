/* Financial summaries and statistics calculated from the transaction list. */
#include "statistics.h"
#include "categories.h"
#include "transactions.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

/* Calculate and display income, expenses, and the current balance. */
void display_financial_summary(void)
{
    Transaction *current;
    double total_income = 0.0;
    double total_expenses = 0.0;

    for (current = transaction_head; current != NULL; current = current->next) {
        if (current->type == 'I') {
            total_income += current->amount;
        } else {
            total_expenses += current->amount;
        }
    }

    printf("\n========== FINANCIAL SUMMARY ==========\n");
    printf("Total income   : %.2f\n", total_income);
    printf("Total expenses : %.2f\n", total_expenses);
    printf("Current balance: %.2f\n", total_income - total_expenses);
}


/* Calculate how much has been spent in each category. */
void display_expenses_by_category(void)
{
    double totals[MAX_CATEGORIES] = {0.0};
    Transaction *current;
    int index;

    /* The array position matches the category array position.  Each expense
     * is added to the total for its category; income is deliberately ignored. */
    for (current = transaction_head; current != NULL; current = current->next) {
        if (current->type == 'E') {
            index = find_category_index(current->category_id);
            if (index >= 0) {
                totals[index] += current->amount;
            }
        }
    }

    printf("\n--- Expenses by category ---\n");
    for (index = 0; index < category_count; index++) {
        printf("%-25s %.2f\n", categories[index].name, totals[index]);
    }
}


/* Calculate monthly expense totals for a selected year. */
void display_monthly_expenses(void)
{
    double totals[12] = {0.0};
    char year_text[5];
    int year;
    char *end_pointer;
    Transaction *current;
    int month_number;

    if (!read_line("Year (YYYY): ", year_text, sizeof(year_text))) {
        return;
    }
    if (strlen(year_text) != 4) {
        printf("Enter a four-digit year.\n");
        return;
    }
    year = (int)strtol(year_text, &end_pointer, 10);
    if (*end_pointer != '\0' || year < 1900 || year > 9999) {
        printf("Invalid year.\n");
        return;
    }

    /* Dates use YYYY-MM-DD, so the year and month can be read from fixed
     * character positions after the date has passed validation. */
    for (current = transaction_head; current != NULL; current = current->next) {
        if (current->type == 'E' && atoi(current->date) == year) {
            month_number = (current->date[5] - '0') * 10 +
                           (current->date[6] - '0');
            if (month_number >= 1 && month_number <= 12) {
                totals[month_number - 1] += current->amount;
            }
        }
    }

    printf("\n--- Monthly expenses for %d ---\n", year);
    for (month_number = 0; month_number < 12; month_number++) {
        printf("%02d : %.2f\n", month_number + 1, totals[month_number]);
    }
}


/* Display and handle the statistics submenu. */
void statistics_menu(void)
{
    int choice;

    do {
        printf("\n========== STATISTICS ==========\n");
        printf("1. Expenses by category\n");
        printf("2. Expenses by month for a year\n");
        printf("0. Return to main menu\n");
        if (!read_int_range("Choice: ", 0, 2, &choice)) {
            return;
        }

        switch (choice) {
            case 1:
                display_expenses_by_category();
                break;
            case 2:
                display_monthly_expenses();
                break;
            case 0:
                break;
        }
    } while (choice != 0);
}


