cmake -DCMAKE_CXX_FLAGS='/utf-8'
cmake --build . --config Release
COPY .\dependencies\SFML-2.6.1\bin\openal32.dll .\bin\Release\openal32.dll
start "" "E:\C_C++\plane_war\bin\Release\plane_war.exe"