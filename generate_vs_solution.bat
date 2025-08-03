@echo off
echo Generating Visual Studio solution for Plane War...

:: Create build directory for VS
if not exist build-vs mkdir build-vs
cd build-vs

:: Let user choose Visual Studio version
echo.
echo Select your Visual Studio version:
echo 1. Visual Studio 2022
echo 2. Visual Studio 2019
echo 3. Visual Studio 2017
echo.
set /p VS_VERSION="Enter choice (1-3): "

if "%VS_VERSION%"=="1" (
    set GENERATOR="Visual Studio 17 2022"
) else if "%VS_VERSION%"=="2" (
    set GENERATOR="Visual Studio 16 2019"
) else if "%VS_VERSION%"=="3" (
    set GENERATOR="Visual Studio 15 2017 Win64"
) else (
    echo Invalid choice!
    pause
    exit /b 1
)

:: Generate solution
echo.
echo Generating with %GENERATOR%...
cmake -G %GENERATOR% -A x64 ..

if errorlevel 1 (
    echo Failed to generate Visual Studio solution!
    pause
    exit /b 1
)

echo.
echo Visual Studio solution generated successfully!
echo Open 'build-vs\PlaneWar.sln' to start developing.
pause