#ifndef STORAGE_H
#define STORAGE_H
#include "expensemate.h"
int save_categories(void);
int save_transactions(void);
int save_budgets(void);
void save_all_data(void);
void load_categories(void);
void load_transactions(void);
void load_budgets(void);
void load_all_data(void);
#endif
