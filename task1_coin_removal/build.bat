@echo off
g++ -std=c++17 -O2 -Wall -Wextra -o coins.exe src\main.cpp src\coin_removal.cpp || exit /b 1
echo built coins.exe