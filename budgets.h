#ifndef BUDGETS_H
#define BUDGETS_H
#include "expensemate.h"
double expenses_for_category_month(int category_id, const char *month);
int find_budget_index(int category_id, const char *month);
int set_budget(void);
int delete_budget(void);
void display_budgets(void);
void budget_menu(void);
#endif
