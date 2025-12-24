#include "transaction.h"
#include <stdio.h>
#include <time.h>

void print_transaction(const Transaction* t) {
    char date_str[50];
    struct tm* timeinfo = localtime(&(t->date));
    strftime(date_str, sizeof(date_str), "%Y-%m-%d", timeinfo);
    
    printf("%-5d | %-8s | $%10.2f | %-20s | %-25s | %s\n",
           t->id,
           (t->type == INCOME) ? "Income" : "Expense",
           t->amount,
           t->category,
           t->description,
           date_str);
}


