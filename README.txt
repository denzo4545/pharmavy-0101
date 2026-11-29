PHARMACY MANAGEMENT SYSTEM
Student: MUNYANEZA DERRICK BONHEUR
Student ID: 26604

PROJECT FILES
1. pharmacy.h - contains the structures, constants and function declarations.
2. data.c - stores medicine, supplier, sales and history information.
3. ui.h - contains the interface function declarations.
4. form.c - handles user input, menus and display tables.
5. features.c - contains the main pharmacy operations.
6. main.c - starts the program and displays the main menu.
7. build.bat - compiles the program on Windows using GCC.

HOW TO RUN ON WINDOWS
1. Install GCC (MinGW-w64) and make sure gcc is added to PATH.
2. Extract all the project files into one folder.
3. Open Command Prompt in that folder.
4. Type build.bat and press Enter.
5. After a successful build, type PharmacyMS.exe and press Enter.

HOW TO RUN ON LINUX OR macOS
Open a terminal in the project folder and run:

gcc -std=c11 -Wall -Wextra -o PharmacyMS main.c form.c features.c data.c

Then run:
./PharmacyMS

PROGRAM FUNCTIONS
- Login using the user's name.
- Register a new medicine.
- Add more stock to an existing medicine.
- Sell medicine and check the available quantity.
- Ask for a prescription number when required.
- Check medicine information and expiry dates.
- Calculate the value of usable and expired stock.
- Apply discounts to recorded sales.
- Remove a medicine after confirmation.
- Remove expired medicines.
- Add, list and remove suppliers.
- View transaction history.
- Generate and export a pharmacy report.

STOCK STATUS
- RED/LOW: quantity is 10 units or less.
- ORANGE: medicine expires within 30 days.
- GREY/EXPIRED: the expiry date has passed.
- NORMAL: medicine is not low in stock or expired.

SAVED DATA
The program saves information in these files:
- medicines.dat
- suppliers.dat
- sales.dat
- history.dat

Enter dates using this format: DD/MM/YYYY.

The program uses a text-based menu. The functions are arranged in separate
source and header files to make the project easier to follow.
