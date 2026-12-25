#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H
#include "expensemate.h"
Transaction *find_transaction(int transaction_id);
void append_transaction(Transaction *new_node);
void display_transaction(const Transaction *transaction);
void display_transactions(void);
int add_transaction(void);
int modify_transaction(void);
int delete_transaction(void);
void free_transactions(void);
void search_transactions(void);
#endif
