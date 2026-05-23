@echo off
set PATH=C:\msys64\mingw64\bin;%PATH%
if exist build\StockPulse.exe (
    build\StockPulse.exe
) else (
    echo [ERROR] StockPulse.exe not found in build directory. Please run compile.bat first!
    pause
)
