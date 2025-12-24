#include "finance.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_CATEGORY_SUMMARIES 50
#define RANGE_BUCKETS 6

typedef struct {
    char category[MAX_CATEGORY_LEN];
    double total;
    int count;
} CategorySummary;

typedef struct {
    double min;
    double max;
    char label[20];
    double total;
    int count;
} RangeBucket;

static void analyze_expenses_by_category(const FinanceManager* fm);
static void analyze_expenses_by_range(const FinanceManager* fm);

void init_finance_manager(FinanceManager* fm) {
    fm->count = 0;
    fm->total_income = 0.0;
    fm->total_expense = 0.0;
    memset(fm->transactions, 0, sizeof(fm->transactions));
}

int add_transaction(FinanceManager* fm, TransactionType type, double amount,
                    const char* desc, const char* category) {
    // check if we have space
    if (fm->count >= MAX_TRANSACTIONS) {
        return 0;
    }
    
    // add new transaction
    int pos = fm->count;
    fm->transactions[pos].id = pos + 1; // simple ID: 1, 2, 3...
    fm->transactions[pos].type = type;
    fm->transactions[pos].amount = amount;
    strcpy(fm->transactions[pos].description, desc); // simple copy
    strcpy(fm->transactions[pos].category, category);
    fm->transactions[pos].date = time(NULL);
    
    // update totals
    if (type == INCOME) {
        fm->total_income = fm->total_income + amount;
    } else {
        fm->total_expense = fm->total_expense + amount;
    }
    
    fm->count++;
    return 1;
}

