# PowerShell Profile Düzeltme Scripti
# OneDrive'daki profile.ps1 dosyası için

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  PowerShell Profile Düzeltme" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$profilePath = "$env:OneDrive\Belgeler\WindowsPowerShell\profile.ps1"

if (Test-Path $profilePath) {
    Write-Host "[+] Profile found: $profilePath" -ForegroundColor Green
    
    # Unsigned script'leri çalıştırma izni ver
    Write-Host "[+] Setting execution policy..." -ForegroundColor Cyan
    Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass -Force
    
    # Profile'ı yükle
    Write-Host "[+] Loading profile..." -ForegroundColor Cyan
    . $profilePath
    
    Write-Host "[+] Profile loaded successfully!" -ForegroundColor Green
    Write-Host ""
    Write-Host "========================================" -ForegroundColor Cyan
    Write-Host "  Profile Check Complete" -ForegroundColor Cyan
    Write-Host "========================================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "PowerShell Version: $($PSVersionTable.PSVersion)" -ForegroundColor Green
    Write-Host "Execution Policy: $((Get-ExecutionPolicy -Scope Process).ToString())" -ForegroundColor Green
} else {
    Write-Host "[!] Profile not found: $profilePath" -ForegroundColor Yellow
    Write-Host "[!] Creating sample profile..." -ForegroundColor Cyan
    
    # Sample profile oluştur
    $profileDir = Split-Path $profilePath -Parent
    if (-not (Test-Path $profileDir)) {
        New-Item -ItemType Directory -Path $profileDir -Force | Out-Null
    }
    
    $sampleContent = @"
# PowerShell Profile - Sample
# Created: $(Get-Date -Format "yyyy-MM-dd HH:mm:ss")

Write-Host "Welcome to PowerShell!" -ForegroundColor Green
Write-Host "This is your custom PowerShell profile." -ForegroundColor Cyan
Write-Host ""

# Aliases
Set-Alias ll Get-ChildItem
Set-Alias grep Select-String

# Functions
function Get-MyProcesses {
    Get-Process | Where-Object { $_.ProcessName -like "*vs*" }
}

Write-Host "Profile loaded successfully!" -ForegroundColor Green
"@
    
    Set-Content -Path $profilePath -Value $sampleContent
    Write-Host "[+] Sample profile created!" -ForegroundColor Green
}

Write-Host ""
Write-Host "Next steps:" -ForegroundColor Cyan
Write-Host "  1. Restart PowerShell or run: . $PROFILE"
Write-Host "  2. Run: .\build-driver.ps1 to build EAC Hooker"
Write-Host "  3. Run: .\install-hooker.bat to install the driver"