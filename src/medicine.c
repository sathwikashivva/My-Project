
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#include "medicine.h"
#include "storage.h"
#include "ui.h"

/* Check whether a medicine ID already exists */
int medicineExists(int id)
{
    int i;

    for (i = 0; i < medicineCount; i++)
    {
        if (medicines[i].id == id)
            return 1;
    }

    return 0;
}

/* Validate medicine name */
int isValidMedicineName(const char name[])
{
    return name != NULL && name[0] != '\0';
}

/* Validate quantity */
int isValidQuantity(int quantity)
{
    return quantity >= 0;
}

/* Validate price */
int isValidPrice(float price)
{
    return price > 0;
}

/* Validate actual calendar date */
int isValidDate(const char date[])
{
    int day, month, year;

    int daysInMonth[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (sscanf(date, "%2d-%2d-%4d",
               &day, &month, &year) != 3)
        return 0;

    if (strlen(date) != 10 ||
        date[2] != '-' || date[5] != '-')
        return 0;

    if (year < 1 || month < 1 || month > 12)
        return 0;

    if ((year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0))
    {
        daysInMonth[1] = 29;
    }

    return day >= 1 && day <= daysInMonth[month - 1];
}

/* Display medicine details */
void displayMedicine(struct Medicine m)
{
    printf("\n----------------------------------\n");
    printf("Medicine ID   : %d\n", m.id);
    printf("Medicine Name : %s\n", m.name);
    printf("Quantity      : %d\n", m.quantity);
    printf("Price         : %.2f\n", m.price);
    printf("Expiry Date   : %s\n", m.expiryDate);
    printf("----------------------------------\n");
}

/* Check whether medicine is expired */
int isMedicineExpired(const char date[])
{
    int day, month, year;
    time_t now;
    struct tm *current;

    if (!isValidDate(date))
        return -1;

    sscanf(date, "%2d-%2d-%4d", &day, &month, &year);

    now = time(NULL);
    current = localtime(&now);

    if (current == NULL)
        return -1;

    if (year < current->tm_year + 1900 ||
        (year == current->tm_year + 1900 &&
         month < current->tm_mon + 1) ||
        (year == current->tm_year + 1900 &&
         month == current->tm_mon + 1 &&
         day < current->tm_mday))
        return 1;

    return 0;
}

/* Check whether medicine expires within 30 days */
int isExpiringSoon(const char date[])
{
    int day, month, year;
    struct tm expiry = {0};
    struct tm today = {0};
    time_t now, expiryTime, todayTime;
    struct tm *current;
    double difference;

    if (!isValidDate(date))
        return -1;

    sscanf(date, "%2d-%2d-%4d", &day, &month, &year);

    now = time(NULL);
    current = localtime(&now);

    if (current == NULL)
        return -1;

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
        return -1;

    difference = difftime(expiryTime, todayTime) / 86400.0;

    return difference >= 0 &&
           difference <= EXPIRY_ALERT_DAYS;
}

/* Add medicine */
void addMedicine()
{
    struct Medicine m;

    if (medicineCount >= MAX_MEDICINES)
    {
        displayError("Medicine storage is full!");
        return;
    }

    printf("\nEnter Medicine ID: ");

    if (scanf("%d", &m.id) != 1 || m.id <= 0)
    {
        displayError("Enter a valid positive ID!");
        return;
    }

    if (medicineExists(m.id))
    {
        displayError("Medicine ID already exists!");
        return;
    }

    printf("Enter Medicine Name: ");
    scanf(" %49[^\n]", m.name);

    if (!isValidMedicineName(m.name))
    {
        displayError("Invalid medicine name!");
        return;
    }

    printf("Enter Quantity: ");

    if (scanf("%d", &m.quantity) != 1 ||
        !isValidQuantity(m.quantity))
    {
        displayError("Invalid quantity!");
        return;
    }

    printf("Enter Price: ");

    if (scanf("%f", &m.price) != 1 ||
        !isValidPrice(m.price))
    {
        displayError("Price must be greater than zero!");
        return;
    }

    printf("Enter Expiry Date (DD-MM-YYYY): ");
    scanf("%14s", m.expiryDate);

    if (!isValidDate(m.expiryDate))
    {
        displayError("Invalid expiry date!");
        return;
    }

    medicines[medicineCount] = m;
    medicineCount++;

    saveNewMedicine();

    displaySuccess("Medicine added successfully!");
}

/* View medicines */
void viewMedicines()
{
    int i;

    if (medicineCount == 0)
    {
        displayError("No medicines available!");
        return;
    }

    printf("\n========== MEDICINE INVENTORY ==========\n");

    for (i = 0; i < medicineCount; i++)
        displayMedicine(medicines[i]);
}

/* Search medicine */
void searchMedicine()
{
    int id, i;

    printf("\nEnter Medicine ID to Search: ");

    if (scanf("%d", &id) != 1)
    {
        displayError("Invalid ID!");
        return;
    }

    for (i = 0; i < medicineCount; i++)
    {
        if (medicines[i].id == id)
        {
            displaySuccess("Medicine found!");
            displayMedicine(medicines[i]);
            return;
        }
    }

    displayError("Medicine not found!");
}

/* Update medicine */
void updateMedicine()
{
    int id, i;
    struct Medicine updated;

    printf("\nEnter Medicine ID to Update: ");

    if (scanf("%d", &id) != 1)
    {
        displayError("Invalid ID!");
        return;
    }

    for (i = 0; i < medicineCount; i++)
    {
        if (medicines[i].id == id)
        {
            updated = medicines[i];

            printf("Enter New Medicine Name: ");
            scanf(" %49[^\n]", updated.name);

            if (!isValidMedicineName(updated.name))
            {
                displayError("Invalid medicine name!");
                return;
            }

            printf("Enter New Quantity: ");

            if (scanf("%d", &updated.quantity) != 1 ||
                !isValidQuantity(updated.quantity))
            {
                displayError("Invalid quantity!");
                return;
            }

            printf("Enter New Price: ");

            if (scanf("%f", &updated.price) != 1 ||
                !isValidPrice(updated.price))
            {
                displayError("Invalid price!");
                return;
            }

            printf("Enter New Expiry Date (DD-MM-YYYY): ");
            scanf("%14s", updated.expiryDate);

            if (!isValidDate(updated.expiryDate))
            {
                displayError("Invalid expiry date!");
                return;
            }

            medicines[i] = updated;
            saveMedicines();

            displaySuccess("Medicine updated successfully!");
            return;
        }
    }

    displayError("Medicine not found!");
}

/* Delete medicine */
void deleteMedicine()
{
    int id, i, j;

    printf("\nEnter Medicine ID to Delete: ");

    if (scanf("%d", &id) != 1)
    {
        displayError("Invalid ID!");
        return;
    }

    for (i = 0; i < medicineCount; i++)
    {
        if (medicines[i].id == id)
        {
            for (j = i; j < medicineCount - 1; j++)
                medicines[j] = medicines[j + 1];

            medicineCount--;
            saveMedicines();

            displaySuccess("Medicine deleted successfully!");
            return;
        }
    }

    displayError("Medicine not found!");
}

/* Check expiry dates */
void checkExpiry()
{
    int i;
    int expired = 0;
    int expiringSoon = 0;
    int safe = 0;
    int invalid = 0;

    printf("\n========== MEDIALERT EXPIRY REPORT ==========\n");

    for (i = 0; i < medicineCount; i++)
    {
        int status = isMedicineExpired(medicines[i].expiryDate);

        printf("\nMedicine: %s\n", medicines[i].name);
        printf("Expiry Date: %s\n", medicines[i].expiryDate);

        if (status == -1)
        {
            printf("Status: INVALID DATE\n");
            invalid++;
        }
        else if (status == 1)
        {
            printf("Status: EXPIRED\n");
            expired++;
        }
        else if (isExpiringSoon(medicines[i].expiryDate) == 1)
        {
            printf("Status: WARNING - EXPIRING WITHIN 30 DAYS!\n");
            expiringSoon++;
        }
        else
        {
            printf("Status: SAFE\n");
            safe++;
        }
    }

    printf("\n========== EXPIRY SUMMARY ==========\n");
    printf("Expired Medicines       : %d\n", expired);
    printf("Expiring Within 30 Days : %d\n", expiringSoon);
    printf("Safe Medicines          : %d\n", safe);
    printf("Invalid Dates           : %d\n", invalid);
}

/* Check low stock */
void checkLowStock()
{
    int i, found = 0;

    printf("\n========== LOW STOCK REPORT ==========\n");

    for (i = 0; i < medicineCount; i++)
    {
        if (medicines[i].quantity <= LOW_STOCK_LIMIT)
        {
            printf("\nMedicine: %s\n", medicines[i].name);
            printf("Quantity: %d\n", medicines[i].quantity);
            found++;
        }
    }

    if (found == 0)
        printf("\nNo low stock medicines found!\n");
}

/* Record medicine sale */
void sellMedicine()
{
    int id, quantity, i;
    float total;
    FILE *fp;
    time_t now;
    struct tm *current;
    char dateTime[30];

    printf("\n========== MEDICINE SALES ==========\n");

    printf("Enter Medicine ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        displayError("Invalid medicine ID!");
        return;
    }

    for (i = 0; i < medicineCount; i++)
    {
        if (medicines[i].id == id)
            break;
    }

    if (i == medicineCount)
    {
        displayError("Medicine not found!");
        return;
    }

if (isMedicineExpired(medicines[i].expiryDate) != 0)
{
    displayError("Expired or invalid-date medicine cannot be sold!");
    return;
}

    
    

    printf("\nMedicine Name : %s\n", medicines[i].name);
    printf("Available Stock: %d\n", medicines[i].quantity);
    printf("Unit Price     : %.2f\n", medicines[i].price);

    printf("\nEnter Sale Quantity: ");

    if (scanf("%d", &quantity) != 1 || quantity <= 0)
    {
        displayError("Sale quantity must be positive!");
        return;
    }

    if (quantity > medicines[i].quantity)
    {
        displayError("Insufficient stock!");
        return;
    }

    total = quantity * medicines[i].price;

    now = time(NULL);
    current = localtime(&now);

    if (current == NULL)
    {
        displayError("Unable to get current date and time!");
        return;
    }

    strftime(dateTime, sizeof(dateTime),
             "%d-%m-%Y %H:%M:%S", current);

    /* Save transaction to sales history */
    fp = fopen("data/sales.txt", "a");

    if (fp == NULL)
    {
        displayError("Unable to open sales history file!");
        return;
    }

    if (fprintf(fp,
                "Date: %s | ID: %d | Medicine: %s | "
                "Quantity: %d | Unit Price: %.2f | Total: %.2f\n",
                dateTime, medicines[i].id, medicines[i].name,
                quantity, medicines[i].price, total) < 0)
    {
        fclose(fp);
        displayError("Unable to record sale!");
        return;
    }

    if (fclose(fp) != 0)
    {
        displayError("Unable to finish saving sale record!");
        return;
    }

    medicines[i].quantity -= quantity;
    saveMedicines();

    printf("\n========== SALES RECEIPT ==========\n");
    printf("Medicine Name : %s\n", medicines[i].name);
    printf("Quantity Sold : %d\n", quantity);
    printf("Unit Price    : %.2f\n", medicines[i].price);
    printf("Total Amount  : %.2f\n", total);
    printf("Remaining Stock: %d\n", medicines[i].quantity);
    printf("Date and Time : %s\n", dateTime);
    printf("===================================\n");

    displaySuccess("Sale recorded successfully!");
}

void viewSalesHistory()
{
    FILE *fp;
    char line[300];
    char *totalPart;
    float totalRevenue = 0.0;
    int salesCount = 0;
    float amount;

    fp = fopen("data/sales.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo sales history available yet!\n");
        return;
    }

    printf("\n============================================\n");
    printf("             SALES HISTORY                  \n");
    printf("============================================\n");

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        printf("%s", line);

        totalPart = strstr(line, "Total: ");

        if (totalPart != NULL)
        {
            if (sscanf(totalPart, "Total: %f", &amount) == 1)
            {
                totalRevenue += amount;
                salesCount++;
            }
        }
    }

    fclose(fp);

    printf("\n============================================\n");
    printf("Total Sales Transactions : %d\n", salesCount);
    printf("Total Revenue            : Rs. %.2f\n", totalRevenue);
    printf("============================================\n");
}

