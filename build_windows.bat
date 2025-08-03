@echo off
echo Building Plane War for Windows...

:: Create build directory
if not exist build mkdir build
cd build

:: Configure with CMake
echo Configuring project...
cmake -G "Visual Studio 17 2022" -A x64 ..
if errorlevel 1 (
    echo CMake configuration failed!
    pause
    exit /b 1
)

:: Build the project
echo Building project...
cmake --build . --config Release
if errorlevel 1 (
    echo Build failed!
    pause
    exit /b 1
)

echo Build completed successfully!
echo Executable is in: build\bin\Release\plane_war.exe
pause