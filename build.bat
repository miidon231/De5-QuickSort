@echo off
chcp 65001 >nul
cd /d "%~dp0"
where g++ >nul 2>nul || set "PATH=C:\WinLibs\mingw64\bin;%PATH%"
where g++ >nul 2>nul || (echo Khong tim thay g++. Cai WinLibs hoac them g++ vao PATH. & pause & exit /b 1)
if not exist build mkdir build
if not exist output mkdir output
echo Dang bien dich...
rem Chuong trinh chinh: doc input/, chay moi thuat toan, ghi output/
g++ -O2 -std=c++17 -static -Wl,--stack,536870912 -Wall -Wextra src\main.cpp -o build\main.exe
if errorlevel 1 (pause & exit /b 1)
rem Cong cu phu: ghi tung buoc cho giao dien web va output/tung_buoc/
g++ -O2 -std=c++17 -static -Wall -Wextra src\ghi_buoc\ghi_buoc.cpp -o build\ghi_buoc.exe
if errorlevel 1 (pause & exit /b 1)
if not "%~1"=="" (build\ghi_buoc.exe %* & exit /b)
build\main.exe
build\ghi_buoc.exe >nul
echo Da cap nhat giao dien web (web/data) va so phep toan tung buoc (output/tung_buoc).
pause
