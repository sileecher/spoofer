# EAC Hooker Driver Build Script
# This script builds the EAC bypass driver using Visual Studio Build Tools

param(
    [string]$Configuration = "Release",
    [string]$Platform = "x64",
    [string]$OutputPath = ".\output",
    [switch]$SignDriver,
    [string]$CertThumbprint
)

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  EAC Hooker Driver Build Script" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Configuration
# Solution path - driver files are in parent directory
$SolutionPath = Join-Path $PSScriptRoot "..\EacHooker\EacHooker.sln"
$OutputDir = Join-Path $PSScriptRoot $OutputPath
$BinDir = Join-Path $OutputDir "bin"
$DriverDir = Join-Path $OutputDir "driver"

Write-Host "[+] Configuration:" -ForegroundColor Green
Write-Host "    Configuration: $Configuration"
Write-Host "    Platform: $Platform"
Write-Host "    Output Path: $OutputPath"
Write-Host "    Sign Driver: $SignDriver"
Write-Host ""

# Check prerequisites
Write-Host "[+] Checking prerequisites..." -ForegroundColor Cyan

# Check for Visual Studio Build Tools
$vswherePath = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
if (Test-Path $vswherePath) {
    $vsInstances = & $vswherePath -products * -version "[16,)"
    if ($vsInstances) {
        Write-Host "[+] Visual Studio Build Tools found" -ForegroundColor Green
    } else {
        Write-Host "[!] Visual Studio Build Tools not found" -ForegroundColor Yellow
    }
} else {
    Write-Host "[!] vswhere.exe not found" -ForegroundColor Yellow
}

# Check for WDK
$wdkPath = "${env:ProgramFiles}\Windows Kits\10\Include"
if (Test-Path $wdkPath) {
    Write-Host "[+] Windows Driver Kit found" -ForegroundColor Green
} else {
    Write-Host "[!] Windows Driver Kit not found" -ForegroundColor Yellow
}

# Check for SignTool
$signToolPath = "${env:ProgramFiles(x86)}\Windows Kits\10\bin\x64\signtool.exe"
if (Test-Path $signToolPath) {
    Write-Host "[+] SignTool found" -ForegroundColor Green
} else {
    Write-Host "[!] SignTool not found" -ForegroundColor Yellow
}

# Build driver
Write-Host ""
Write-Host "[+] Building driver..." -ForegroundColor Cyan

# Create output directories
New-Item -ItemType Directory -Path $OutputDir -Force | Out-Null
New-Item -ItemType Directory -Path $BinDir -Force | Out-Null
New-Item -ItemType Directory -Path $DriverDir -Force | Out-Null

# Build using MSBuild
# Try to find MSBuild using vswhere first
$vswherePath = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$msbuildPath = $null

# Try vswhere first
if (Test-Path $vswherePath) {
    Write-Host "[+] vswhere.exe found, querying MSBuild path..." -ForegroundColor Cyan
    
    # vswhere'dan MSBuild yolu al - output string veya array olabilir
    $vsInstances = & $vswherePath -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\Current\Bin\MSBuild.exe
    
    if ($vsInstances) {
        Write-Host "[+] vswhere returned: $vsInstances" -ForegroundColor Green
        
        # vswhere string veya array döndürebilir
        if ($vsInstances -is [string]) {
            $msbuildPath = $vsInstances
        } elseif ($vsInstances -is [array] -and $vsInstances.Count -gt 0) {
            $msbuildPath = $vsInstances[0]
        }
        
        # vswhere'dan gelen path'i doğrula
        if (-not (Test-Path $msbuildPath)) {
            Write-Host "[!] vswhere path not found: $msbuildPath" -ForegroundColor Yellow
            $msbuildPath = $null
        }
    } else {
        Write-Host "[!] vswhere returned empty result" -ForegroundColor Yellow
    }
} else {
    Write-Host "[!] vswhere.exe not found at $vswherePath" -ForegroundColor Yellow
}

# Fallback MSBuild path - localindeki doğru yere göre
if (-not $msbuildPath -or -not (Test-Path $msbuildPath)) {
    Write-Host "[!] vswhere returned null or path not found, trying fallback paths..." -ForegroundColor Yellow
    
    # Fallback yolları - sırayla dene
    # D:\DevTools\Cpp\EWDK\Program Files\Microsoft Visual Studio\18\BuildTools\MSBuild\Current\Bin\amd64\MSBuild.exe
    $fallbackPaths = @(
        "D:\DevTools\Cpp\EWDK\Program Files\Microsoft Visual Studio\18\BuildTools\MSBuild\Current\Bin\amd64\MSBuild.exe",
        "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe",
        "C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe",
        "C:\Program Files (x86)\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe",
        "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
    )
    
    foreach ($path in $fallbackPaths) {
        if (Test-Path $path) {
            $msbuildPath = $path
            Write-Host "[+] Found MSBuild at fallback: $path" -ForegroundColor Green
            break
        }
    }
}

Write-Host "[+] MSBuild path: $msbuildPath" -ForegroundColor Cyan

