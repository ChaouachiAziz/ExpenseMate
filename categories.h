#ifndef CATEGORIES_H
#define CATEGORIES_H
#include "expensemate.h"
void seed_default_categories(void);
int find_category_index(int category_id);
const char *category_name(int category_id);
int category_is_used(int category_id);
void display_categories(void);
int choose_category(int *category_id);
int add_category(void);
int rename_category(void);
int delete_category(void);
void category_menu(void);
#endif
