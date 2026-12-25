@echo off
:: EAC Hooker - System Verification Wrapper
:: Bu script, PowerShell verify scriptini çalıştırır

echo ========================================
echo   EAC Hooker System Verification
echo ========================================
echo.

:: PowerShell komutunu bul
set "POWERSHELL=powershell"

:: PowerShell sürümünü kontrol et
%POWERSHELL% -Command "Write-Host 'PowerShell version:' $PSVersionTable.PSVersion"

:: Verify scriptini çalıştır
echo.
echo [+] Running verification...
%POWERSHELL% -ExecutionPolicy Bypass -File "%~dp0verify-system.ps1"

echo.
echo ========================================
echo   Verification Complete!
echo ========================================
pause