/* ExpenseMate application entry point and main menu. */
#include <stdio.h>
#include "expensemate.h"
#include "input.h"
#include "categories.h"
#include "transactions.h"
#include "statistics.h"
#include "budgets.h"
#include "storage.h"

/* Shared application state is defined exactly once here. Other modules use
 * the extern declarations from expensemate.h to access this state. */
Category categories[MAX_CATEGORIES];
int category_count = 0;
Budget budgets[MAX_BUDGETS];
int budget_count = 0;
Transaction *transaction_head = NULL;
int next_transaction_id = 1;
int next_category_id = 1;

/* Display the main menu and route each choice to the correct module. */
void main_menu(void)
{
    int choice;
    int changed;

    do {
        printf("\n===============================================\n");
        printf("                 EXPENSEMATE                   \n");
        printf("        Personal income and expense tracker    \n");
        printf("===============================================\n");
        printf("1. Add transaction\n");
        printf("2. Modify transaction\n");
        printf("3. Delete transaction\n");
        printf("4. Display transaction history\n");
        printf("5. Search and filter transactions\n");
        printf("6. Category management\n");
        printf("7. Financial summary\n");
        printf("8. Statistics\n");
        printf("9. Monthly budget management\n");
        printf("10. Save data now\n");
        printf("0. Save and exit\n");

        if (!read_int_range("Your choice: ", 0, 10, &choice)) {
            printf("\nInput closed. Saving before exit.\n");
            break;
        }

        changed = 0;
        switch (choice) {
            case 1:
                changed = add_transaction();
                break;
            case 2:
                changed = modify_transaction();
                break;
            case 3:
                changed = delete_transaction();
                break;
            case 4:
                display_transactions();
                break;
            case 5:
                search_transactions();
                break;
            case 6:
                category_menu();
                break;
            case 7:
                display_financial_summary();
                break;
            case 8:
                statistics_menu();
                break;
            case 9:
                budget_menu();
                break;
            case 10:
                save_all_data();
                break;
            case 0:
                printf("Saving ExpenseMate data...\n");
                break;
        }

        /* Persist each successful transaction change immediately.  This
         * reduces the chance of losing work if the program closes unexpectedly. */
        if (changed) {
            save_all_data();
        }
    } while (choice != 0);
}


/* Load saved data, run the menu, save changes, and release allocated memory. */
int main(void)
{
    printf("Loading ExpenseMate data...\n");
    load_all_data();
    save_all_data();

    main_menu();

    /* Every dynamically allocated transaction node is released before exit. */
    save_all_data();
    free_transactions();
    printf("Thank you for using ExpenseMate. Goodbye!\n");
    return 0;
}