if (Test-Path $msbuildPath) {
    Write-Host "[+] Building solution: $SolutionPath" -ForegroundColor Green
    
    # Determine if WDK is available for standalone vs full WDK builds
    $useWdkStandalone = -not (Test-Path "${env:ProgramFiles}\Windows Kits\10\Include\10.0.*\ntddk.h")
    
    # Build properties
    $buildProps = @(
        "/p:Configuration=$Configuration",
        "/p:Platform=$Platform",
        "/p:OutDir=$BinDir\",
        "/p:IntDir=$OutputDir\obj\",
        "/p:SignType=$($SignDriver ? 'Test' : 'None')"
    )
    
    # Add WDK mode-specific properties
    if ($useWdkStandalone) {
        Write-Host "[+] Building in WDK standalone mode" -ForegroundColor Cyan
        $buildProps += "/p:AdditionalOptions=/D__WDK_STANDALONE__=/D__WDK__=0"
    } else {
        Write-Host "[+] Building in WDK full mode" -ForegroundColor Cyan
        $buildProps += "/p:AdditionalOptions=/D__WDK__=1"
    }
    
    & $msbuildPath $SolutionPath @buildProps
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "[+] Build successful" -ForegroundColor Green
    } else {
        Write-Host "[!] Build failed (Exit code: $LASTEXITCODE)" -ForegroundColor Red
        exit $LASTEXITCODE
    }
} else {
    Write-Host "[!] MSBuild not found - build skipped" -ForegroundColor Yellow
    Write-Host "[!] You can manually build using: msbuild $SolutionPath /p:Configuration=$Configuration /p:Platform=$Platform" -ForegroundColor Yellow
}

# Copy driver files to output
Write-Host ""
Write-Host "[+] Copying driver files..." -ForegroundColor Cyan

# Copy .sys file
$sysFile = Join-Path $BinDir "EacHooker.sys"
if (Test-Path $sysFile) {
    Copy-Item $sysFile $DriverDir -Force
    Write-Host "[+] Driver binary copied: EacHooker.sys -> $DriverDir" -ForegroundColor Green
    
    # Also copy to System32\drivers for easy installation
    $system32DriverPath = "$env:SystemRoot\System32\drivers"
    if (Test-Path $system32DriverPath) {
        Copy-Item $sysFile "$system32DriverPath\EacHooker.sys" -Force
        Write-Host "[+] Driver binary copied to System32\drivers" -ForegroundColor Green
    }
} else {
    Write-Host "[!] Driver binary not found: EacHooker.sys" -ForegroundColor Yellow
}

# Copy .inf file
$infFile = Join-Path $BinDir "EacHooker.inf"
if (Test-Path $infFile) {
    Copy-Item $infFile $DriverDir -Force
    Write-Host "[+] INF file copied: EacHooker.inf -> $DriverDir" -ForegroundColor Green
}

# Copy .cat file (if signed)
$catFile = Join-Path $BinDir "EacHooker.cat"
if (Test-Path $catFile) {
    Copy-Item $catFile $DriverDir -Force
    Write-Host "[+] Catalog file copied: EacHooker.cat -> $DriverDir" -ForegroundColor Green
}

# Sign driver if requested
if ($SignDriver) {
    Write-Host ""
    Write-Host "[+] Signing driver..." -ForegroundColor Cyan
    
    if (Test-Path $signToolPath) {
        $certParam = if ($CertThumbprint) {
            "/s /n $CertThumbprint"
        } else {
            "/a"
        }
        
        & $signToolPath sign $certParam "/t http://timestamp.digicert.com" "$DriverDir\EacHooker.sys"
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "[+] Driver signed successfully" -ForegroundColor Green
        } else {
            Write-Host "[!] Driver signing failed" -ForegroundColor Red
        }
    } else {
        Write-Host "[!] SignTool not found for signing" -ForegroundColor Yellow
    }
}

# Create package
Write-Host ""
Write-Host "[+] Creating installation package..." -ForegroundColor Cyan

# Create package directory
$packageDir = Join-Path $OutputDir "package"
New-Item -ItemType Directory -Path $packageDir -Force | Out-Null

# Copy all driver files to package
Copy-Item "$DriverDir\*" $packageDir -Recurse -Force

# Copy installer script
Copy-Item "$PSScriptRoot\install-hooker.bat" $packageDir -Force

# Create package manifest
$manifest = @{
    Name = "EAC Hooker Driver"
    Version = "1.0.0.0"
    Architecture = $Platform
    BuildDate = Get-Date -Format "yyyy-MM-dd HH:mm:ss"
    Files = @{
        Driver = "EacHooker.sys"
        INF = "EacHooker.inf"
        Catalog = "EacHooker.cat"
        Installer = "install-hooker.bat"
    }
}

$manifest | ConvertTo-Json | Out-File (Join-Path $packageDir "manifest.json")

Write-Host "[+] Package created: $packageDir" -ForegroundColor Green

# Summary
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Build Complete" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Output Directory: $OutputDir" -ForegroundColor Green
Write-Host "Package Directory: $packageDir" -ForegroundColor Green
Write-Host ""
Write-Host "Next steps:" -ForegroundColor Cyan
Write-Host "  1. Run install-hooker.bat to install the driver"
Write-Host "  2. Launch EAC Bypass Manager application"
Write-Host "  3. Configure and apply HWID/TPM spoofing"
Write-Host ""
