# EAC Hooker Driver - Simple Build Script
# Bu script, WDK kuruluysa driver'ı build eder
# VS Code'dan Terminal'den çalıştırılabilir: .\build-driver-simple.ps1

param(
    [string]$Configuration = "Release",
    [string]$Platform = "x64",
    [string]$OutputPath = ".\build-output",
    [switch]$Install
)

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  EAC Hooker - Simple Driver Build" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Adım 1: Gerekli araçları kontrol et
Write-Host "[1/5] Checking prerequisites..." -ForegroundColor Yellow

$hasWDK = $false
$hasCMake = $false
$hasVS = $false

# WDK kontrolü
$wdkPath = "${env:ProgramFiles}\Windows Kits\10\Include"
if (Test-Path $wdkPath) {
    $latestWDK = Get-ChildItem $wdkPath | Sort-Object Name -Descending | Select-Object -First 1
    Write-Host "  [OK] WDK found: $latestWDK" -ForegroundColor Green
    $hasWDK = $true
} else {
    Write-Host "  [!] WDK not found at $wdkPath" -ForegroundColor Yellow
}

# CMake kontrolü
if (Get-Command cmake -ErrorAction SilentlyContinue) {
    $cmakeVersion = cmake --version | Select-Object -First 1
    Write-Host "  [OK] CMake found: $cmakeVersion" -ForegroundColor Green
    $hasCMake = $true
} else {
    Write-Host "  [!] CMake not in PATH" -ForegroundColor Yellow
}

# Visual Studio kontrolü
$vsPath = "${env:ProgramFiles(x86)}\Microsoft Visual Studio"
if (Test-Path $vsPath) {
    $vsInstances = Get-ChildItem $vsPath -Directory | Where-Object { $_.Name -match "20[0-9][0-9]" }
    if ($vsInstances) {
        Write-Host "  [OK] Visual Studio found" -ForegroundColor Green
        $hasVS = $true
    }
} else {
    Write-Host "  [!] Visual Studio not found at $vsPath" -ForegroundColor Yellow
}

# MSBuild kontrolü (CMake için gerekli)
$msbuildPath = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe"
if (Test-Path $msbuildPath) {
    Write-Host "  [OK] MSBuild found" -ForegroundColor Green
} else {
    Write-Host "  [!] MSBuild not found at $msbuildPath" -ForegroundColor Yellow
}

# Adım 2: Build klasörlerini hazırla
Write-Host ""
Write-Host "[2/5] Preparing build directories..." -ForegroundColor Yellow

$ScriptRoot = Split-Path $MyInvocation.MyCommand.Path
$ProjectRoot = Join-Path $ScriptRoot "..\EacHooker"
$BuildDir = Join-Path $ScriptRoot $OutputPath
$BinDir = Join-Path $BuildDir "bin"

New-Item -ItemType Directory -Path $BuildDir, $BinDir -Force | Out-Null
Write-Host "  [OK] Build directory: $BuildDir" -ForegroundColor Green

# Adım 3: Driver build
Write-Host ""
Write-Host "[3/5] Building driver..." -ForegroundColor Yellow

if ($hasCMake) {
    Write-Host "  Building with CMake..." -ForegroundColor Cyan
    
    # Build klasörüne geç
    Push-Location $BuildDir
    
    # CMake configure
    Write-Host "  Configuring CMake..." -ForegroundColor Cyan
    cmake -G "Visual Studio 17 2022" -A x64 `
        -DCMAKE_BUILD_TYPE=$Configuration `
        -S $ProjectRoot `
        -B .
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  [OK] CMake configure successful" -ForegroundColor Green
    } else {
        Write-Host "  [!] CMake configure failed" -ForegroundColor Yellow
    }
    
    # CMake build
    Write-Host "  Building driver..." -ForegroundColor Cyan
    cmake --build . --config $Configuration
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  [OK] Build successful" -ForegroundColor Green
    } else {
        Write-Host "  [!] Build failed" -ForegroundColor Yellow
    }
    
    Pop-Location
} else {
    Write-Host "  [!] CMake not available, skipping CMake build" -ForegroundColor Yellow
}

# Adım 4: Output dosyalarını kopyala
Write-Host ""
Write-Host "[4/5] Copying output files..." -ForegroundColor Yellow

$DriverFile = Join-Path $BinDir "EacHooker.sys"
if (Test-Path $DriverFile) {
    Copy-Item $DriverFile -Destination $BinDir -Force
    Write-Host "  [OK] Copied: EacHooker.sys" -ForegroundColor Green
} else {
    Write-Host "  [!] Driver not found: EacHooker.sys" -ForegroundColor Yellow
}

# INF dosyası
$InfFile = Join-Path $ProjectRoot "EacHooker.inf"
if (Test-Path $InfFile) {
    Copy-Item $InfFile -Destination $BinDir -Force
    Write-Host "  [OK] Copied: EacHooker.inf" -ForegroundColor Green
}

# PDB dosyası
$PdbFile = Join-Path $BinDir "EacHooker.pdb"
if (Test-Path $PdbFile) {
    Copy-Item $PdbFile -Destination $BinDir -Force
    Write-Host "  [OK] Copied: EacHooker.pdb" -ForegroundColor Green
}

# Adım 5: Install (isteğe bağlı)
if ($Install) {
    Write-Host ""
    Write-Host "[5/5] Installing driver..." -ForegroundColor Yellow
    
    $DestinationPath = "$env:SystemRoot\System32\drivers\EacHooker.sys"
    Copy-Item $DriverFile -Destination $DestinationPath -Force
    
    # Service oluştur
    $serviceName = "EacHooker"
    $serviceExists = Get-Service -Name $serviceName -ErrorAction SilentlyContinue
    
    if (-not $serviceExists) {
        Write-Host "  Creating service: $serviceName..." -ForegroundColor Cyan
        sc.exe create $serviceName `
            type= kernel `
            start= demand `
            error= normal `
            binPath= $DestinationPath `
            DisplayName= "EAC Hooker Driver"
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "  [OK] Service created" -ForegroundColor Green
        }
    } else {
        Write-Host "  [i] Service already exists" -ForegroundColor Cyan
    }
    
    # Service başlat
    Write-Host "  Starting service..." -ForegroundColor Cyan
    sc.exe start $serviceName
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  [OK] Service started" -ForegroundColor Green
    } else {
        Write-Host "  [i] Service may need reboot" -ForegroundColor Cyan
    }
}

# Özet
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Build Complete!" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Output Directory: $BuildDir" -ForegroundColor Green
Write-Host ""
Write-Host "Generated Files:" -ForegroundColor Cyan
Get-ChildItem $BinDir -File | ForEach-Object {
    Write-Host "  - $($_.Name) ($([math]::Round($_.Length/1KB)) KB)" -ForegroundColor White
}
Write-Host ""
Write-Host "Next Steps:" -ForegroundColor Cyan
Write-Host "  1. Run install-hooker.bat to install the driver"
Write-Host "  2. Launch EAC Bypass Manager to verify"
Write-Host "  3. Test HWID/TPM spoofing features"
Write-Host ""