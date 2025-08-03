cmake -DCMAKE_CXX_FLAGS='/utf-8'
cmake --build . --config Release
COPY .\dependencies\SFML-2.6.1\bin\openal32.dll .\bin\Release\openal32.dll