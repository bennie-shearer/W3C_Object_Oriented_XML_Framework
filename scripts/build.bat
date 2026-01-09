@echo off
REM Build script for XML Framework v3.0.6
REM Author: Bennie Shearer (retired)

echo Building XML Framework v3.0.6...

if not exist build mkdir build
cd build

cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build . --parallel

echo.
echo Build complete!
echo Run tests with: build\test_xml_framework.exe
