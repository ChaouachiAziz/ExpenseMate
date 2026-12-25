/* Input and validation helpers. This module reads and validates keyboard input. */
#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

/* Read one line of keyboard input and discard any excess characters. */
int read_line(const char *prompt, char *buffer, size_t size)
{
    size_t length;
    int character;

    if (size == 0) {
        return 0;
    }

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        /* Distinguish an exactly full input from an overlong one.  In either
         * case, consume the newline; reject the value if extra characters exist. */
        character = getchar();
        if (character != '\n' && character != EOF) {
            while (character != '\n' && character != EOF) {
                character = getchar();
            }
            buffer[0] = '\0';
            printf("Input is too long. Please try again.\n");
        }
    }

    clean_field(buffer);
    return 1;
}


/* Keep reading until the user enters a non-empty text value. */
int read_nonempty_line(const char *prompt, char *buffer, size_t size)
{
    while (read_line(prompt, buffer, size)) {
        if (buffer[0] != '\0') {
            return 1;
        }
        printf("This field cannot be empty.\n");
    }
    return 0;
}


/* Read and validate a complete integer value. */
int read_int(const char *prompt, int *value)
{
    char line[INPUT_LEN];
    char *end_pointer;
    long parsed_value;

    while (read_line(prompt, line, sizeof(line))) {
        if (line[0] == '\0') {
            printf("Please enter a whole number.\n");
            continue;
        }

        parsed_value = strtol(line, &end_pointer, 10);
        if (end_pointer == line) {
            printf("Invalid number. Please try again.\n");
            continue;
        }
        while (isspace((unsigned char)*end_pointer)) {
            end_pointer++;
        }

        if (*end_pointer != '\0' || parsed_value < INT_MIN ||
            parsed_value > INT_MAX) {
            printf("Invalid number. Please try again.\n");
            continue;
        }

        *value = (int)parsed_value;
        return 1;
    }

    return 0;
}


/* Read an integer and make sure it falls inside the allowed range. */
int read_int_range(const char *prompt, int minimum, int maximum, int *value)
{
    while (read_int(prompt, value)) {
        if (*value >= minimum && *value <= maximum) {
            return 1;
        }
        printf("Please enter a value between %d and %d.\n", minimum, maximum);
    }
    return 0;
}


/* Read a positive monetary amount. */
int read_amount(const char *prompt, double *amount)
{
    char line[INPUT_LEN];
    char *end_pointer;
    double parsed_value;

    while (read_line(prompt, line, sizeof(line))) {
        if (line[0] == '\0') {
            printf("Please enter an amount.\n");
            continue;
        }

        parsed_value = strtod(line, &end_pointer);
        while (isspace((unsigned char)*end_pointer)) {
            end_pointer++;
        }

        if (end_pointer == line || *end_pointer != '\0' ||
            !(parsed_value > 0.0) || parsed_value > 1000000000.0) {
            printf("Invalid amount. Enter a positive number.\n");
            continue;
        }

        *amount = parsed_value;
        return 1;
    }

    return 0;
}


/* Check that a date is valid and follows YYYY-MM-DD. */
int is_valid_date(const char *date)
{
    int year;
    int month;
    int day;
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int leap_year;

    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-') {
        return 0;
    }
    if (!isdigit((unsigned char)date[0]) || !isdigit((unsigned char)date[1]) ||
        !isdigit((unsigned char)date[2]) || !isdigit((unsigned char)date[3]) ||
        !isdigit((unsigned char)date[5]) || !isdigit((unsigned char)date[6]) ||
        !isdigit((unsigned char)date[8]) || !isdigit((unsigned char)date[9])) {
        return 0;
    }

    year = (date[0] - '0') * 1000 + (date[1] - '0') * 100 +
           (date[2] - '0') * 10 + (date[3] - '0');
    month = (date[5] - '0') * 10 + (date[6] - '0');
    day = (date[8] - '0') * 10 + (date[9] - '0');

    if (year < 1900 || year > 9999 || month < 1 || month > 12) {
        return 0;
    }

    leap_year = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    if (leap_year) {
        days_in_month[1] = 29;
    }

    return day >= 1 && day <= days_in_month[month - 1];
}


/* Read a date and repeat until it is valid. */
int read_date(const char *prompt, char date[DATE_LEN])
{
    while (read_line(prompt, date, DATE_LEN)) {
        if (is_valid_date(date)) {
            return 1;
        }
        printf("Invalid date. Use a real date in YYYY-MM-DD format.\n");
    }
    return 0;
}


/* Check that a month follows YYYY-MM and has a valid month number. */
int is_valid_month(const char *month)
{
    int year;
    int month_number;

    if (strlen(month) != 7 || month[4] != '-') {
        return 0;
    }
    if (!isdigit((unsigned char)month[0]) || !isdigit((unsigned char)month[1]) ||
        !isdigit((unsigned char)month[2]) || !isdigit((unsigned char)month[3]) ||
        !isdigit((unsigned char)month[5]) || !isdigit((unsigned char)month[6])) {
        return 0;
    }

    year = (month[0] - '0') * 1000 + (month[1] - '0') * 100 +
           (month[2] - '0') * 10 + (month[3] - '0');
    month_number = (month[5] - '0') * 10 + (month[6] - '0');
    return year >= 1900 && year <= 9999 && month_number >= 1 && month_number <= 12;
}


/* Read a month and repeat until it is valid. */
int read_month(const char *prompt, char month[MONTH_LEN])
{
    while (read_line(prompt, month, MONTH_LEN)) {
        if (is_valid_month(month)) {
            return 1;
        }
        printf("Invalid month. Use YYYY-MM, for example 2026-12.\n");
    }
    return 0;
}


/* Replace the file separator in user-entered text. */
void clean_field(char *text)
{
    size_t index;

    for (index = 0; text[index] != '\0'; index++) {
        if (text[index] == '|') {
            text[index] = '/';
        }
    }
}


/* Compare two strings without distinguishing uppercase and lowercase. */
int same_text(const char *first, const char *second)
{
    while (*first != '\0' && *second != '\0') {
        if (tolower((unsigned char)*first) != tolower((unsigned char)*second)) {
            return 0;
        }
        first++;
        second++;
    }
    return *first == '\0' && *second == '\0';
}


