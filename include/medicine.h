
#ifndef MEDICINE_H
#define MEDICINE_H

#define MAX_MEDICINES 100
#define LOW_STOCK_LIMIT 10
#define EXPIRY_ALERT_DAYS 30

struct Medicine
{
    int id;
    char name[50];
    int quantity;
    float price;
    char expiryDate[15];
};

extern struct Medicine medicines[MAX_MEDICINES];
extern int medicineCount;

/* Medicine operations */
void addMedicine();
void viewMedicines();
void searchMedicine();
void updateMedicine();
void deleteMedicine();
void checkExpiry();
void checkLowStock();

/* Sales management */
void sellMedicine();
void viewSalesHistory();
void exportSalesReport();

/* Input validation */
int isValidDate(const char date[]);
int isValidMedicineName(const char name[]);
int isValidQuantity(int quantity);
int isValidPrice(float price);
int medicineExists(int id);

/* Expiry monitoring */
int isMedicineExpired(const char date[]);
int isExpiringSoon(const char date[]);

#endif
