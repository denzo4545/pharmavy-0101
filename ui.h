#ifndef UI_H
#define UI_H

#include "pharmacy.h"

void showMenu(void);
void showHeader(const char *title);
void showMedicineTable(void);
void showMessage(const char *message);
int confirmAction(const char *question);

#endif
