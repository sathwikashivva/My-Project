
#include <stdio.h>
#include <stdlib.h>

#include "medicine.h"
#include "storage.h"
#include "ui.h"

int main()
{
    int choice;

    loadMedicines();

    while (1)
    {
        displayHeader();
        displayDashboard();
        displayMenu();

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                addMedicine();
                break;

            case 2:
                viewMedicines();
                break;

            case 3:
                searchMedicine();
                break;

            case 4:
                updateMedicine();
                break;

            case 5:
                deleteMedicine();
                break;

            case 6:
                checkExpiry();
                break;

            case 7:
                checkLowStock();
                break;

            case 8:
                sellMedicine();
                break;

            case 9:
                viewSalesHistory();
                break;

            case 10:
                exportSalesReport();
                break;

            case 11:
                backupMedicines();
                break;

            case 12:
                restoreMedicines();
                break;

            case 13:
                printf("\n");
                displayHeader();
                printf("\nThank you for using MediAlert!\n");
                printf("Smart Medicine Monitoring System\n");
                return 0;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

        printf("\nPress Enter to continue...");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        getchar();
    }

    return 0;
}
