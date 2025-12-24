# Personal Finance Manager

A command-line based personal finance management system written in C that helps one track their income and expenses efficiently.

## How to run
```
compile: gcc main.c finance.c file_io.c transaction.c -o finance_manager

execute: .\finance_manager.exe
```


## Usage

1. **Add Income**: Select option 1 to add an income transaction. Enter the amount, description, and category.

2. **Add Expense**: Select option 2 to add an expense transaction. Enter the amount, description, and category.

3. **View All Transactions**: Select option 3 to see all transactions.

4. **View Balance**: Select option 4 to see your total income, total expenses, and current balance.

5. **Delete Transaction**: Select option 5 to delete a transaction by its ID.

6. **Exit**: Select option 6 to save and exit the program.


## Project Structure

```
.
├── main.c              # Entry point and user interface
├── finance.c/h         # Core finance management logic
├── transaction.c/h     # Transaction data structure and operations
├── file_io.c/h         # File input/output operations
├── Makefile            # Build configuration
└── README.md           # This file
```
## Technical Details

- **Language**: C (C11 standard)
- **File I/O**: Binary file operations for data storage (reads from and writes to `finance_data.dat`)
- **Data Structures**: Uses structs to represent Transaction and FinanceManager
- **Modular Design**: Code is organized into separate files:
  
  **Source Files (.c)**
  - `main.c` - Entry point with menu system
  - `finance.c` - Core finance operations
  - `transaction.c` - Transaction display functions
  - `file_io.c` - File read/write operations
  
  **Header Files (.h)**
  - `finance.h` - Finance manager struct and function declarations
  - `transaction.h` - Transaction struct and function declarations
  - `file_io.h` - File I/O function declarations
  
  **Build Files**
  - `Makefile` - Build configuration
  - `README.md` - Project documentation
  - `Contributions.txt` - My Work


## Example categories to enter (for reference)

**Income Categories:**
- Salary
- Side Hustle
- Investment
- Other

**Expense Categories:**
- Food
- Travel
- Shopping
- Health
- Education
- Rent
- Misc


