# EAC Hooker System Verification Script
# Bu script, sistemin EAC bypass için hazır olup olmadığını kontrol eder

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  EAC Hooker System Verification" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$ScriptRoot = Split-Path $MyInvocation.MyCommand.Path
$ProjectRoot = Join-Path $ScriptRoot ".."
$DriverRoot = Join-Path $ProjectRoot "EacHooker"

# Sonuçları sakla
$results = @{
    "Passed" = @()
    "Warnings" = @()
    "Failed" = @()
}

# Sonuç ekleme fonksiyonu
function Add-Result {
    param(
        [Parameter(Mandatory=$true)]
        [ValidateSet("Passed", "Warnings", "Failed")]
        [string]$Category,
        
        [Parameter(Mandatory=$true)]
        [string]$Check,
        
        [Parameter(Mandatory=$true)]
        [string]$Status,
        
        [string]$Details = ""
    )
    
    $result = [PSCustomObject]@{
        Check = $Check
        Status = $Status
        Details = $Details
    }
    
    $results[$Category] += $result
    
    $icon = switch ($Category) {
        "Passed" { "[OK]" }
        "Warnings" { "[!]"}
        "Failed" { "[X]" }
    }
    
    $color = switch ($Category) {
        "Passed" { "Green" }
        "Warnings" { "Yellow" }
        "Failed" { "Red" }
    }
    
    Write-Host "$icon $Check - $Status" -ForegroundColor $color
    if ($Details) { Write-Host "    $Details" -ForegroundColor Gray }
}

# ==================== 1. DOSYA YAPISI ====================
Write-Host ""
Write-Host "[1/6] Checking file structure..." -ForegroundColor Yellow

$requiredFiles = @(
    @{Path = "EacDriver.c"; Description = "Main driver source"},
    @{Path = "EacDriver.h"; Description = "Main driver header"},
    @{Path = "HwidSpoof.c"; Description = "HWID spoofing module"},
    @{Path = "HwidSpoof.h"; Description = "HWID spoofing header"},
    @{Path = "TpmSpoof.c"; Description = "TPM spoofing module"},
    @{Path = "TpmSpoof.h"; Description = "TPM spoofing header"},
    @{Path = "EacDetection.c"; Description = "Detection evasion module"},
    @{Path = "EacDetection.h"; Description = "Detection evasion header"},
    @{Path = "RegistryHooks.c"; Description = "Registry hooks module"},
    @{Path = "RegistryHooks.h"; Description = "Registry hooks header"},
    @{Path = "WmiSpoof.c"; Description = "WMI spoofing module"},
    @{Path = "WmiSpoof.h"; Description = "WMI spoofing header"},
    @{Path = "CMakeLists.txt"; Description = "CMake configuration"},
    @{Path = "EacHooker.inf"; Description = "Driver INF file"}
)

foreach ($file in $requiredFiles) {
    $filePath = Join-Path $DriverRoot $file.Path
    if (Test-Path $filePath) {
        $size = (Get-Item $filePath).Length
        Add-Result "Passed" $file.Path "Found" "$($file.Description) ($([math]::Round($size/1KB)) KB)"
    } else {
        Add-Result "Warnings" $file.Path "Missing" $file.Description
    }
}

# ==================== 2. CMAKE ====================
Write-Host ""
Write-Host "[2/6] Checking CMake..." -ForegroundColor Yellow

if (Get-Command cmake -ErrorAction SilentlyContinue) {
    $cmakeVersion = cmake --version | Select-Object -First 1
    $versionNum = $cmakeVersion -replace "[^0-9.]" -split "\." | Select-Object -First 2 -ExpandProperty ToString
    Add-Result "Passed" "CMake" "Installed" "$cmakeVersion"
    
    if ([version]$versionNum -ge [version]"3.20") {
        Add-Result "Passed" "CMake Version" "OK" "v$versionNum (required: >=3.20)"
    } else {
        Add-Result "Warnings" "CMake Version" "Upgrade Recommended" "v$versionNum (recommended: >=3.20)"
    }
} else {
    Add-Result "Failed" "CMake" "Not Found" "Install CMake from https://cmake.org/"
}

# ==================== 3. VISUAL STUDIO ====================
Write-Host ""
Write-Host "[3/6] Checking Visual Studio..." -ForegroundColor Yellow

$vswherePath = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
if (Test-Path $vswherePath) {
    $vsInstances = & $vswherePath -products * -version [16,)
    
    if ($vsInstances) {
        $vsCount = ($vsInstances | Measure-Object).Count
        Add-Result "Passed" "Visual Studio" "Installed" "$vsCount instance(s) found"
        
        foreach ($instance in $vsInstances) {
            $vsName = $instance.instanceId
            $vsPath = $instance.installationPath
            $vsVersion = $instance.installationVersion
            Add-Result "Passed" "  $vsName" "OK" "$vsVersion"
        }
    } else {
        Add-Result "Warnings" "Visual Studio" "Not Found" "Install VS 2019 or later"
    }
} else {
    Add-Result "Warnings" "Visual Studio" "Not Found" "vswhere.exe not found"
}

