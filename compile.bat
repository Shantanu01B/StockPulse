@echo off
set PATH=C:\msys64\mingw64\bin;%PATH%
if not exist build mkdir build
cd build
echo [INFO] Configuring build with CMake...
cmake -G "Ninja" -DCMAKE_MAKE_PROGRAM=C:\msys64\mingw64\bin\ninja.exe -DCMAKE_C_COMPILER=C:\msys64\mingw64\bin\gcc.exe -DCMAKE_CXX_COMPILER=C:\msys64\mingw64\bin\g++.exe ..
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] CMake configuration failed!
    cd ..
    pause
    exit /b %ERRORLEVEL%
)

echo [INFO] Compiling the project...
cmake --build .
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Compilation failed!
    cd ..
    pause
    exit /b %ERRORLEVEL%
)

echo [SUCCESS] Compilation completed successfully!
cd ..
