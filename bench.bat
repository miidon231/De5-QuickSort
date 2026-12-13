@echo off
chcp 65001 >nul
cd /d "%~dp0"
where g++ >nul 2>nul || set "PATH=C:\WinLibs\mingw64\bin;%PATH%"
if not exist build mkdir build
if not exist results mkdir results
set FLAGS=-O2 -std=c++17 -static -Wl,--stack,536870912
g++ %FLAGS% -DMODE_TIME  src\bench.cpp -o build\bench_time.exe  || goto :err
g++ %FLAGS% -DMODE_COUNT src\bench.cpp -o build\bench_count.exe || goto :err
echo Dang dem phep toan...
build\bench_count.exe > results\raw-count.csv || goto :err
echo Dang do thoi gian (dong cac chuong trinh khac de so lieu on dinh)...
build\bench_time.exe > results\raw-time.csv || goto :err
powershell -NoProfile -ExecutionPolicy Bypass -File charts\config.ps1
python charts\make_charts.py
pause
exit /b 0
:err
echo LOI.
pause
exit /b 1
