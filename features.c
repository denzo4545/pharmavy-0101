#include "ui.h"

static void getDate(const char *prompt, char *date, size_t size) {
    readLine(prompt, date, size);
    if (strlen(date) == 0) strcpy(date, "01/01/2099");
}

void runAddMedicine(void) {
    Medicine m;
    showHeader("ADD MEDICINE");
    if (medicineCount >= MAX_MEDICINES) { showMessage("Medicine storage is full."); return; }
    readLine("Medicine ID: ", m.id, sizeof(m.id));
    if (findMedicine(m.id) >= 0) { showMessage("That medicine ID already exists."); return; }
    readLine("Medicine name: ", m.name, sizeof(m.name));
    printf("Categories: Tablet, Syrup, Injection, Ointment\n");
    readLine("Category: ", m.category, sizeof(m.category));
    m.price = readDouble("Unit price: ");
    m.quantity = readInt("Quantity: ");
    readLine("Batch number: ", m.batch, sizeof(m.batch));
    getDate("Manufacture date (DD/MM/YYYY): ", m.manufactureDate, sizeof(m.manufactureDate));
    getDate("Expiry date (DD/MM/YYYY): ", m.expiryDate, sizeof(m.expiryDate));
    m.prescription = confirmAction("Prescription required? (y/n): ");
    if (m.quantity < 0) { showMessage("Quantity cannot be negative."); return; }
    medicines[medicineCount++] = m;
    addHistory("ADD MEDICINE", m.id, m.name);
    saveData();
    showMessage("Medicine registered successfully.");
}

void runUpdateStock(void) {
    char id[20], batch[30], expiry[15], details[100];
    int index, quantity;
    showHeader("UPDATE STOCK");
    readLine("Medicine ID: ", id, sizeof(id));
    index = findMedicine(id);
    if (index < 0) { showMessage("Medicine not found."); return; }
    quantity = readInt("Quantity to add: ");
    if (quantity <= 0) { showMessage("Enter a quantity greater than zero."); return; }
    readLine("New batch number: ", batch, sizeof(batch));
    getDate("New expiry date (DD/MM/YYYY): ", expiry, sizeof(expiry));
    medicines[index].quantity += quantity;
    strcpy(medicines[index].batch, batch);
    strcpy(medicines[index].expiryDate, expiry);
    snprintf(details, sizeof(details), "Added %d units", quantity);
    addHistory("UPDATE STOCK", id, details);
    saveData();
    showMessage("Stock updated successfully.");
}

void runSellMedicine(void) {
    char id[20], customer[60], prescription[40], details[100];
    int index, quantity;
    Sale *s;
    showHeader("SELL MEDICINE");
    readLine("Medicine ID: ", id, sizeof(id));
    index = findMedicine(id);
    if (index < 0) { showMessage("Medicine not found."); return; }
    if (medicineStatus(&medicines[index]) == 3) { showMessage("Expired medicine cannot be sold."); return; }
    quantity = readInt("Quantity to sell: ");
    if (quantity <= 0 || quantity > medicines[index].quantity) { showMessage("Invalid quantity or insufficient stock."); return; }
    readLine("Customer name: ", customer, sizeof(customer));
    prescription[0] = '\0';
    if (medicines[index].prescription) {
        readLine("Prescription number (required): ", prescription, sizeof(prescription));
        if (strlen(prescription) == 0) { showMessage("A prescription number is required."); return; }
    }
    if (saleCount >= MAX_SALES) { showMessage("Sales storage is full."); return; }
    s = &sales[saleCount];
    memset(s, 0, sizeof(*s));
    s->saleNumber = saleCount + 1;
    strcpy(s->medicineId, id);
    strcpy(s->medicineName, medicines[index].name);
    strcpy(s->customer, customer);
    strcpy(s->prescriptionNumber, prescription);
    s->quantity = quantity;
    s->originalAmount = quantity * medicines[index].price;
    s->finalAmount = s->originalAmount;
    time_t now = time(NULL);
    strftime(s->dateTime, sizeof(s->dateTime), "%Y-%m-%d %H:%M:%S", localtime(&now));
    medicines[index].quantity -= quantity;
    saleCount++;
    snprintf(details, sizeof(details), "Sold %d unit(s) to %s; total %.2f", quantity, customer, s->finalAmount);
    addHistory("SELL", id, details);
    saveData();
    printf("Sale recorded. Amount due: %.2f\n", s->finalAmount);
}

