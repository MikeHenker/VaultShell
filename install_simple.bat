@echo off
setlocal enabledelayedexpansion

title VaultShell Installer v2.1

echo ========================================
echo   VaultShell Simple Installer v2.1
echo   Auto-installs dependencies
echo ========================================
echo.

:: Simple admin check without restart loops
net session >nul 2>&1
if %errorlevel% EQU 0 (
    echo ✅ Running as administrator - System installation
    set "install_mode=system"
    set "INSTALL_DIR=%PROGRAMFILES%\VaultShell"
) else (
    echo 📂 Running as standard user - User installation
    set "install_mode=user"
    set "INSTALL_DIR=%USERPROFILE%\VaultShell"
)

echo Installation directory: !INSTALL_DIR!
echo.

:: Check basic requirements
echo 🔍 Checking requirements...

:: Check Windows version
for /f "tokens=4-5 delims=. " %%i in ('ver') do set VERSION=%%i.%%j
echo Windows version: %VERSION%

:: Check for source file
if not exist "VaultShellSimple.cpp" (
    echo ❌ VaultShellSimple.cpp not found!
    echo Please run this installer from the VaultShell directory.
    pause
    exit /b 1
)
echo ✅ Source code found

:: Check for existing executable
if exist "VaultShell.exe" (
    echo ✅ VaultShell.exe already exists, skipping compilation
    goto :install_files
)

echo.
echo 🔧 Installing C++ Compiler (if needed)...

:: Check for compilers
set "compiler_found=0"

where g++ >nul 2>&1
if %errorlevel% EQU 0 (
    echo ✅ MinGW/GCC found
    set "compiler_found=1"
    set "compiler_type=gcc"
    goto :compile
)

where cl >nul 2>&1
if %errorlevel% EQU 0 (
    echo ✅ Visual Studio Compiler found  
    set "compiler_found=1"
    set "compiler_type=msvc"
    goto :compile
)

:: No compiler found, try to install
echo ⚠️  No C++ compiler found. Installing MinGW...

where winget >nul 2>&1
if %errorlevel% EQU 0 (
    echo Installing MinGW with winget...
    winget install -e --id MinGW.MinGW --silent --accept-package-agreements --accept-source-agreements
    
    :: Check if MinGW was installed
    if exist "C:\msys64\mingw64\bin\g++.exe" (
        echo ✅ MinGW installed successfully
        set "PATH=%PATH%;C:\msys64\mingw64\bin"
        set "compiler_found=1"
        set "compiler_type=gcc"
    ) else (
        echo ❌ MinGW installation failed
    )
) else (
    echo ❌ winget not available for automatic installation
)

if %compiler_found% EQU 0 (
    echo.
    echo ❌ No C++ compiler available!
    echo.
    echo Please install one of the following:
    echo 1. MinGW: https://www.mingw-w64.org/downloads/
    echo 2. Visual Studio: https://visualstudio.microsoft.com/
    echo.
    echo Or run: winget install MinGW.MinGW
    echo.
    pause
    exit /b 1
)

:compile
echo.
echo 🔨 Compiling VaultShell...

if "%compiler_type%"=="gcc" (
    echo Using MinGW/GCC...
    g++ -std=c++17 -O2 -o VaultShell.exe VaultShellSimple.cpp -lwininet -lpsapi -liphlpapi -lws2_32 -static-libgcc -static-libstdc++
) else (
    echo Using Visual Studio...
    cl /std:c++17 /O2 /Fe:VaultShell.exe VaultShellSimple.cpp wininet.lib psapi.lib iphlpapi.lib ws2_32.lib kernel32.lib user32.lib shell32.lib
    if exist VaultShellSimple.obj del VaultShellSimple.obj >nul
)

if exist "VaultShell.exe" (
    echo ✅ Compilation successful!
) else (
    echo ❌ Compilation failed!
    pause
    exit /b 1
)

:install_files
echo.
echo 📁 Installing VaultShell...

