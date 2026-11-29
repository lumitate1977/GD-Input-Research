@echo off
setlocal
where cl >nul 2>nul
if errorlevel 1 (
 echo ERROR: MSVC compiler not found. Open x64 Native Tools Command Prompt for Visual Studio and run this file there.
 pause
 exit /b 1
)
cl /nologo /std:c++17 /EHsc /W4 usb_inspector_v2.cpp setupapi.lib usbiodef.lib
if errorlevel 1 (
 echo Build failed. Copy the compiler errors and send them here.
 pause
 exit /b 1
)
echo Build successful. Running USB Inspector v2...
usb_inspector_v2.exe
pause
