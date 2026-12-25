# Fix build-driver.ps1 - Remove git merge conflict markers
# Usage: .\fix-build-driver.ps1 [-Path] "D:\spoofer\spoofer\HWIDSpoof\HardwareInfoCpp\ring0\scripts\build-driver.ps1"

param(
    [string]$Path = ".\ring0\scripts\build-driver.ps1"
)

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Fix build-driver.ps1 Merge Conflicts" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

if (-not (Test-Path $Path)) {
    Write-Host "[!] File not found: $Path" -ForegroundColor Red
    exit 1
}

$content = Get-Content $Path -Raw

# Check for merge conflict markers
if ($content -match "<<<<<<< Updated upstream") {
    Write-Host "[+] Merge conflict markers found in: $Path" -ForegroundColor Green
    
    # Remove merge conflict blocks
    $fixedContent = $content -replace '<<<<<<< Updated upstream\s+.*?=======\s+.*?>>>>>>>.*?$', {
        param($match)
        # Return the content after =======
        $afterEquals = $match.Value -replace '^<<<<<<< Updated upstream\s+', ''
        $afterEquals -replace '^=======\s+', ''
        $afterEquals -replace '^>>>>>>>.*$', ''
    }
    
    # Alternative: simpler regex for conflict blocks
    $fixedContent = $content -replace '(?s)<<<<<<< Updated upstream\r?\n.*?=======\r?\n.*?>>>>>>>.*?\r?\n?', ''
    
    # Save backup
    $backupPath = "$Path.backup"
    Copy-Item $Path $backupPath -Force
    Write-Host "[+] Backup created: $backupPath" -ForegroundColor Green
    
    # Save fixed content
    $fixedContent | Set-Content $Path -NoNewline
    Write-Host "[+] Fixed content saved to: $Path" -ForegroundColor Green
    
    # Verify no more conflicts
    if ($fixedContent -notmatch "<<<<<<<") {
        Write-Host "[+] All merge conflict markers removed!" -ForegroundColor Green
    } else {
        Write-Host "[!] Some conflict markers may remain" -ForegroundColor Yellow
    }
} else {
    Write-Host "[+] No merge conflict markers found in: $Path" -ForegroundColor Green
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Fix Complete" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