void runCheckStock(void) {
    char id[20];
    int index, days;
    showHeader("CHECK STOCK AND EXPIRY");
    readLine("Medicine ID: ", id, sizeof(id));
    index = findMedicine(id);
    if (index < 0) { showMessage("Medicine not found."); return; }
    days = daysUntilExpiry(medicines[index].expiryDate);
    printf("\nName: %s\nCategory: %s\nQuantity: %d\nUnit price: %.2f\nBatch: %s\nExpiry: %s\n",
           medicines[index].name, medicines[index].category, medicines[index].quantity,
           medicines[index].price, medicines[index].batch, medicines[index].expiryDate);
    printf("Prescription required: %s\n", medicines[index].prescription ? "Yes" : "No");
    printf("Expiry status: %s\n", days < 0 ? "EXPIRED" : days <= 30 ? "Expires within 30 days" : "Usable");
    addHistory("CHECK STOCK", id, "Viewed medicine details");
}

void runStockValue(void) {
    int i;
    double usable = 0, expired = 0;
    showHeader("STOCK VALUE");
    for (i = 0; i < medicineCount; i++) {
        double value = medicines[i].price * medicines[i].quantity;
        if (medicineStatus(&medicines[i]) == 3) expired += value;
        else usable += value;
    }
    printf("Value of usable stock (not expired): %.2f\n", usable);
    printf("Value of expired stock (loss):        %.2f\n", expired);
    addHistory("STOCK VALUE", "-", "Calculated stock value");
}

void runApplyDiscount(void) {
    int number, index;
    double percent;
    char reason[30], details[100];
    Sale *s;
    showHeader("APPLY DISCOUNT TO A SALE");
    if (saleCount == 0) { showMessage("There are no sales yet."); return; }
    number = readInt("Sale number: ");
    index = number - 1;
    if (index < 0 || index >= saleCount) { showMessage("Sale number not found."); return; }
    s = &sales[index];
    percent = readDouble("Discount percentage (5 to 15): ");
    if (percent < 5 || percent > 15) { showMessage("Discount must be between 5 and 15 percent."); return; }
    printf("Reasons: Senior citizen, Insurance, Bulk purchase\n");
    readLine("Reason: ", reason, sizeof(reason));
    s->discountPercent = percent;
    strcpy(s->discountReason, reason);
    s->finalAmount = s->originalAmount * (1.0 - percent / 100.0);
    snprintf(details, sizeof(details), "Discount %.1f%% (%s); final %.2f", percent, reason, s->finalAmount);
    addHistory("DISCOUNT", s->medicineId, details);
    saveData();
    printf("Original amount: %.2f\nDiscount: %.1f%% (%s)\nDiscounted amount: %.2f\n",
           s->originalAmount, percent, reason, s->finalAmount);
}

void runRemoveMedicine(void) {
    char id[20], details[100];
    int index, i;
    showHeader("REMOVE MEDICINE");
    readLine("Medicine ID to remove: ", id, sizeof(id));
    index = findMedicine(id);
    if (index < 0) { showMessage("Medicine not found."); return; }
    if (!confirmAction("Permanently delete this medicine? (y/n): ")) return;
    snprintf(details, sizeof(details), "Removed %s", medicines[index].name);
    for (i = index; i < medicineCount - 1; i++) medicines[i] = medicines[i + 1];
    medicineCount--;
    addHistory("REMOVE MEDICINE", id, details);
    saveData();
    showMessage("Medicine removed.");
}

void runRemoveExpired(void) {
    int i = 0, removed = 0;
    showHeader("REMOVE EXPIRED MEDICINES");
    while (i < medicineCount) {
        if (medicineStatus(&medicines[i]) == 3) {
            char id[20], details[100];
            strcpy(id, medicines[i].id);
            snprintf(details, sizeof(details), "Automatically removed expired item %s", medicines[i].name);
            addHistory("REMOVE EXPIRED", id, details);
            for (int j = i; j < medicineCount - 1; j++) medicines[j] = medicines[j + 1];
            medicineCount--;
            removed++;
        } else i++;
    }
    saveData();
    printf("%d expired medicine record(s) removed.\n", removed);
}

