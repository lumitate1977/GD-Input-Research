@echo off
setlocal
cd /d "%~dp0"
where cl >nul 2>nul
if errorlevel 1 (
  echo MSVC compiler not found. Open an x64 Native Tools Command Prompt for Visual Studio.
  pause
  exit /b 1
)
cl /nologo /std:c++17 /EHsc /W4 hid_keyboard_report_monitor.cpp /Fe:hid_keyboard_report_monitor.exe setupapi.lib hid.lib
if errorlevel 1 (
  echo Build failed.
  pause
  exit /b 1
)
echo.
hid_keyboard_report_monitor.exe
echo.
pause
