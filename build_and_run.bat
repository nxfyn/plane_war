@echo off
echo 正在清理旧的构建目录...
rmdir /s /q build 2>nul

echo 正在创建新的构建目录...
mkdir build

echo 正在进入构建目录...
cd build

echo 正在生成项目...
cmake -DCMAKE_CXX_FLAGS="/utf-8" ..

if %ERRORLEVEL% NEQ 0 (
    echo 生成项目失败！
    pause
    exit /b 1
)

echo 正在编译项目...
cmake --build . --config Release

if %ERRORLEVEL% NEQ 0 (
    echo 编译项目失败！
    pause
    exit /b 1
)

echo 正在复制OpenAL32.dll...
copy ..\dependencies\SFML-2.6.1\bin\openal32.dll .\bin\Release\openal32.dll

if %ERRORLEVEL% NEQ 0 (
    echo 复制OpenAL32.dll失败！
    pause
    exit /b 1
)

echo 正在复制资源文件...
xcopy ..\assets .\bin\Release\assets /E /I /Y

if %ERRORLEVEL% NEQ 0 (
    echo 复制资源文件失败！
    pause
    exit /b 1
)

echo 编译和配置成功完成！
echo 可执行文件位于 build\bin\Release\plane_war.exe

echo 是否立即运行游戏？(Y/N)
set /p run_game=
if /i "%run_game%"=="Y" (
    cd .\bin\Release
    plane_war.exe
) else (
    echo 游戏未运行。
)

pause