/* Category management. Categories are stored in a fixed-size array. */
#include "categories.h"
#include "transactions.h"
#include "budgets.h"
#include "input.h"
#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

/* Create the standard categories when no saved categories exist. */
void seed_default_categories(void)
{
    const char *default_names[] = {
        "Food", "Transportation", "Housing", "Entertainment", "Health"
    };
    int index;
    int number_of_defaults = (int)(sizeof(default_names) / sizeof(default_names[0]));

    for (index = 0; index < number_of_defaults && index < MAX_CATEGORIES; index++) {
        categories[index].id = next_category_id++;
        snprintf(categories[index].name, sizeof(categories[index].name), "%s",
                 default_names[index]);
        category_count++;
    }
}


/* Find the array position of a category using its ID. */
int find_category_index(int category_id)
{
    int index;

    for (index = 0; index < category_count; index++) {
        if (categories[index].id == category_id) {
            return index;
        }
    }
    return -1;
}


/* Return the display name for a category ID. */
const char *category_name(int category_id)
{
    int index = find_category_index(category_id);
    return index >= 0 ? categories[index].name : "Unknown category";
}


/* Check whether transactions or budgets still refer to a category. */
int category_is_used(int category_id)
{
    Transaction *current;
    int index;

    for (current = transaction_head; current != NULL; current = current->next) {
        if (current->category_id == category_id) {
            return 1;
        }
    }

    for (index = 0; index < budget_count; index++) {
        if (budgets[index].category_id == category_id) {
            return 1;
        }
    }
    return 0;
}


/* Display all categories currently stored in the array. */
void display_categories(void)
{
    int index;

    printf("\n--- Categories ---\n");
    if (category_count == 0) {
        printf("No categories available.\n");
        return;
    }

    printf("%-6s %s\n", "ID", "Name");
    printf("--------------------------\n");
    for (index = 0; index < category_count; index++) {
        printf("%-6d %s\n", categories[index].id, categories[index].name);
    }
}


/* Ask the user to select an existing category ID. */
int choose_category(int *category_id)
{
    int selected_id;

    if (category_count == 0) {
        printf("There are no categories. Add a category first.\n");
        return 0;
    }

    display_categories();
    while (read_int("Enter the category ID: ", &selected_id)) {
        if (find_category_index(selected_id) >= 0) {
            *category_id = selected_id;
            return 1;
        }
        printf("That category ID does not exist.\n");
    }
    return 0;
}


/* Validate a new name and append a category to the array. */
int add_category(void)
{
    char name[CATEGORY_NAME_LEN];
    int index;

    if (category_count >= MAX_CATEGORIES) {
        printf("The category limit (%d) has been reached.\n", MAX_CATEGORIES);
        return 0;
    }
    if (!read_nonempty_line("New category name: ", name, sizeof(name))) {
        return 0;
    }

    for (index = 0; index < category_count; index++) {
        if (same_text(categories[index].name, name)) {
            printf("A category with that name already exists.\n");
            return 0;
        }
    }

    categories[category_count].id = next_category_id++;
    snprintf(categories[category_count].name, sizeof(categories[category_count].name),
             "%s", name);
    category_count++;
    printf("Category added successfully.\n");
    return 1;
}


/* Change a category name without changing its ID. */
int rename_category(void)
{
    int category_id;
    int selected_index;
    int index;
    char new_name[CATEGORY_NAME_LEN];

    if (!choose_category(&category_id)) {
        return 0;
    }
    if (!read_nonempty_line("New name: ", new_name, sizeof(new_name))) {
        return 0;
    }

    for (index = 0; index < category_count; index++) {
        if (same_text(categories[index].name, new_name) &&
            categories[index].id != category_id) {
            printf("Another category already uses that name.\n");
            return 0;
        }
    }

    selected_index = find_category_index(category_id);
    if (selected_index < 0) {
        return 0;
    }
    snprintf(categories[selected_index].name, sizeof(categories[selected_index].name),
             "%s", new_name);
    printf("Category renamed successfully.\n");
    return 1;
}


/* Delete an unused category and close the gap in the array. */
int delete_category(void)
{
    int category_id;
    int selected_index;
    int index;

    if (!choose_category(&category_id)) {
        return 0;
    }

    if (category_is_used(category_id)) {
        printf("This category is used by a transaction or budget.\n");
        printf("Delete or reassign those records before deleting the category.\n");
        return 0;
    }

    selected_index = find_category_index(category_id);
    if (selected_index < 0) {
        return 0;
    }

    /* Shift later array elements left to fill the deleted position. */
    for (index = selected_index; index < category_count - 1; index++) {
        categories[index] = categories[index + 1];
    }
    category_count--;
    printf("Category deleted successfully.\n");
    return 1;
}


/* Display and handle the category-management submenu. */
void category_menu(void)
{
    int choice;
    int changed;

    do {
        printf("\n========== CATEGORY MANAGEMENT ==========\n");
        printf("1. Display categories\n");
        printf("2. Add category\n");
        printf("3. Rename category\n");
        printf("4. Delete category\n");
        printf("0. Return to main menu\n");

        if (!read_int_range("Choice: ", 0, 4, &choice)) {
            return;
        }

        changed = 0;
        switch (choice) {
            case 1:
                display_categories();
                break;
            case 2:
                changed = add_category();
                break;
            case 3:
                changed = rename_category();
                break;
            case 4:
                changed = delete_category();
                break;
            case 0:
                break;
        }
        if (changed) {
            save_all_data();
        }
    } while (choice != 0);
}


