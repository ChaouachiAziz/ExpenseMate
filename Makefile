CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = expensemate
SOURCES = main.c input.c categories.c transactions.c statistics.c budgets.c storage.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = expensemate.h input.h categories.h transactions.h statistics.h budgets.h storage.h

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
