@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" 2>nul
cd /d C:\haiku\HA64-AS
g++ -std=c++17 -c src\toolchain.cpp -o build\test.o 2>&1
echo Exit code: %ERRORLEVEL%