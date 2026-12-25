# VS Code için Build Script
# Bu scripti VS Code Terminal'den çalıştırın: .\build-vscode.ps1

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  EAC Hooker - VS Code Build" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan

# Adım 1: CMake configure
Write-Host "`n[1/3] Configuring with CMake..." -ForegroundColor Yellow
cmake -G "Visual Studio 17 2022" -A x64 -S . -B build

if ($LASTEXITCODE -eq 0) {
    Write-Host "[OK] CMake configure successful" -ForegroundColor Green
} else {
    Write-Host "[!] CMake configure failed" -ForegroundColor Red
    exit $LASTEXITCODE
}

# Adım 2: Build
Write-Host "`n[2/3] Building driver..." -ForegroundColor Yellow
cmake --build build --config Release

if ($LASTEXITCODE -eq 0) {
    Write-Host "[OK] Build successful" -ForegroundColor Green
} else {
    Write-Host "[!] Build failed" -ForegroundColor Red
    exit $LASTEXITCODE
}

# Adım 3: Output
Write-Host "`n[3/3] Build complete!" -ForegroundColor Green
Write-Host "`nOutput files:" -ForegroundColor Cyan
Get-ChildItem build\bin\*.sys, build\bin\*.pdb, build\bin\*.inf -ErrorAction SilentlyContinue | 
    ForEach-Object { Write-Host "  - $($_.Name) ($([math]::Round($_.Length/1KB)) KB)" }

Write-Host "`nNext steps:" -ForegroundColor Cyan
Write-Host "  1. Copy to drivers folder: xcopy build\bin\EacHooker.sys C:\Windows\System32\drivers\ /Y"
Write-Host "  2. Install service: sc create EacHooker type= kernel start= demand binPath= `"`$env:SystemRoot\System32\drivers\EacHooker.sys`"`"
Write-Host "  3. Start service: sc start EacHooker"
