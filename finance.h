#ifndef FINANCE_H
#define FINANCE_H

#include "transaction.h"

#define MAX_TRANSACTIONS 1000
#define FILENAME "finance_data.dat"

typedef struct {
    double amount;
    char description[MAX_DESC_LEN];
    char category[MAX_CATEGORY_LEN];
} IncomeEntry;

typedef struct {
    double amount;
    char description[MAX_DESC_LEN];
    char category[MAX_CATEGORY_LEN];
} ExpenseEntry;

typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    int count;
    double total_income;
    double total_expense;
} FinanceManager;

// Function prototypes
void init_finance_manager(FinanceManager* fm);
int add_transaction(FinanceManager* fm, TransactionType type, double amount,
                    const char* desc, const char* category);
int delete_transaction(FinanceManager* fm, int id);
void display_all_transactions(const FinanceManager* fm);
void display_balance(const FinanceManager* fm);
double calculate_balance(const FinanceManager* fm);
void show_expense_analysis(const FinanceManager* fm);

#endif

