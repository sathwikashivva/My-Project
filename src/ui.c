
#include <stdio.h>
#include <time.h>

#include "medicine.h"
#include "ui.h"

#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

void displayLine()
{
    printf("====================================================\n");
}

void displayHeader()
{
    displayLine();

    printf(CYAN BOLD);
    printf("                 MEDIALERT SYSTEM\n");
    printf("          SMART MEDICINE MONITORING\n");
    printf("             PHARMACY MANAGEMENT\n");
    printf(RESET);

    displayLine();
}

int dashboardExpiringSoon(const char date[])
{
    int day, month, year;
    struct tm expiry = {0};
    struct tm today = {0};

    time_t now = time(NULL);
    time_t expiryTime, todayTime;
    struct tm *current = localtime(&now);

    if (!isValidDate(date) || current == NULL)
        return 0;

    sscanf(date, "%2d-%2d-%4d", &day, &month, &year);

    today = *current;
    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;

    expiry.tm_mday = day;
    expiry.tm_mon = month - 1;
    expiry.tm_year = year - 1900;
    expiry.tm_isdst = -1;

    todayTime = mktime(&today);
    expiryTime = mktime(&expiry);

    if (todayTime == (time_t)-1 ||
        expiryTime == (time_t)-1)
        return 0;

    double days = difftime(expiryTime, todayTime) / 86400.0;

    return days >= 0 && days <= EXPIRY_ALERT_DAYS;
}

void displayDashboard()
{
    int i;
    int totalQuantity = 0;
    int lowStock = 0;
    int expired = 0;
    int expiringSoon = 0;
    int safe = 0;

    for (i = 0; i < medicineCount; i++)
    {
        totalQuantity += medicines[i].quantity;

        if (medicines[i].quantity <= LOW_STOCK_LIMIT)
            lowStock++;

        int status = isMedicineExpired(medicines[i].expiryDate);

        if (status == 1)
            expired++;
        else if (status == 0)
        {
            if (dashboardExpiringSoon(medicines[i].expiryDate))
                expiringSoon++;
            else
                safe++;
        }
    }

    printf("\n");
    printf(BOLD "              INVENTORY DASHBOARD\n" RESET);
    displayLine();

    printf("  Total Medicines        : %d\n", medicineCount);
    printf("  Total Stock Quantity   : %d\n", totalQuantity);

    printf(YELLOW "  Low Stock Medicines    : %d\n" RESET, lowStock);
    printf(RED "  Expired Medicines      : %d\n" RESET, expired);
    printf(YELLOW "  Expiring Within 30 Days: %d\n" RESET, expiringSoon);
    printf(GREEN "  Safe Medicines         : %d\n" RESET, safe);

    displayLine();
}

void displayMenu()
{
    printf("\n====================================\n");
    printf("             MAIN MENU              \n");
    printf("====================================\n");

    printf("1. Add Medicine\n");
    printf("2. View Medicines\n");
    printf("3. Search Medicine\n");
    printf("4. Update Medicine\n");
    printf("5. Delete Medicine\n");
    printf("6. Check Expiry Dates\n");
    printf("7. Check Low Stock\n");
    printf("8. Record Medicine Sale\n");
    printf("9. View Sales History\n");
    printf("10. Export Sales Report\n");
    printf("11. Backup Medicine Data\n");
    printf("12. Restore Medicine Data\n");
    printf("13. Exit\n");

    printf("====================================\n");
    printf("Enter your choice: ");
}



void displaySuccess(const char message[])
{
    printf("\n" GREEN BOLD "[SUCCESS] " RESET "%s\n", message);
}

void displayError(const char message[])
{
    printf("\n" RED BOLD "[ERROR] " RESET "%s\n", message);
}
