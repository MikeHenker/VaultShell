@echo off
echo ========================================
echo     VaultShell - One-Click Builder
echo ========================================
echo.

:: Check for compiler
where g++ >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo ✅ Found MinGW/GCC compiler
    goto :build_gcc
)

where cl >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo ✅ Found Visual Studio compiler
    goto :build_msvc
)

echo ❌ No C++ compiler found!
echo.
echo Please install one of the following:
echo 1. MinGW-w64 from https://www.mingw-w64.org/
echo 2. Visual Studio Community from https://visualstudio.microsoft.com/
echo 3. Build Tools for Visual Studio
echo.
echo Or try using winget:
echo   winget install -e --id MinGW.MinGW
echo   winget install -e --id Microsoft.VisualStudio.2022.Community
echo.
pause
goto :end

:build_gcc
echo Building with MinGW/GCC...
echo.
g++ -std=c++17 -O3 -o VaultShell.exe VaultShellSimple.cpp -lwininet -lpsapi -liphlpapi -lws2_32 -static-libgcc -static-libstdc++

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ✅ Build successful! VaultShell.exe created
    echo.
    echo Starting VaultShell...
    VaultShell.exe
) else (
    echo.
    echo ❌ Build failed!
    pause
)
goto :end

:build_msvc
echo Building with Visual Studio compiler...
echo.
cl /std:c++17 /O2 /Fe:VaultShell.exe VaultShellSimple.cpp wininet.lib psapi.lib iphlpapi.lib ws2_32.lib kernel32.lib user32.lib shell32.lib

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ✅ Build successful! VaultShell.exe created
    echo.
    :: Clean up MSVC files
    if exist VaultShellSimple.obj del VaultShellSimple.obj
    
    echo Starting VaultShell...
    VaultShell.exe
) else (
    echo.
    echo ❌ Build failed!
    pause
)
goto :end

:end
echo.
echo Press any key to exit...
pause >nul