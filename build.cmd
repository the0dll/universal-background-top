@echo off
cd /d "%~dp0"
set "PATH=%CD%\..\llvm-mingw-20250305-ucrt-x86_64\bin;%PATH%"
set "SDK=%ProgramFiles%\Derivative\TouchDesigner.2025.33230\Samples\CPlusPlus\CPUMemoryTOP"
clang-20.exe --target=x86_64-pc-windows-msvc -Wno-invalid-offsetof -ffreestanding -fno-rtti -fno-exceptions -std=c++17 -O2 -Ishim -I"%SDK%" -c top.cpp -o top.obj || exit /b 1
clang++ -mf16c -O3 -std=c++17 -static -shared -Wno-macro-redefined -DNOMINMAX -I../ort/build/native/include engine.cpp top.obj -ldxgi -o UBMask.dll




