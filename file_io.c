#include "file_io.h"
#include <stdio.h>

static void create_sample_file(FinanceManager* fm, const char* filename);

int save_to_file(const FinanceManager* fm, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        return 0;
    }
    
    // save count
    fwrite(&(fm->count), sizeof(int), 1, file);
    
    // save totals
    fwrite(&(fm->total_income), sizeof(double), 1, file);
    fwrite(&(fm->total_expense), sizeof(double), 1, file);
    
    // save all transactions
    fwrite(fm->transactions, sizeof(Transaction), fm->count, file);
    
    fclose(file);
    return 1;
}

int load_from_file(FinanceManager* fm, const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        create_sample_file(fm, filename);
        return 1;
    }
    
    // read count
    fread(&(fm->count), sizeof(int), 1, file);
    
    // read totals
    fread(&(fm->total_income), sizeof(double), 1, file);
    fread(&(fm->total_expense), sizeof(double), 1, file);
    
    // read all transactions
    fread(fm->transactions, sizeof(Transaction), fm->count, file);
    
    fclose(file);
    return 1;
}

static void create_sample_file(FinanceManager* fm, const char* filename) {
    init_finance_manager(fm);

    add_transaction(fm, INCOME, 1200.0, "Monthly stipend", "Allowance");
    add_transaction(fm, INCOME, 300.0, "Tutoring gig", "Side Hustle");
    add_transaction(fm, EXPENSE, 80.0, "Snacks with friends", "Food");
    add_transaction(fm, EXPENSE, 250.0, "Semester books", "Education");
    add_transaction(fm, EXPENSE, 420.0, "New headphones", "Gadgets");

    save_to_file(fm, filename);
}