int delete_transaction(FinanceManager* fm, int id) {
    int index = -1;
    int i;
    
    // find the transaction
    for (i = 0; i < fm->count; i++) {
        if (fm->transactions[i].id == id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        return 0; // not found
    }
    
    // update totals
    if (fm->transactions[index].type == INCOME) {
        fm->total_income = fm->total_income - fm->transactions[index].amount;
    } else {
        fm->total_expense = fm->total_expense - fm->transactions[index].amount;
    }
    
    // shift remaining transactions
    for (i = index; i < fm->count - 1; i++) {
        fm->transactions[i] = fm->transactions[i + 1];
    }
    
    fm->count--;
    return 1;
}

void display_all_transactions(const FinanceManager* fm) {
    if (fm->count == 0) {
        printf("No transactions found.\n");
        return;
    }
    
    printf("\n=== All Transactions ===\n");
    printf("ID    | Type     | Amount       | Category            | Description              | Date\n");
    printf("----------------------------------------------------------------------------------------\n");
    
    int i;
    for (i = 0; i < fm->count; i++) {
        print_transaction(&(fm->transactions[i]));
    }
    
    printf("----------------------------------------------------------------------------------------\n");
}

void display_balance(const FinanceManager* fm) {
    printf("\n=== Account Balance ===\n");
    printf("Total Income:    $%.2f\n", fm->total_income);
    printf("Total Expenses:  $%.2f\n", fm->total_expense);
    printf("Current Balance: $%.2f\n", calculate_balance(fm));
    printf("========================\n");
}


double calculate_balance(const FinanceManager* fm) {
    return fm->total_income - fm->total_expense;
}

void show_expense_analysis(const FinanceManager* fm) {
    int choice;

    printf("\n=== Expense Analysis ===\n");
    printf("1. Sort by category totals\n");
    printf("2. Sort by expense ranges\n");
    printf("3. Back to main menu\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            analyze_expenses_by_category(fm);
            break;
        case 2:
            analyze_expenses_by_range(fm);
            break;
        default:
            printf("Returning to the main menu.\n");
            break;
    }
}

static void analyze_expenses_by_category(const FinanceManager* fm) {
    CategorySummary summaries[MAX_CATEGORY_SUMMARIES];
    int summary_count = 0;

    int i;
    for (i = 0; i < MAX_CATEGORY_SUMMARIES; ++i) {
        summaries[i].category[0] = '\0';
        summaries[i].total = 0.0;
        summaries[i].count = 0;
    }

    for (i = 0; i < fm->count; ++i) {
        const Transaction* current = &(fm->transactions[i]);
        if (current->type != EXPENSE) {
            continue;
        }

        int found_index = -1;
        int j;
        for (j = 0; j < summary_count; ++j) {
            if (strcmp(summaries[j].category, current->category) == 0) {
                found_index = j;
                break;
            }
        }

        if (found_index == -1 && summary_count < MAX_CATEGORY_SUMMARIES) {
            found_index = summary_count;
            strncpy(summaries[found_index].category, current->category, MAX_CATEGORY_LEN - 1);
            summaries[found_index].category[MAX_CATEGORY_LEN - 1] = '\0';
            summary_count++;
        }

        if (found_index != -1) {
            summaries[found_index].total += current->amount;
            summaries[found_index].count += 1;
        }
    }

    if (summary_count == 0) {
        printf("\nNo expense data available for analysis.\n");
        return;
    }

    int pass, comp;
    for (pass = 0; pass < summary_count - 1; ++pass) {
        for (comp = 0; comp < summary_count - pass - 1; ++comp) {
            if (summaries[comp].total < summaries[comp + 1].total) {
                CategorySummary temp = summaries[comp];
                summaries[comp] = summaries[comp + 1];
                summaries[comp + 1] = temp;
            }
        }
    }

    printf("\n====================================================================\n");
    printf("| %-3s | %-22s | %-10s | %-14s |\n", "No", "Category", "Entries", "Total Spent");
    printf("--------------------------------------------------------------------\n");
    for (i = 0; i < summary_count; ++i) {
        printf("| %-3d | %-22s | %-10d | %-14.2f |\n",
               i + 1,
               summaries[i].category,
               summaries[i].count,
               summaries[i].total);
    }
    printf("====================================================================\n");
}

static void analyze_expenses_by_range(const FinanceManager* fm) {
    RangeBucket buckets[RANGE_BUCKETS] = {
        {0.0, 99.99, "0 - 99", 0.0, 0},
        {100.0, 199.99, "100 - 199", 0.0, 0},
        {200.0, 299.99, "200 - 299", 0.0, 0},
        {300.0, 399.99, "300 - 399", 0.0, 0},
        {400.0, 499.99, "400 - 499", 0.0, 0},
        {500.0, -1.0, "500+", 0.0, 0}
    };

    int has_expense = 0;
    int i, j;
    for (i = 0; i < fm->count; ++i) {
        const Transaction* current = &(fm->transactions[i]);
        if (current->type != EXPENSE) {
            continue;
        }

        has_expense = 1;
        for (j = 0; j < RANGE_BUCKETS; ++j) {
            int in_bucket = 0;
            if (buckets[j].max < 0 && current->amount >= buckets[j].min) {
                in_bucket = 1;
            } else if (current->amount >= buckets[j].min && current->amount <= buckets[j].max) {
                in_bucket = 1;
            }

            if (in_bucket) {
                buckets[j].total += current->amount;
                buckets[j].count += 1;
                break;
            }
        }
    }

    if (!has_expense) {
        printf("\nNo expenses recorded yet, so range analysis is empty.\n");
        return;
    }

    for (i = 0; i < RANGE_BUCKETS - 1; ++i) {
        for (j = 0; j < RANGE_BUCKETS - i - 1; ++j) {
            if (buckets[j].total < buckets[j + 1].total) {
                RangeBucket temp = buckets[j];
                buckets[j] = buckets[j + 1];
                buckets[j + 1] = temp;
            }
        }
    }

    printf("\n========================================================\n");
    printf("| %-10s | %-10s | %-20s |\n", "Range", "Entries", "Total Spent");
    printf("--------------------------------------------------------\n");
    for (i = 0; i < RANGE_BUCKETS; ++i) {
        if (buckets[i].count == 0) {
            continue;
        }
        printf("| %-10s | %-10d | %-20.2f |\n",
               buckets[i].label,
               buckets[i].count,
               buckets[i].total);
    }
    printf("========================================================\n");
}

