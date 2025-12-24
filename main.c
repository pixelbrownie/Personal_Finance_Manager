#include <stdio.h>
#include "finance.h"
#include "file_io.h"

void print_menu(void) {
    printf("\n========================================\n");
    printf("    PERSONAL FINANCE MANAGER\n");
    printf("========================================\n");
    printf("1. Add Income Transaction\n");
    printf("2. Add Expense Transaction\n");
    printf("3. View All Transactions\n");
    printf("4. View Account Balance\n");
    printf("5. Delete Transaction\n");
    printf("6. Expense Analysis\n");
    printf("7. Exit\n");
    printf("========================================\n");
}

void add_income(FinanceManager* fm) {
    IncomeEntry entry;
    
    printf("\n=== Add Income Transaction ===\n");
    printf("Enter amount: $");
    scanf("%lf", &(entry.amount));
    
    printf("Enter description: ");
    scanf(" %[^\n]", entry.description);
    
    printf("Enter category: ");
    scanf(" %[^\n]", entry.category);
    
    add_transaction(fm, INCOME, entry.amount, entry.description, entry.category);
    save_to_file(fm, FILENAME);
    printf("Transaction added!\n");
}

void add_expense(FinanceManager* fm) {
    ExpenseEntry entry;
    
    printf("\n=== Add Expense Transaction ===\n");
    printf("Enter amount: $");
    scanf("%lf", &(entry.amount));
    
    printf("Enter description: ");
    scanf(" %[^\n]", entry.description);
    
    printf("Enter category: ");
    scanf(" %[^\n]", entry.category);
    
    add_transaction(fm, EXPENSE, entry.amount, entry.description, entry.category);
    save_to_file(fm, FILENAME);
    printf("Transaction added!\n");
}

void delete_trans(FinanceManager* fm) {
    int id;
    
    display_all_transactions(fm);
    printf("\nEnter transaction ID to delete: ");
    scanf("%d", &id);
    
    if (delete_transaction(fm, id) == 1) {
        save_to_file(fm, FILENAME);
        printf("Transaction deleted!\n");
    } else {
        printf("Transaction not found.\n");
    }
}


int main(void) {
    FinanceManager fm;
    int choice;
    
    init_finance_manager(&fm);
    load_from_file(&fm, FILENAME);
    
    printf("Welcome to Personal Finance Manager!\n");
    
    while (1) {
        print_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                add_income(&fm);
                break;
            case 2:
                add_expense(&fm);
                break;
            case 3:
                display_all_transactions(&fm);
                break;
            case 4:
                display_balance(&fm);
                break;
            case 5:
                delete_trans(&fm);
                break;
            case 6:
                show_expense_analysis(&fm);
                break;
            case 7:
                save_to_file(&fm, FILENAME);
                printf("Thank you! Data saved.\n");
                return 0;
            default:
                printf("Invalid choice!\n");
                break;
        }
    }
    
    return 0;
}

