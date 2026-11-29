#include "pharmacy.h"

Medicine medicines[MAX_MEDICINES];
Supplier suppliers[MAX_SUPPLIERS];
Sale sales[MAX_SALES];
HistoryEntry historyEntries[MAX_HISTORY];

int medicineCount = 0, supplierCount = 0, saleCount = 0, historyCount = 0;
char currentUser[60] = "admin";

static void currentDateTime(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local) strftime(buffer, size, "%Y-%m-%d %H:%M:%S", local);
    else snprintf(buffer, size, "Unknown time");
}

/* Date format: DD/MM/YYYY. */
int daysUntilExpiry(const char *date) {
    int day, month, year;
    struct tm expiry = {0};
    time_t target, now;
    struct tm today;

    if (sscanf(date, "%d/%d/%d", &day, &month, &year) != 3) return 999999;
    expiry.tm_mday = day;
    expiry.tm_mon = month - 1;
    expiry.tm_year = year - 1900;
    expiry.tm_hour = 12;
    target = mktime(&expiry);

    now = time(NULL);
    today = *localtime(&now);
    today.tm_hour = 12;
    today.tm_min = 0;
    today.tm_sec = 0;
    now = mktime(&today);

    if (target == (time_t)-1 || now == (time_t)-1) return 999999;
    return (int)((target - now) / (60 * 60 * 24));
}

int medicineStatus(const Medicine *m) {
    int days = daysUntilExpiry(m->expiryDate);
    if (days < 0) return 3;                 /* expired: grey */
    if (m->quantity <= LOW_STOCK_LIMIT) return 1; /* low: red */
    if (days <= EXPIRY_WARNING_DAYS) return 2;     /* expiring: orange */
    return 0;                               /* normal: black */
}

int findMedicine(const char *id) {
    int i;
    for (i = 0; i < medicineCount; i++)
        if (strcmp(medicines[i].id, id) == 0) return i;
    return -1;
}

void addHistory(const char *action, const char *medicineId, const char *details) {
    HistoryEntry *h;
    if (historyCount >= MAX_HISTORY) return;
    h = &historyEntries[historyCount++];
    currentDateTime(h->dateTime, sizeof(h->dateTime));
    snprintf(h->user, sizeof(h->user), "%s", currentUser);
    snprintf(h->action, sizeof(h->action), "%s", action);
    snprintf(h->medicineId, sizeof(h->medicineId), "%s", medicineId);
    snprintf(h->details, sizeof(h->details), "%s", details);
}

void saveData(void) {
    FILE *f;
    f = fopen("medicines.dat", "wb");
    if (f) { fwrite(&medicineCount, sizeof(int), 1, f); fwrite(medicines, sizeof(Medicine), medicineCount, f); fclose(f); }
    f = fopen("suppliers.dat", "wb");
    if (f) { fwrite(&supplierCount, sizeof(int), 1, f); fwrite(suppliers, sizeof(Supplier), supplierCount, f); fclose(f); }
    f = fopen("sales.dat", "wb");
    if (f) { fwrite(&saleCount, sizeof(int), 1, f); fwrite(sales, sizeof(Sale), saleCount, f); fclose(f); }
    f = fopen("history.dat", "wb");
    if (f) { fwrite(&historyCount, sizeof(int), 1, f); fwrite(historyEntries, sizeof(HistoryEntry), historyCount, f); fclose(f); }
}

void loadData(void) {
    FILE *f;
    int count;
    f = fopen("medicines.dat", "rb");
    if (f) { if (fread(&count, sizeof(int), 1, f) == 1 && count >= 0 && count <= MAX_MEDICINES) { medicineCount = count; fread(medicines, sizeof(Medicine), medicineCount, f); } fclose(f); }
    f = fopen("suppliers.dat", "rb");
    if (f) { if (fread(&count, sizeof(int), 1, f) == 1 && count >= 0 && count <= MAX_SUPPLIERS) { supplierCount = count; fread(suppliers, sizeof(Supplier), supplierCount, f); } fclose(f); }
    f = fopen("sales.dat", "rb");
    if (f) { if (fread(&count, sizeof(int), 1, f) == 1 && count >= 0 && count <= MAX_SALES) { saleCount = count; fread(sales, sizeof(Sale), saleCount, f); } fclose(f); }
    f = fopen("history.dat", "rb");
    if (f) { if (fread(&count, sizeof(int), 1, f) == 1 && count >= 0 && count <= MAX_HISTORY) { historyCount = count; fread(historyEntries, sizeof(HistoryEntry), historyCount, f); } fclose(f); }
}

void loadDemoData(void) {
    if (medicineCount != 0) return;
    Medicine sample[] = {
        {"M001","Paracetamol 500mg","Tablet","B-1001","01/01/2026","22/12/2027",0.50,119,0},
        {"M002","Amoxicillin 250mg","Tablet","B-1002","01/02/2026","13/09/2027",1.20,8,1},
        {"M003","Cough Syrup","Syrup","B-1003","03/03/2026","02/12/2026",4.25,40,0},
        {"M004","Insulin Pen","Injection","B-1004","04/04/2026","25/07/2027",12.00,25,1},
        {"M005","Old Ointment","Ointment","B-0900","01/01/2025","26/10/2026",3.10,30,0},
        {"M006","Ibuprofen 400mg","Tablet","B-1005","05/05/2026","31/03/2028",0.80,60,0}
    };
    int i;
    for (i = 0; i < 6; i++) medicines[medicineCount++] = sample[i];
    addHistory("DEMO", "-", "Sample pharmacy data loaded");
}
