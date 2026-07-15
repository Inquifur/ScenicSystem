@echo off
chcp 65001 >nul
gcc -std=c11 -Wall -Wextra -Werror -finput-charset=UTF-8 -fexec-charset=UTF-8 -Iinclude src\main.c src\graph.c -o ScenicSystem.exe
if errorlevel 1 exit /b 1
echo Build completed: ScenicSystem.exe
