# Simple fix for build-driver.ps1 merge conflict markers
# Run this on Windows: powershell -ExecutionPolicy Bypass -File fix-build-driver-simple.ps1

$filePath = "D:\spoofer\spoofer\HWIDSpoof\HardwareInfoCpp\ring0\scripts\build-driver.ps1"

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Fix build-driver.ps1 Merge Conflicts" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Read the file
$content = Get-Content $filePath -Raw
Write-Host "[+] Reading: $filePath" -ForegroundColor Green

# Show conflict markers found
$conflictCount = ($content -match "<<<<<<" | Measure-Object).Count
Write-Host "[+] Found $conflictCount conflict marker blocks" -ForegroundColor Green

# Show lines around conflict
if ($content -match "<<<<<<< Updated upstream") {
    $lines = $content -split "`r?`n"
    for ($i = 0; $i -lt $lines.Count; $i++) {
        if ($lines[$i] -match "<<<<<<< Updated upstream") {
            Write-Host ""
            Write-Host "[!] Conflict at line $($i+1):" -ForegroundColor Yellow
            $lines[$i..($i+5)] -join "`n"
        }
    }
}

# Backup original file
$backupPath = "$filePath.original"
Copy-Item $filePath $backupPath -Force
Write-Host "[+] Backup saved to: $backupPath" -ForegroundColor Green

# Remove merge conflict blocks
# Pattern: <<<<<<< Updated upstream ... ======= ... >>>>>>> branch
$fixedContent = $content -replace '(?s)<<<<<<< Updated upstream\s*\r?\n(.*?)\s*=======\s*\r?\n(.*?)\s*>>>>>>>.*?\r?\n?', {
    param($match)
    $before = $match.Groups[1].Value.Trim()
    $after = $match.Groups[2].Value.Trim()
    
    # Return the "after" part (what we want to keep)
    # Usually the part after =======
    $after
}

# Save fixed content
$fixedContent | Set-Content $filePath -NoNewline
Write-Host "[+] Fixed content saved to: $filePath" -ForegroundColor Green

# Verify fix
$verifyContent = Get-Content $filePath -Raw
if ($verifyContent -notmatch "<<<<<<<") {
    Write-Host ""
    Write-Host "[+] SUCCESS: All merge conflict markers removed!" -ForegroundColor Green
    Write-Host "[+] You can now run: .\build-driver.ps1" -ForegroundColor Green
} else {
    Write-Host ""
    Write-Host "[!] Some conflict markers may remain" -ForegroundColor Yellow
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Fix Complete" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
