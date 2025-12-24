#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <time.h>

#define MAX_DESC_LEN 100
#define MAX_CATEGORY_LEN 30

typedef enum {
    INCOME,
    EXPENSE
} TransactionType;

typedef struct {
    int id;
    TransactionType type;
    double amount;
    char description[MAX_DESC_LEN];
    char category[MAX_CATEGORY_LEN];
    time_t date;
} Transaction;

// Function prototypes
void print_transaction(const Transaction* t);

#endif

