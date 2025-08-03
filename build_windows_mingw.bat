@echo off
echo Building Plane War for Windows with MinGW...

:: Create build directory
if not exist build-mingw mkdir build-mingw
cd build-mingw

:: Configure with CMake for MinGW
echo Configuring project...
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..
if errorlevel 1 (
    echo CMake configuration failed!
    pause
    exit /b 1
)

:: Build the project
echo Building project...
mingw32-make -j4
if errorlevel 1 (
    echo Build failed!
    pause
    exit /b 1
)

echo Build completed successfully!
echo Executable is in: build-mingw\plane_war.exe
pause