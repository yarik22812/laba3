@echo off
chcp 65001 >nul
cd /d "%~dp0"
where g++ >nul 2>nul
if errorlevel 1 (
  echo Install MinGW-w64 g++ or run the GitHub Actions workflow.
  exit /b 1
)
g++ -std=c++17 -Wall -Wextra -Wpedantic -Isrc src/modAlphaCipher.cpp src/TableCipher.cpp tests/main.cpp tests/test_modAlphaCipher.cpp tests/test_TableCipher.cpp -o test_runner.exe
if errorlevel 1 exit /b 1
test_runner.exe
exit /b %errorlevel%
