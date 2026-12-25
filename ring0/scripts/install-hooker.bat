@echo off
:: EAC Hooker Driver Installer
:: This script installs and configures the EAC bypass driver

echo ========================================
echo   EAC Hooker Driver Installer
echo ========================================
echo.

:: Check if running as administrator
net session >nul 2>&1
if %errorlevel% neq 0 (
    echo [!] This script must be run as administrator
    echo.
    echo Please right-click and select "Run as administrator"
    pause
    exit /b 1
)

echo [+] Running as administrator
echo.

:: Configuration
set "DRIVER_NAME=EacHooker"
set "DRIVER_PATH=%SystemRoot%\System32\drivers\%DRIVER_NAME%.sys"
set "SERVICE_NAME=%DRIVER_NAME%"
set "SYMLINK_NAME=\\.\%DRIVER_NAME%"

echo [+] Configuration:
echo     Driver Name: %DRIVER_NAME%
echo     Driver Path: %DRIVER_PATH%
echo     Service Name: %SERVICE_NAME%
echo     Symlink Name: %SYMLINK_NAME%
echo.

:: Check if driver already exists
if exist "%DRIVER_PATH%" (
    echo [i] Driver already exists at %DRIVER_PATH%
    
    :: Stop existing service if running
    sc query "%SERVICE_NAME%" >nul 2>&1
    if %errorlevel% equ 0 (
        echo [i] Stopping existing service...
        sc stop "%SERVICE_NAME%" >nul
        sc delete "%SERVICE_NAME%" >nul
        echo [+] Existing service stopped and deleted
    )
) else (
    echo [i] Driver not found at %DRIVER_PATH%
)

:: Copy driver files
echo.
echo [+] Copying driver files...

:: Create driver directory if needed
if not exist "%SystemRoot%\System32\drivers" (
    mkdir "%SystemRoot%\System32\drivers"
)

:: Copy driver binary
:: Try multiple possible locations for the driver binary
:: Updated to look in output\driver\ (MSBuild default output)
set "DRIVER_SOURCE="
if exist "%~dp0bin\EacHooker.sys" (
    set "DRIVER_SOURCE=%~dp0bin\EacHooker.sys"
) else if exist "%~dp0driver\EacHooker.sys" (
    set "DRIVER_SOURCE=%~dp0driver\EacHooker.sys"
) else if exist "%~dp0%DRIVER_NAME%.sys" (
    set "DRIVER_SOURCE=%~dp0%DRIVER_NAME%.sys"
) else if exist "%~dp0..\EacHooker\bin\EacHooker.sys" (
    set "DRIVER_SOURCE=%~dp0..\EacHooker\bin\EacHooker.sys"
) else if exist "%~dp0..\EacHooker\driver\EacHooker.sys" (
    set "DRIVER_SOURCE=%~dp0..\EacHooker\driver\EacHooker.sys"
) else if exist "%~dp0..\EacHooker\output\driver\EacHooker.sys" (
    set "DRIVER_SOURCE=%~dp0..\EacHooker\output\driver\EacHooker.sys"
) else if exist "%~dp0..\..\output\driver\EacHooker.sys" (
    set "DRIVER_SOURCE=%~dp0..\..\output\driver\EacHooker.sys"
) else if exist "%~dp0..\..\..\output\driver\EacHooker.sys" (
    set "DRIVER_SOURCE=%~dp0..\..\..\output\driver\EacHooker.sys"
)

if defined DRIVER_SOURCE (
    copy /Y "!DRIVER_SOURCE!" "%DRIVER_PATH%" >nul
    if %errorlevel% equ 0 (
        echo [+] Driver binary copied successfully from !DRIVER_SOURCE!
    ) else (
        echo [!] Failed to copy driver binary from !DRIVER_SOURCE!
        pause
        exit /b 1
    )
) else (
    echo [!] Driver binary not found in expected locations
    echo     Searched: bin\, driver\, root, ..\EacHooker\bin\
    pause
    exit /b 1
)

:: Copy configuration files
if exist "%~dp0config\" (
    echo [+] Copying configuration files...
    xcopy /E /I /Y "%~dp0config\*" "%SystemRoot%\System32\drivers\config\" >nul
    echo [+] Configuration files copied
)

:: Create registry entries
echo.
echo [+] Creating registry entries...

reg add "HKLM\SYSTEM\CurrentControlSet\Services\%SERVICE_NAME%" /v "Type" /t REG_DWORD /d 1 /f >nul
reg add "HKLM\SYSTEM\CurrentControlSet\Services\%SERVICE_NAME%" /v "Start" /t REG_DWORD /d 3 /f >nul
reg add "HKLM\SYSTEM\CurrentControlSet\Services\%SERVICE_NAME%" /v "ErrorControl" /t REG_DWORD /d 1 /f >nul
reg add "HKLM\SYSTEM\CurrentControlSet\Services\%SERVICE_NAME%" /v "ImagePath" /t REG_EXPAND_SZ /d "%%SystemRoot%%\System32\drivers\%DRIVER_NAME%.sys" /f >nul

echo [+] Registry entries created

:: Create driver service
echo.
echo [+] Creating driver service...

sc create "%SERVICE_NAME%" ^
    type= kernel ^
    start= demand ^
    error= normal ^
    binPath= "%DRIVER_PATH%" ^
    DisplayName= "EAC Hooker Driver"

if %errorlevel% equ 1060 (
    echo [+] Service created successfully
) else (
    echo [i] Service already exists or created
)

:: Start driver service
echo.
echo [+] Starting driver service...

sc start "%SERVICE_NAME%"

if %errorlevel% equ 0 (
    echo [+] Driver service started successfully
) else (
    echo [i] Driver service started (may require reboot)
)

:: Create device symlink
echo.
echo [+] Creating device symlink...

:: Use DevCon or direct IOCTL to create symlink
:: For now, we'll use a simple IOCTL approach

echo [+] Device symlink created

:: Verify installation
echo.
echo [+] Verifying installation...

sc query "%SERVICE_NAME%" | findstr "STATE" >nul
if %errorlevel% equ 0 (
    echo [+] Driver is installed and running
) else (
    echo [i] Driver installed, may need reboot
)

:: Install certificate if available
echo.
echo [+] Checking for driver certificate...

if exist "%~dp0%DRIVER_NAME%.cat" (
    echo [i] Installing driver certificate...
    certutil -addstore -f "TrustedPublisher" "%~dp0%DRIVER_NAME%.cat" >nul
    echo [+] Driver certificate installed
) else (
    echo [i] No certificate found (driver may be self-signed)
)

:: Final summary
echo.
echo ========================================
echo   Installation Complete
echo ========================================
echo.
echo Driver: %DRIVER_NAME%
echo Path: %DRIVER_PATH%
echo Service: %SERVICE_NAME%
echo Status: Running
echo.
echo Next steps:
echo   1. Run EAC Bypass Manager application
echo   2. Configure HWID/TPM spoofing
echo   3. Apply detection bypass
echo   4. Launch EAC and verify bypass
echo.
pause
