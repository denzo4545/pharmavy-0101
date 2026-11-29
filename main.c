#include "ui.h"

int main(void) {
    int choice;
    showHeader("LOGIN");
    readLine("Enter your name for the history log: ", currentUser, sizeof(currentUser));
    if (strlen(currentUser) == 0) strcpy(currentUser, "admin");

    loadData();
    if (medicineCount == 0) {
        if (confirmAction("No saved medicine data found. Load sample data? (y/n): "))
            loadDemoData();
    }
    addHistory("LOGIN", "-", "User started a session");

    do {
        showHeader("MAIN APPLICATION");
        printf("Logged in as: %s\n", currentUser);
        showMedicineTable();
        showMenu();
        choice = readInt("Select an option: ");
        switch (choice) {
            case 1: runAddMedicine(); break;
            case 2: runUpdateStock(); break;
            case 3: runSellMedicine(); break;
            case 4: runCheckStock(); break;
            case 5: runStockValue(); break;
            case 6: runApplyDiscount(); break;
            case 7: runRemoveMedicine(); break;
            case 8: runRemoveExpired(); break;
            case 9: runSuppliers(); break;
            case 10: runTransactionHistory(); break;
            case 11: runGenerateReport(); break;
            case 12: showMedicineList(); break;
            case 0: saveData(); addHistory("LOGOUT", "-", "User ended session"); saveData(); showMessage("Data saved. Goodbye."); break;
            default: showMessage("Invalid menu option."); pauseScreen();
        }
    } while (choice != 0);
    return 0;
}
