#ifndef INPUT_H
#define INPUT_H
#include "expensemate.h"
#include <stddef.h>
int read_line(const char *prompt, char *buffer, size_t size);
int read_nonempty_line(const char *prompt, char *buffer, size_t size);
int read_int(const char *prompt, int *value);
int read_int_range(const char *prompt, int minimum, int maximum, int *value);
int read_amount(const char *prompt, double *amount);
int read_date(const char *prompt, char date[DATE_LEN]);
int read_month(const char *prompt, char month[MONTH_LEN]);
int is_valid_date(const char *date);
int is_valid_month(const char *month);
void clean_field(char *text);
int same_text(const char *first, const char *second);
#endif