void exportSalesReport()
{
    FILE *source;
    FILE *report;

    char line[300];
    char *totalPart;

    float totalRevenue = 0.0;
    float amount;
    int salesCount = 0;

    source = fopen("data/sales.txt", "r");

    if (source == NULL)
    {
        printf("\nNo sales records available to export!\n");
        return;
    }

    report = fopen("data/sales_report.txt", "w");

    if (report == NULL)
    {
        printf("\nUnable to create sales report!\n");
        fclose(source);
        return;
    }

    fprintf(report, "============================================\n");
    fprintf(report, "              MEDIALERT REPORT              \n");
    fprintf(report, "============================================\n\n");

    fprintf(report, "SALES TRANSACTION DETAILS\n\n");

    while (fgets(line, sizeof(line), source) != NULL)
    {
        fprintf(report, "%s", line);

        totalPart = strstr(line, "Total: ");

        if (totalPart != NULL)
        {
            if (sscanf(totalPart, "Total: %f", &amount) == 1)
            {
                totalRevenue += amount;
                salesCount++;
            }
        }
    }

    fprintf(report, "\n============================================\n");
    fprintf(report, "Total Sales Transactions : %d\n", salesCount);
    fprintf(report, "Total Revenue            : Rs. %.2f\n", totalRevenue);
    fprintf(report, "============================================\n");

    fclose(source);
    fclose(report);

    printf("\nSales report exported successfully!\n");
    printf("File location: data/sales_report.txt\n");
}
