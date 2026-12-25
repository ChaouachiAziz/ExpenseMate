/* Transaction management. Transactions are stored in a singly linked list. */
#include "transactions.h"
#include "categories.h"
#include "input.h"
#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

/* Find and return a transaction node by its ID. */
Transaction *find_transaction(int transaction_id)
{
    Transaction *current = transaction_head;

    /* Move from node to node until the wanted ID is found or the list ends. */
    while (current != NULL) {
        if (current->id == transaction_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}


/* Attach a newly allocated transaction node to the end of the list. */
void append_transaction(Transaction *new_node)
{
    Transaction *current;

    new_node->next = NULL;
    if (transaction_head == NULL) {
        /* The first node becomes the head of the list. */
        transaction_head = new_node;
        return;
    }

    /* Otherwise, follow next pointers to the last node and attach the new one. */
    current = transaction_head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}


/* Print the details of one transaction node. */
void display_transaction(const Transaction *transaction)
{
    printf("%-5d %-7s %-12.2f %-12s %-20s %s\n",
           transaction->id,
           transaction->type == 'I' ? "Income" : "Expense",
           transaction->amount,
           transaction->date,
           category_name(transaction->category_id),
           transaction->description);
}


/* Traverse the linked list and display all transactions. */
void display_transactions(void)
{
    Transaction *current;

    printf("\n--- Transaction history ---\n");
    printf("%-5s %-7s %-12s %-12s %-20s %s\n",
           "ID", "Type", "Amount", "Date", "Category", "Description");
    printf("-------------------------------------------------------------------------------\n");

    if (transaction_head == NULL) {
        printf("No transactions have been recorded.\n");
        return;
    }

    /* The traversal visits each list node exactly once. */
    for (current = transaction_head; current != NULL; current = current->next) {
        display_transaction(current);
    }
}


/* Collect transaction details, allocate a node, and insert it into the list. */
int add_transaction(void)
{
    Transaction *new_node;
    char type_input[INPUT_LEN];
    int category_id;

    if (category_count == 0) {
        printf("Add at least one category before recording a transaction.\n");
        return 0;
    }

    /* malloc reserves memory for one new node.  The pointer is checked before
     * it is used, and the node is later released when the transaction is deleted. */
    new_node = malloc(sizeof(Transaction));
    if (new_node == NULL) {
        printf("Not enough memory to add this transaction.\n");
        return 0;
    }

    if (!read_line("Type (I = income, E = expense): ", type_input, sizeof(type_input))) {
        free(new_node);
        return 0;
    }
    while (strlen(type_input) != 1 ||
           (toupper((unsigned char)type_input[0]) != 'I' &&
            toupper((unsigned char)type_input[0]) != 'E')) {
        printf("Enter I for income or E for expense.\n");
        if (!read_line("Type (I/E): ", type_input, sizeof(type_input))) {
            free(new_node);
            return 0;
        }
    }
    new_node->type = (char)toupper((unsigned char)type_input[0]);

    if (!read_amount("Amount: ", &new_node->amount) ||
        !read_date("Date (YYYY-MM-DD): ", new_node->date) ||
        !choose_category(&category_id) ||
        !read_nonempty_line("Description: ", new_node->description,
                            sizeof(new_node->description))) {
        free(new_node);
        return 0;
    }

    new_node->id = next_transaction_id++;
    new_node->category_id = category_id;
    new_node->next = NULL;
    append_transaction(new_node);

    printf("Transaction #%d added successfully.\n", new_node->id);
    return 1;
}


/* Find an existing node and update one of its fields. */
int modify_transaction(void)
{
    int transaction_id;
    int field_choice;
    int category_id;
    double amount;
    char date[DATE_LEN];
    char type_input[INPUT_LEN];
    char description[DESCRIPTION_LEN];
    Transaction *selected;

    if (transaction_head == NULL) {
        printf("There are no transactions to modify.\n");
        return 0;
    }

    display_transactions();
    if (!read_int("Enter the transaction ID to modify: ", &transaction_id)) {
        return 0;
    }
    selected = find_transaction(transaction_id);
    if (selected == NULL) {
        printf("Transaction not found.\n");
        return 0;
    }

    printf("\nSelected transaction:\n");
    display_transaction(selected);
    printf("\n1. Change type\n2. Change amount\n3. Change date\n");
    printf("4. Change category\n5. Change description\n0. Cancel\n");
    if (!read_int_range("Field to modify: ", 0, 5, &field_choice)) {
        return 0;
    }

    switch (field_choice) {
        case 1:
            if (!read_line("New type (I/E): ", type_input, sizeof(type_input))) {
                return 0;
            }
            while (strlen(type_input) != 1 ||
                   (toupper((unsigned char)type_input[0]) != 'I' &&
                    toupper((unsigned char)type_input[0]) != 'E')) {
                printf("Enter I or E.\n");
                if (!read_line("New type (I/E): ", type_input, sizeof(type_input))) {
                    return 0;
                }
            }
            selected->type = (char)toupper((unsigned char)type_input[0]);
            break;
        case 2:
            if (!read_amount("New amount: ", &amount)) {
                return 0;
            }
            selected->amount = amount;
            break;
        case 3:
            if (!read_date("New date (YYYY-MM-DD): ", date)) {
                return 0;
            }
            snprintf(selected->date, sizeof(selected->date), "%s", date);
            break;
        case 4:
            if (!choose_category(&category_id)) {
                return 0;
            }
            selected->category_id = category_id;
            break;
        case 5:
            if (!read_nonempty_line("New description: ", description,
                                    sizeof(description))) {
                return 0;
            }
            snprintf(selected->description, sizeof(selected->description), "%s",
                     description);
            break;
        case 0:
            printf("Modification cancelled.\n");
            return 0;
    }

    printf("Transaction updated successfully.\n");
    return 1;
}


/* Unlink a transaction node and release its memory. */
int delete_transaction(void)
{
    int transaction_id;
    Transaction **link_pointer;
    Transaction *removed;

    if (transaction_head == NULL) {
        printf("There are no transactions to delete.\n");
        return 0;
    }

    display_transactions();
    if (!read_int("Enter the transaction ID to delete: ", &transaction_id)) {
        return 0;
    }

    /* link_pointer points to the pointer that refers to the current node.
     * This can be the head pointer or a previous node's next field.  Using a
     * pointer-to-pointer makes deleting the first and later nodes consistent. */
    link_pointer = &transaction_head;
    while (*link_pointer != NULL && (*link_pointer)->id != transaction_id) {
        link_pointer = &((*link_pointer)->next);
    }

    if (*link_pointer == NULL) {
        printf("Transaction not found.\n");
        return 0;
    }

    removed = *link_pointer;
    *link_pointer = removed->next;  /* Bypass the node being removed. */
    free(removed);                  /* Release the node's allocated memory. */
    printf("Transaction deleted successfully.\n");
    return 1;
}


/* Release every remaining node before the application exits. */
void free_transactions(void)
{
    Transaction *current = transaction_head;

    while (current != NULL) {
        Transaction *next_node = current->next;
        free(current);
        current = next_node;
    }
    transaction_head = NULL;
}


/* Display transactions matching a selected date, category, or type. */
void search_transactions(void)
{
    int choice;
    int category_id;
    int found = 0;
    char date[DATE_LEN];
    char type_input[INPUT_LEN];
    char selected_type;
    Transaction *current;

    printf("\n--- Search transactions ---\n");
    printf("1. Exact date\n2. Category\n3. Type (income/expense)\n0. Return\n");
    if (!read_int_range("Choice: ", 0, 3, &choice) || choice == 0) {
        return;
    }

    if (choice == 1 && !read_date("Date (YYYY-MM-DD): ", date)) {
        return;
    }
    if (choice == 2 && !choose_category(&category_id)) {
        return;
    }
    if (choice == 3) {
        if (!read_line("Type (I/E): ", type_input, sizeof(type_input))) {
            return;
        }
        while (strlen(type_input) != 1 ||
               (toupper((unsigned char)type_input[0]) != 'I' &&
                toupper((unsigned char)type_input[0]) != 'E')) {
            printf("Enter I or E.\n");
            if (!read_line("Type (I/E): ", type_input, sizeof(type_input))) {
                return;
            }
        }
        selected_type = (char)toupper((unsigned char)type_input[0]);
    }

    printf("\nMatching transactions:\n");
    printf("%-5s %-7s %-12s %-12s %-20s %s\n",
           "ID", "Type", "Amount", "Date", "Category", "Description");
    printf("-------------------------------------------------------------------------------\n");

    for (current = transaction_head; current != NULL; current = current->next) {
        int matches = 0;
        if (choice == 1 && strcmp(current->date, date) == 0) {
            matches = 1;
        } else if (choice == 2 && current->category_id == category_id) {
            matches = 1;
        } else if (choice == 3 && current->type == selected_type) {
            matches = 1;
        }

        if (matches) {
            display_transaction(current);
            found++;
        }
    }

    if (found == 0) {
        printf("No transactions matched your search.\n");
    } else {
        printf("%d matching transaction(s).\n", found);
    }
}


