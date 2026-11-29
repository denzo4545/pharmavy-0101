#include "ui.h"

void readLine(const char *prompt, char *buffer, size_t size) {
    size_t length;
    printf("%s", prompt);
    if (!fgets(buffer, (int)size, stdin)) { buffer[0] = '\0'; return; }
    length = strlen(buffer);
    if (length && buffer[length - 1] == '\n') buffer[length - 1] = '\0';
}

int readInt(const char *prompt) {
    char line[80], extra;
    int value;
    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d %c", &value, &extra) == 1) return value;
        printf("Please enter a whole number.\n");
    }
}

double readDouble(const char *prompt) {
    char line[80], extra;
    double value;
    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%lf %c", &value, &extra) == 1 && value >= 0) return value;
        printf("Please enter a valid non-negative amount.\n");
    }
}

void pauseScreen(void) {
    char temp[8];
    readLine("\nPress Enter to continue...", temp, sizeof(temp));
}

void showHeader(const char *title) {
    printf("\n============================================================\n");
    printf("                 PHARMACY MANAGEMENT SYSTEM\n");
    printf("============================================================\n");
    printf("%s\n\n", title);
}

void showMessage(const char *message) {
    printf("\n%s\n", message);
}

int confirmAction(const char *question) {
    char answer[10];
    readLine(question, answer, sizeof(answer));
    return answer[0] == 'y' || answer[0] == 'Y';
}

void showMenu(void) {
    printf("\n---------------------- MAIN MENU ---------------------------\n");
    printf(" 1. Add medicine\n");
    printf(" 2. Update stock\n");
    printf(" 3. Sell medicine\n");
    printf(" 4. Check stock and expiry date\n");
    printf(" 5. Stock value\n");
    printf(" 6. Apply discount to a sale\n");
    printf(" 7. Remove medicine\n");
    printf(" 8. Remove expired medicine (one click)\n");
    printf(" 9. Manage suppliers\n");
    printf("10. Transaction history\n");
    printf("11. Generate report\n");
    printf("12. Show medicine list\n");
    printf(" 0. Save and exit\n");
    printf("------------------------------------------------------------\n");
}

void showMedicineTable(void) {
    int i, status;
    printf("\n%-7s %-22s %-12s %7s %10s %-12s %-10s\n",
           "ID", "Medicine", "Category", "Qty", "Unit price", "Expiry", "Status");
    printf("-------------------------------------------------------------------------------\n");
    for (i = 0; i < medicineCount; i++) {
        status = medicineStatus(&medicines[i]);
        printf("%-7s %-22.22s %-12s %7d %10.2f %-12s %s\n",
               medicines[i].id, medicines[i].name, medicines[i].category,
               medicines[i].quantity, medicines[i].price, medicines[i].expiryDate,
               status == 1 ? "RED/LOW" : status == 2 ? "ORANGE" : status == 3 ? "GREY/EXPIRED" : "NORMAL");
    }
}
