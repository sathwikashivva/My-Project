
#include <stdio.h>
#include "medicine.h"
#include "storage.h"

// Global medicine records
struct Medicine medicines[MAX_MEDICINES];

int medicineCount = 0;


// Load medicines from file
void loadMedicines()
{
    FILE *fp;

    fp = fopen("data/medicines.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo existing medicine records found.\n");
        return;
    }

    medicineCount = 0;

    while (medicineCount < MAX_MEDICINES &&
           fread(&medicines[medicineCount],
                 sizeof(struct Medicine), 1, fp) == 1)
    {
        medicineCount++;
    }

    fclose(fp);

    printf("\n%d medicine records loaded successfully!\n",
           medicineCount);
}


// Save all medicine records
void saveMedicines()
{

    FILE *fp;
    size_t recordsWritten;

    fp = fopen("data/medicines.dat", "wb");

    if (fp == NULL)
    {
        printf("\nError: Unable to save medicine records!\n");
        return;
    }

    recordsWritten = fwrite(
        medicines,
        sizeof(struct Medicine),
        medicineCount,
        fp
    );

    if (recordsWritten != (size_t)medicineCount)
    {
        printf("\nError: Medicine records were not saved completely!\n");
        fclose(fp);
        return;
    }

    if (fclose(fp) != 0)
    {
        printf("\nError: Unable to close medicine data file!\n");
        return;
    }

    printf("\nMedicine records saved successfully!\n");
}
 


// Save newly added medicine
void saveNewMedicine()
{
    FILE *fp;

    fp = fopen("data/medicines.dat", "ab");

    if (fp == NULL)
    {
        printf("\nError: Unable to save new medicine!\n");
        return;
    }

    fwrite(&medicines[medicineCount - 1],
           sizeof(struct Medicine), 1, fp);

    fclose(fp);
}

void backupMedicines()
{
    FILE *source;
    FILE *backup;
    int ch;

    source = fopen("data/medicines.dat", "rb");

    if (source == NULL)
    {
        printf("\nNo medicine data available to back up!\n");
        return;
    }

    backup = fopen("data/medicines_backup.dat", "wb");

    if (backup == NULL)
    {
        printf("\nUnable to create backup file!\n");
        fclose(source);
        return;
    }

    while ((ch = fgetc(source)) != EOF)
    {
        if (fputc(ch, backup) == EOF)
        {
            printf("\nError while writing backup!\n");
            fclose(source);
            fclose(backup);
            return;
        }
    }

    fclose(source);
    fclose(backup);

    printf("\nMedicine data backed up successfully!\n");
    printf("Backup location: data/medicines_backup.dat\n");
}

void restoreMedicines()
{
    FILE *backup;
    FILE *original;
    int ch;

    backup = fopen("data/medicines_backup.dat", "rb");

    if (backup == NULL)
    {
        printf("\nNo backup file found!\n");
        return;
    }

    original = fopen("data/medicines.dat", "wb");

    if (original == NULL)
    {
        printf("\nUnable to restore medicine data!\n");
        fclose(backup);
        return;
    }

    while ((ch = fgetc(backup)) != EOF)
    {
        if (fputc(ch, original) == EOF)
        {
            printf("\nError while restoring backup!\n");
            fclose(backup);
            fclose(original);
            return;
        }
    }

    fclose(backup);
    fclose(original);

    loadMedicines();

    printf("\nMedicine data restored successfully!\n");
    printf("Restored from: data/medicines_backup.dat\n");
}
