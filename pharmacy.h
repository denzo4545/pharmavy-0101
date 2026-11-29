#ifndef PHARMACY_H
#define PHARMACY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MEDICINES 500
#define MAX_SUPPLIERS 100
#define MAX_SALES 1000
#define MAX_HISTORY 2000
#define LOW_STOCK_LIMIT 10
#define EXPIRY_WARNING_DAYS 30

typedef struct {
    char id[20], name[60], category[20], batch[30];
    char manufactureDate[15], expiryDate[15];
    double price;
    int quantity, prescription;
} Medicine;

typedef struct {
    char id[20], name[60], phone[30], medicines[120];
} Supplier;

typedef struct {
    int saleNumber;
    char medicineId[20], medicineName[60], customer[60], dateTime[30];
    int quantity;
    double originalAmount, discountPercent, finalAmount;
    char discountReason[30], prescriptionNumber[40];
} Sale;

typedef struct {
    char dateTime[30], user[60], action[40], medicineId[20], details[160];
} HistoryEntry;

extern Medicine medicines[MAX_MEDICINES];
extern Supplier suppliers[MAX_SUPPLIERS];
extern Sale sales[MAX_SALES];
extern HistoryEntry historyEntries[MAX_HISTORY];
extern int medicineCount, supplierCount, saleCount, historyCount;
extern char currentUser[60];

void loadData(void);
void saveData(void);
void addHistory(const char *action, const char *medicineId, const char *details);
int findMedicine(const char *id);
int daysUntilExpiry(const char *date);
int medicineStatus(const Medicine *m);
void loadDemoData(void);

void runAddMedicine(void);
void runUpdateStock(void);
void runSellMedicine(void);
void runCheckStock(void);
void runStockValue(void);
void runApplyDiscount(void);
void runRemoveMedicine(void);
void runRemoveExpired(void);
void runSuppliers(void);
void runTransactionHistory(void);
void runGenerateReport(void);
void showMedicineList(void);

void readLine(const char *prompt, char *buffer, size_t size);
int readInt(const char *prompt);
double readDouble(const char *prompt);
void pauseScreen(void);

#endif