:: Create installation directory
if not exist "!INSTALL_DIR!" (
    mkdir "!INSTALL_DIR!" 2>nul
    if !errorlevel! NEQ 0 (
        echo ❌ Failed to create directory. Trying user directory...
        set "INSTALL_DIR=%USERPROFILE%\VaultShell"
        set "install_mode=user"
        mkdir "!INSTALL_DIR!" 2>nul
    )
)

:: Copy files
echo Copying files to !INSTALL_DIR!...
copy VaultShell.exe "!INSTALL_DIR!\" >nul || (echo ❌ Failed to copy executable & pause & exit /b 1)
copy VaultShellSimple.cpp "!INSTALL_DIR!\" >nul 2>&1
copy LICENSE "!INSTALL_DIR!\" >nul 2>&1
copy README_Simple.md "!INSTALL_DIR!\" >nul 2>&1
echo ✅ Files copied

:: Create plugins directory
mkdir "!INSTALL_DIR!\plugins" >nul 2>&1

:: Create configuration
(
    echo # VaultShell Configuration
    echo prompt=VaultShell^> 
    echo alias ll=ls
    echo alias cls=clear
    echo alias edit=notepad
    echo var EDITOR=notepad
) > "!INSTALL_DIR!\vaultshell.conf"
echo ✅ Configuration created

:: Add to PATH
echo 🛤️  Adding to PATH...
echo %PATH% | find /i "!INSTALL_DIR!" >nul
if %errorlevel% NEQ 0 (
    if "%install_mode%"=="system" (
        :: Try system PATH
        for /f "tokens=2*" %%a in ('reg query "HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\Environment" /v PATH 2^>nul') do set "SYSPATH=%%b"
        if defined SYSPATH (
            reg add "HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\Environment" /v PATH /t REG_EXPAND_SZ /d "!SYSPATH!;!INSTALL_DIR!" /f >nul 2>&1
            if !errorlevel! EQU 0 (
                echo ✅ Added to system PATH
            ) else (
                echo ⚠️  Could not add to system PATH, trying user PATH...
                goto :user_path
            )
        ) else (
            goto :user_path
        )
    ) else (
        :user_path
        :: User PATH
        for /f "tokens=2*" %%a in ('reg query "HKCU\Environment" /v PATH 2^>nul') do set "USERPATH=%%b"
        if defined USERPATH (
            reg add "HKCU\Environment" /v PATH /t REG_EXPAND_SZ /d "!USERPATH!;!INSTALL_DIR!" /f >nul
        ) else (
            reg add "HKCU\Environment" /v PATH /t REG_EXPAND_SZ /d "!INSTALL_DIR!" /f >nul
        )
        if !errorlevel! EQU 0 (
            echo ✅ Added to user PATH
        ) else (
            echo ⚠️  Could not add to PATH automatically
        )
    )
) else (
    echo ✅ Already in PATH
)

:: Create desktop shortcut
echo 🔗 Creating shortcuts...
powershell -Command "& {$WshShell=New-Object -comObject WScript.Shell;$Shortcut=$WshShell.CreateShortcut('%USERPROFILE%\Desktop\VaultShell.lnk');$Shortcut.TargetPath='!INSTALL_DIR!\VaultShell.exe';$Shortcut.WorkingDirectory='!INSTALL_DIR!';$Shortcut.Description='VaultShell - The Ultimate Terminal';$Shortcut.Save()}" >nul 2>&1
if %errorlevel% EQU 0 (
    echo ✅ Desktop shortcut created
) else (
    echo ⚠️  Could not create desktop shortcut
)

:: Create Start Menu shortcut
if "%install_mode%"=="system" (
    set "STARTMENU=%ALLUSERSPROFILE%\Microsoft\Windows\Start Menu\Programs"
) else (
    set "STARTMENU=%APPDATA%\Microsoft\Windows\Start Menu\Programs"
)

