@echo off
chcp 65001 >nul
cd /d "%~dp0"
where g++ >nul 2>nul || set "PATH=C:\WinLibs\mingw64\bin;%PATH%"
where g++ >nul 2>nul || (echo Khong tim thay g++. Cai WinLibs hoac them g++ vao PATH. & pause & exit /b 1)
if not exist build mkdir build
echo Dang bien dich...
g++ -O2 -std=c++17 -static -Wall -Wextra src\run_all.cpp -o build\run_all.exe
if errorlevel 1 (pause & exit /b 1)
build\run_all.exe %*
if "%~1"=="" pause
