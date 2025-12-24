#ifndef FILE_IO_H
#define FILE_IO_H

#include "finance.h"

// Function prototypes
int save_to_file(const FinanceManager* fm, const char* filename);
int load_from_file(FinanceManager* fm, const char* filename);

#endif

