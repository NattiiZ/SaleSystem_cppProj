@echo off

if not exist build mkdir build

g++ src\*.cpp -Iinclude -o build\SaleSystem.exe

if %errorlevel%==0 (
    .\build\SaleSystem.exe
)