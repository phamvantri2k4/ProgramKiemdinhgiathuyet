@echo off
echo Dang bien dich chuong trinh
g++ main.c -o main.exe -mconsole
if %errorlevel% neq 0 (
    echo Loi bien dich!
    pause
    exit /b %errorlevel%
)
echo Hoan tat! File chay: main.exe
pause