# WDK kontrolü
$wdkPath = "${env:ProgramFiles}\Windows Kits\10\Include"
if (Test-Path $wdkPath) {
    $latestWDK = Get-ChildItem $wdkPath -Directory | Sort-Object Name -Descending | Select-Object -First 1
    Add-Result "Passed" "Windows Driver Kit" "Installed" "$latestWDK"
} else {
    Add-Result "Warnings" "Windows Driver Kit" "Not Found" "Install WDK from Visual Studio Installer"
}

# ==================== 4. DRIVER SERVICE ====================
Write-Host ""
Write-Host "[4/6] Checking driver service..." -ForegroundColor Yellow

$serviceName = "EacHooker"
$service = Get-Service -Name $serviceName -ErrorAction SilentlyContinue

if ($service) {
    Add-Result "Passed" "Driver Service" "Exists" "$serviceName"
    Add-Result "Passed" "  Status" "$($service.Status)" "StartType: $($service.StartType)"
    
    if ($service.Status -eq "Running") {
        Add-Result "Passed" "  Running" "OK" "Driver is active"
    }
} else {
    Add-Result "Warnings" "Driver Service" "Not Found" "Run install-hooker.bat to install"
}

# ==================== 5. REGISTRY ====================
Write-Host ""
Write-Host "[5/6] Checking registry settings..." -ForegroundColor Yellow

$hwidPath = "HKLM:\SYSTEM\CurrentControlSet\Control\ComputerName\ComputerName"
if (Test-Path $hwidPath) {
    $computerName = (Get-ItemProperty $hwidPath -Name ComputerName -ErrorAction SilentlyContinue).ComputerName
    Add-Result "Passed" "Computer Name" "Available" "$computerName"
} else {
    Add-Result "Warnings" "Computer Name" "Available" "HKLM\SYSTEM\CurrentControlSet\Control\ComputerName"
}

$productIdPath = "HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion"
if (Test-Path $productIdPath) {
    $productId = (Get-ItemProperty $productIdPath -Name ProductId -ErrorAction SilentlyContinue).ProductId
    Add-Result "Passed" "Product ID" "Available" "$productId"
} else {
    Add-Result "Warnings" "Product ID" "Available" "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion"
}

$tpmPath = "HKLM:\HARDWARE\TPM"
if (Test-Path $tpmPath) {
    Add-Result "Passed" "TPM Registry" "Available" "$tpmPath"
} else {
    Add-Result "Warnings" "TPM Registry" "Not Found" "TPM may not be enabled in BIOS"
}

# ==================== 6. EAC INTEGRATION ====================
Write-Host ""
Write-Host "[6/6] Checking EAC integration..." -ForegroundColor Yellow

$eacPaths = @(
    @{Path = "$env:ProgramData\EasyAntiCheat"; Description = "EAC Client"},
    @{Path = "$env:ProgramFiles\EasyAntiCheat"; Description = "EAC Engine"},
    @{Path = "$env:SystemRoot\System32\drivers\EacHooker.sys"; Description = "Driver Location"}
)

foreach ($eacPath in $eacPaths) {
    if (Test-Path $eacPath.Path) {
        $itemCount = (Get-ChildItem $eacPath.Path -Recurse -ErrorAction SilentlyContinue | Measure-Object).Count
        Add-Result "Passed" $eacPath.Description "Found" "$itemCount items"
    } else {
        Add-Result "Warnings" $eacPath.Description "Not Found" "$($eacPath.Path)"
    }
}

# ==================== ÖZET ====================
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Verification Summary" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$totalPassed = ($results["Passed"] | Measure-Object).Count
$totalWarnings = ($results["Warnings"] | Measure-Object).Count
$totalFailed = ($results["Failed"] | Measure-Object).Count

Write-Host "Passed:    $totalPassed" -ForegroundColor Green
Write-Host "Warnings:  $totalWarnings" -ForegroundColor Yellow
Write-Host "Failed:    $totalFailed" -ForegroundColor Red
Write-Host ""

$overallStatus = if ($totalFailed -eq 0) { "READY" } else { "NEEDS ATTENTION" }
Write-Host "Overall Status: $overallStatus" -ForegroundColor $(if ($overallStatus -eq "READY") { "Green" } else { "Yellow" })
Write-Host ""

# ==================== ÖNERİLER ====================
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Recommendations" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

if ($totalFailed -eq 0) {
    Write-Host "✅ System is ready for EAC bypass!" -ForegroundColor Green
    Write-Host ""
    Write-Host "Next steps:" -ForegroundColor Cyan
    Write-Host "  1. Build driver: .\build-driver.ps1"
    Write-Host "  2. Install driver: .\install-hooker.bat"
    Write-Host "  3. Launch EAC Bypass Manager"
    Write-Host "  4. Configure and apply profiles"
} else {
    Write-Host "⚠️ Some items need attention:" -ForegroundColor Yellow
    Write-Host ""
    
    if ($totalWarnings -gt 0) {
        Write-Host "Warnings:" -ForegroundColor Yellow
        $results["Warnings"] | ForEach-Object { Write-Host "  - $($_.Check): $($_.Status)" }
    }
    
    if ($totalFailed -gt 0) {
        Write-Host ""
        Write-Host "Failed items:" -ForegroundColor Red
        $results["Failed"] | ForEach-Object { Write-Host "  - $($_.Check): $($_.Status)" }
    }
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Verification Complete!" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan