
#ifndef STORAGE_H
#define STORAGE_H

#include "medicine.h"

// Load records from the file
void loadMedicines();

// Save all medicine records
void saveMedicines();

// Save a newly added medicine
void saveNewMedicine();

void backupMedicines();
void restoreMedicines();
#endif
