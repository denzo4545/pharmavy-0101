@echo off
gcc -std=c11 -Wall -Wextra -o PharmacyMS.exe main.c form.c features.c data.c
if errorlevel 1 (
    echo Build FAILED
    pause
    exit /b 1
)
echo Build OK - run PharmacyMS.exe
pause
