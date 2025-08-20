@echo off
REM 清理之前的构建结果
cmake --build . --target clean --config Release

REM 设置编码并构建
cmake -DCMAKE_CXX_FLAGS='/utf-8'
cmake --build . --config Release

REM 复制必要的DLL文件
COPY .\dependencies\SFML-2.6.1\bin\openal32.dll .build\bin\Release\openal32.dll

REM 启动游戏
start "" "E:\C_C++\plane_war\build\bin\Release\plane_war.exe"