void runSuppliers(void) {
    int choice, i, index;
    char id[20];
    while (1) {
        showHeader("SUPPLIER MANAGEMENT");
        printf("1. Add supplier\n2. Remove supplier\n3. List suppliers\n0. Return\n");
        choice = readInt("Choose: ");
        if (choice == 0) break;
        if (choice == 1) {
            Supplier s;
            if (supplierCount >= MAX_SUPPLIERS) { showMessage("Supplier list is full."); continue; }
            readLine("Supplier ID: ", s.id, sizeof(s.id));
            readLine("Supplier name: ", s.name, sizeof(s.name));
            readLine("Telephone: ", s.phone, sizeof(s.phone));
            readLine("Medicines supplied: ", s.medicines, sizeof(s.medicines));
            suppliers[supplierCount++] = s;
            addHistory("SUPPLIER+", s.id, s.name);
            saveData();
            showMessage("Supplier added.");
        } else if (choice == 2) {
            readLine("Supplier ID to remove: ", id, sizeof(id));
            index = -1;
            for (i = 0; i < supplierCount; i++) if (strcmp(suppliers[i].id, id) == 0) index = i;
            if (index < 0) { showMessage("Supplier not found."); continue; }
            for (i = index; i < supplierCount - 1; i++) suppliers[i] = suppliers[i + 1];
            supplierCount--;
            addHistory("SUPPLIER-", id, "Supplier removed");
            saveData();
            showMessage("Supplier removed.");
        } else if (choice == 3) {
            printf("\n%-10s %-25s %-18s %s\n", "ID", "Name", "Phone", "Medicines supplied");
            for (i = 0; i < supplierCount; i++)
                printf("%-10s %-25s %-18s %s\n", suppliers[i].id, suppliers[i].name, suppliers[i].phone, suppliers[i].medicines);
            pauseScreen();
        } else showMessage("Invalid option.");
    }
}

void runTransactionHistory(void) {
    int i;
    char filter[20];
    showHeader("TRANSACTION HISTORY");
    readLine("Filter by medicine ID (leave blank for all): ", filter, sizeof(filter));
    printf("%-19s %-12s %-18s %-8s %s\n", "Date/time", "User", "Action", "Med ID", "Details");
    for (i = 0; i < historyCount; i++) {
        if (strlen(filter) == 0 || strcmp(filter, historyEntries[i].medicineId) == 0)
            printf("%-19s %-12.12s %-18.18s %-8s %s\n", historyEntries[i].dateTime,
                   historyEntries[i].user, historyEntries[i].action,
                   historyEntries[i].medicineId, historyEntries[i].details);
    }
    pauseScreen();
}

void runGenerateReport(void) {
    int i, low = 0, expiring = 0, expired = 0, bestIndex = -1, bestQty = 0;
    int totalQuantity = 0;
    double usable = 0, expiredValue = 0, totalSales = 0;
    FILE *f;
    char report[6000];
    size_t used = 0;
    showHeader("PHARMACY SUMMARY REPORT");
    for (i = 0; i < medicineCount; i++) {
        int status = medicineStatus(&medicines[i]);
        totalQuantity += medicines[i].quantity;
        if (status == 1) low++;
        if (status == 2) expiring++;
        if (status == 3) { expired++; expiredValue += medicines[i].price * medicines[i].quantity; }
        else usable += medicines[i].price * medicines[i].quantity;
    }
    for (i = 0; i < saleCount; i++) {
        totalSales += sales[i].finalAmount;
        if (sales[i].quantity > bestQty) { bestQty = sales[i].quantity; bestIndex = i; }
    }
    used += snprintf(report + used, sizeof(report) - used,
        "PHARMACY SUMMARY REPORT\nPrepared by: %s\n\nTotal medicines: %d\nTotal quantity in stock: %d\nExpired medicine records: %d\nLow-stock products: %d\nExpiring within 30 days: %d\nUsable stock value: %.2f\nExpired-stock loss: %.2f\nTotal sales amount: %.2f\n",
        currentUser, medicineCount, totalQuantity, expired, low, expiring, usable, expiredValue, totalSales);
    if (bestIndex >= 0)
        used += snprintf(report + used, sizeof(report) - used, "Best-selling medicine (largest single sale): %s (%d units)\n", sales[bestIndex].medicineName, bestQty);
    else used += snprintf(report + used, sizeof(report) - used, "Best-selling medicine: No sales yet\n");
    used += snprintf(report + used, sizeof(report) - used, "\nLOW STOCK ITEMS:\n");
    for (i = 0; i < medicineCount; i++) if (medicineStatus(&medicines[i]) == 1)
        used += snprintf(report + used, sizeof(report) - used, "- %s (%s): %d left\n", medicines[i].name, medicines[i].id, medicines[i].quantity);
    used += snprintf(report + used, sizeof(report) - used, "\nEXPIRING SOON:\n");
    for (i = 0; i < medicineCount; i++) if (medicineStatus(&medicines[i]) == 2)
        used += snprintf(report + used, sizeof(report) - used, "- %s (%s), expires %s\n", medicines[i].name, medicines[i].id, medicines[i].expiryDate);
    printf("%s\n", report);
    if (confirmAction("Export this report to report.txt? (y/n): ")) {
        f = fopen("report.txt", "w");
        if (f) { fputs(report, f); fclose(f); showMessage("Report exported to report.txt."); }
        else showMessage("Could not create report.txt.");
    }
    addHistory("GENERATE REPORT", "-", "Generated pharmacy summary");
    saveData();
}

void showMedicineList(void) {
    showHeader("MEDICINE LIST");
    showMedicineTable();
    pauseScreen();
}
