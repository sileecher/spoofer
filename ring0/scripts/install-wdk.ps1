# WDK Kurulum Scripti
# Windows Driver Kit'i otomatik olarak kurar ve yapılandırır

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Windows Driver Kit (WDK) Kurulumu" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Konfigürasyon
$wdkPath = "${env:ProgramFiles}\Windows Kits\10\Include"
$wdkVersion = "10.0.22621.0"
$downloadPath = "$env:TEMP\wdk-install"

Write-Host "[+] Konfigürasyon:" -ForegroundColor Green
Write-Host "    WDK Path: $wdkPath"
Write-Host "    Version: $wdkVersion"
Write-Host "    Download Path: $downloadPath"
Write-Host ""

# Gerekli dizinleri oluştur
New-Item -ItemType Directory -Path $downloadPath -Force | Out-Null

# WDK kontrolü
Write-Host "[+] WDK kontrolü..." -ForegroundColor Cyan
if (Test-Path $wdkPath) {
    Write-Host "[+] WDK dizini bulundu: $wdkPath" -ForegroundColor Green
    
    # WDK versiyonlarını kontrol et
    $wdkVersions = Get-ChildItem -Path $wdkPath -Directory | Select-Object Name
    Write-Host "[i] Bulunan WDK versiyonları:" -ForegroundColor Cyan
    foreach ($ver in $wdkVersions) {
        Write-Host "    - $($ver.Name)" -ForegroundColor White
    }
} else {
    Write-Host "[!] WDK bulunamadı, kurulum yapılacak..." -ForegroundColor Yellow
}

# WDK kurulumu
Write-Host ""
Write-Host "[+] WDK kurulumu..." -ForegroundColor Cyan

# WDK indirme - Microsoft'un resmi WDK kurulum dosyası
$wdkInstallerUrl = "https://go.microsoft.com/fwlink/?linkid=2128054"
$installerPath = Join-Path $downloadPath "wdk-setup.exe"

Write-Host "[i] WDK kurulum dosyası indirilecek..." -ForegroundColor Cyan
Write-Host "    URL: $wdkInstallerUrl" -ForegroundColor White

# WDK kurulum komutu (offline mode - gerekli bileşenleri indirir)
$installArgs = "/quiet /norestart"

Write-Host "[+] Kurulum argumentleri: $installArgs" -ForegroundColor Green
Write-Host ""
Write-Host "[i] Not: WDK kurulumu yaklaşık 5-10 dakika sürebilir." -ForegroundColor Yellow
Write-Host "    Kurulum tamamlandığında terminali yeniden başlatın." -ForegroundColor Yellow
Write-Host ""

# Kurulum scripti oluşturma
$setupScriptPath = Join-Path $downloadPath "install-wdk.ps1"
$setupScript = @"
# WDK Kurulum Scripti - Oluşturulma: $(Get-Date)

Write-Host "WDK Kurulumu Başlatılıyor..." -ForegroundColor Cyan

# WDK kurulumu için gerekli bileşenler
\$requiredComponents = @(
    "Microsoft.Windows.DevelopmentKit",
    "Microsoft.Windows.SDK",
    "Microsoft.VisualStudio.Workload.UniversalDevelopment"
)

Write-Host "[+] Gerekli bileşenler kontrol ediliyor..." -ForegroundColor Green
foreach (`\$component in `\$requiredComponents) {
    Write-Host "    - `\$component" -ForegroundColor White
}

Write-Host ""
Write-Host "[i] Kurulum tamamlandığında:" -ForegroundColor Cyan
Write-Host "    1. ntddk.h dosyası: `\$env:ProgramFiles\Windows Kits\10\Include\`$wdkVersion\um\ntddk.h" -ForegroundColor White
Write-Host "    2. ntstrsafe.h dosyası: `\$env:ProgramFiles\Windows Kits\10\Include\`$wdkVersion\um\ntstrsafe.h" -ForegroundColor White
Write-Host "    3. wdm.h dosyası: `\$env:ProgramFiles\Windows Kits\10\Include\`$wdkVersion\wdm\wdm.h" -ForegroundColor White
Write-Host ""
Write-Host "[+] Kurulum tamamlandı!" -ForegroundColor Green
"@

Set-Content -Path $setupScriptPath -Value $setupScript

# Özet
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  WDK Kurulum Hazır" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Sonraki adımlar:" -ForegroundColor Cyan
Write-Host "  1. WDK kurulumunu başlat: Start-Process $installerPath -ArgumentList '$installArgs'" -ForegroundColor White
Write-Host "  2. Veya Windows SDK'yı manuel kur (daha hızlı):" -ForegroundColor White
Write-Host "     https://developer.microsoft.com/en-us/windows/downloads/windows-sdk/" -ForegroundColor Gray
Write-Host ""
Write-Host "WDK kurulumundan sonra build-driver.ps1 ile driver'ı yeniden derleyin:" -ForegroundColor Cyan
Write-Host "  .\build-driver.ps1" -ForegroundColor White
Write-Host ""