powershell -Command "& {$WshShell=New-Object -comObject WScript.Shell;$Shortcut=$WshShell.CreateShortcut('!STARTMENU!\VaultShell.lnk');$Shortcut.TargetPath='!INSTALL_DIR!\VaultShell.exe';$Shortcut.WorkingDirectory='!INSTALL_DIR!';$Shortcut.Description='VaultShell - The Ultimate Terminal';$Shortcut.Save()}" >nul 2>&1
if %errorlevel% EQU 0 (
    echo ✅ Start Menu shortcut created
) else (
    echo ⚠️  Could not create Start Menu shortcut
)

:: Install Git (optional)
echo.
echo 🌐 Installing Git (optional)...
where git >nul 2>&1
if %errorlevel% EQU 0 (
    echo ✅ Git already installed
) else (
    where winget >nul 2>&1
    if %errorlevel% EQU 0 (
        echo Installing Git...
        winget install -e --id Git.Git --silent --accept-package-agreements --accept-source-agreements >nul 2>&1
        if %errorlevel% EQU 0 (
            echo ✅ Git installed successfully
        ) else (
            echo ⚠️  Git installation failed (optional)
        )
    ) else (
        echo ⚠️  Git installation skipped (winget not available)
    )
)

:: Create uninstaller
(
    echo @echo off
    echo echo Uninstalling VaultShell...
    echo.
    echo :: Remove from PATH
    if "%install_mode%"=="system" (
        echo for /f "tokens=2*" %%%%a in ^('reg query "HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\Environment" /v PATH 2^^^>nul'^) do set "SYSPATH=%%%%b"
        echo set "NEWPATH=!SYSPATH:!INSTALL_DIR!;=!"
        echo set "NEWPATH=!NEWPATH:;!INSTALL_DIR!=!"
        echo set "NEWPATH=!NEWPATH:!INSTALL_DIR!=!"
        echo reg add "HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\Environment" /v PATH /t REG_EXPAND_SZ /d "!NEWPATH!" /f ^^^>nul 2^^^>^^^&1
    ) else (
        echo for /f "tokens=2*" %%%%a in ^('reg query "HKCU\Environment" /v PATH 2^^^>nul'^) do set "USERPATH=%%%%b"
        echo set "NEWPATH=!USERPATH:!INSTALL_DIR!;=!"
        echo set "NEWPATH=!NEWPATH:;!INSTALL_DIR!=!"
        echo set "NEWPATH=!NEWPATH:!INSTALL_DIR!=!"
        echo reg add "HKCU\Environment" /v PATH /t REG_EXPAND_SZ /d "!NEWPATH!" /f ^^^>nul
    )
    echo.
    echo :: Remove shortcuts
    echo del "%USERPROFILE%\Desktop\VaultShell.lnk" 2^^^>nul
    echo del "!STARTMENU!\VaultShell.lnk" 2^^^>nul
    echo.
    echo :: Remove files
    echo cd /d "%USERPROFILE%"
    echo rmdir /s /q "!INSTALL_DIR!" 2^^^>nul
    echo.
    echo VaultShell uninstalled successfully!
    echo pause
) > "!INSTALL_DIR!\Uninstall.bat"
echo ✅ Uninstaller created

echo.
echo 🎉 VaultShell installation completed successfully!
echo.
echo 📋 Installation Summary:
echo ========================
echo 📍 Location: !INSTALL_DIR!
echo 🔧 Mode: !install_mode! installation
echo 🛤️  PATH: Added to PATH
echo 🖥️  Shortcuts: Created
echo.
echo 🚀 VaultShell is ready to use!
echo.
echo You can now:
echo 1. Type 'VaultShell' in any new command prompt
echo 2. Click the desktop shortcut  
echo 3. Find it in your Start Menu
echo.
echo 📖 Getting Started:
echo - Type 'tutorial' for a guided walkthrough
echo - Type 'help' to see all available commands
echo - Type 'sysinfo' to see system information
echo.

set /p start_now="Start VaultShell now? (y/n): "
if /i "!start_now!"=="y" (
    echo Starting VaultShell...
    start "VaultShell" "!INSTALL_DIR!\VaultShell.exe"
)

echo.
echo Installation complete! Press any key to exit.
pause >nul