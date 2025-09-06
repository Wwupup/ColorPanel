@echo off
echo Building ColorPanel...

if not exist build (
    mkdir build
)

cd build
cmake .. -G "Visual Studio 17 2022" -A x64
if %ERRORLEVEL% neq 0 (
    echo CMake configuration failed!
    pause
    exit /b 1
)

cmake --build . --config Release
if %ERRORLEVEL% neq 0 (
    echo Build failed!
    pause
    exit /b 1
)

echo.
echo Installing to install directory...
cmake --install . --config Release
if %ERRORLEVEL% neq 0 (
    echo Install failed!
    pause
    exit /b 1
)

echo.
echo Build and install completed successfully!
echo Executable location: build\bin\Release\ColorPanel.exe
echo Install location: install\bin\ColorPanel.exe
pause