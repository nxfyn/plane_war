@echo off
echo Starting Plane War...

:: Check common build locations
if exist "build\bin\Release\plane_war.exe" (
    cd build\bin\Release
    plane_war.exe
) else if exist "build\bin\Debug\plane_war.exe" (
    cd build\bin\Debug
    plane_war.exe
) else if exist "build\Release\plane_war.exe" (
    cd build\Release
    plane_war.exe
) else if exist "build\Debug\plane_war.exe" (
    cd build\Debug
    plane_war.exe
) else if exist "build-mingw\plane_war.exe" (
    cd build-mingw
    plane_war.exe
) else if exist "plane_war.exe" (
    plane_war.exe
) else (
    echo Could not find plane_war.exe!
    echo Please build the project first using build_windows.bat
    pause
    exit /b 1
)

pause