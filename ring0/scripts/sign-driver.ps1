# EAC Hooker Driver Signing Script
# This script signs the EAC bypass driver with a certificate

param(
    [string]$DriverPath = ".\EacHooker.sys",
    [string]$CertPath = ".\EacHooker.cat",
    [string]$CertThumbprint,
    [string]$CertStore = "My",
    [string]$TimestampServer = "http://timestamp.digicert.com",
    [switch]$SelfSign,
    [switch]$TestSign
)

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  EAC Hooker Driver Signing Script" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Check for SignTool
$signToolPath = "${env:ProgramFiles(x86)}\Windows Kits\10\bin\x64\signtool.exe"

if (-not (Test-Path $signToolPath)) {
    Write-Host "[!] SignTool not found at $signToolPath" -ForegroundColor Red
    exit 1
}

Write-Host "[+] SignTool found: $signToolPath" -ForegroundColor Green
Write-Host ""

# Get certificate
if ($SelfSign) {
    Write-Host "[+] Creating self-signed certificate..." -ForegroundColor Cyan
    
    $certSubject = "CN=EAC Hooker Driver"
    $certPath = "Cert:\LocalMachine\$CertStore"
    
    # Check if certificate already exists
    $cert = Get-ChildItem -Path $certPath | Where-Object { $_.Subject -like "*$certSubject*" } | Select-Object -First 1
    
    if (-not $cert) {
        Write-Host "[+] Creating new self-signed certificate..." -ForegroundColor Green
        
        $cert = New-SelfSignedCertificate `
            -Subject $certSubject `
            -CertStoreLocation $certPath `
            -KeyAlgorithm RSA `
            -KeyLength 2048 `
            -KeyUsage KeySignature, DataEncipherment `
            -Type DocumentEncryptionCert `
            -HashAlgorithm SHA256
        
        Write-Host "[+] Certificate created: $($cert.Thumbprint)" -ForegroundColor Green
    } else {
        Write-Host "[+] Existing certificate found: $($cert.Thumbprint)" -ForegroundColor Green
    }
    
    $CertThumbprint = $cert.Thumbprint
}

# Sign driver
if (Test-Path $DriverPath) {
    Write-Host "[+] Signing driver: $DriverPath" -ForegroundColor Cyan
    
    $signParams = @()
    
    if ($CertThumbprint) {
        $signParams += "/s"
        $signParams += "/n"
        $signParams += $CertThumbprint
    } elseif ($TestSign) {
        $signParams += "/a"
    }
    
    if ($TestSign) {
        $signParams += "/t"
        $signParams += $TimestampServer
    }
    
    & $signToolPath sign @signParams "/f" $DriverPath
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "[+] Driver signed successfully" -ForegroundColor Green
    } else {
        Write-Host "[!] Driver signing failed" -ForegroundColor Red
        exit $LASTEXITCODE
    }
} else {
    Write-Host "[!] Driver path not found: $DriverPath" -ForegroundColor Yellow
}

# Sign catalog if provided
if ($CertPath -and (Test-Path $CertPath)) {
    Write-Host ""
    Write-Host "[+] Signing catalog: $CertPath" -ForegroundColor Cyan
    
    $signParams = @()
    
    if ($CertThumbprint) {
        $signParams += "/s"
        $signParams += "/n"
        $signParams += $CertThumbprint
    }
    
    if ($TestSign) {
        $signParams += "/t"
        $signParams += $TimestampServer
    }
    
    & $signToolPath sign @signParams "/f" $CertPath
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "[+] Catalog signed successfully" -ForegroundColor Green
    } else {
        Write-Host "[!] Catalog signing failed" -ForegroundColor Red
    }
}

# Verify signatures
Write-Host ""
Write-Host "[+] Verifying signatures..." -ForegroundColor Cyan

if (Test-Path $DriverPath) {
    Write-Host "[+] Verifying driver signature..." -ForegroundColor Green
    & $signToolPath verify /pa $DriverPath
}

if ($CertPath -and (Test-Path $CertPath)) {
    Write-Host "[+] Verifying catalog signature..." -ForegroundColor Green
    & $signToolPath verify /pa $CertPath
}

# Summary
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Signing Complete" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

if ($SelfSign) {
    Write-Host "Certificate Thumbprint: $CertThumbprint" -ForegroundColor Green
    Write-Host "Certificate Store: $CertStore" -ForegroundColor Green
    Write-Host ""
}

Write-Host "Signed Files:" -ForegroundColor Cyan
if (Test-Path $DriverPath) {
    Write-Host "  - $DriverPath" -ForegroundColor White
}
if ($CertPath -and (Test-Path $CertPath)) {
    Write-Host "  - $CertPath" -ForegroundColor White
}
Write-Host ""

Write-Host "Next steps:" -ForegroundColor Cyan
Write-Host "  1. Install the driver using install-hooker.bat"
Write-Host "  2. If using test signing, enable test signing mode"
Write-Host "  3. Launch EAC Bypass Manager to verify"
Write-Host ""
