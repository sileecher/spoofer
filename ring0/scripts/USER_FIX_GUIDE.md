# build-driver.ps1 Düzeltme - Kullanıcıya Yönelik Komutlar

## Sorun
PowerShell'de `.\build-driver.ps1` çalıştırıldığında:
```
At build-driver.ps1:133 char:3
+ <<<<<<< Updated upstream
+   ~
Missing file specification after redirection operator.
```

## Çözüm (3 Seçenek)

### Seçenek 1: Otomatik Düzeltme (Önerilen)

Windows PowerShell'i aç ve çalıştır:

```powershell
# 1. Düzeltme scriptini indir
Invoke-WebRequest -Uri "https://raw.githubusercontent.com/sileecher/spoofer/main/ring0/scripts/fix-build-driver-simple.ps1" -OutFile "D:\spoofer\spoofer\HWIDSpoof\HardwareInfoCpp\ring0\scripts\fix-build-driver-simple.ps1"

# 2. Düzeltmeyi çalıştır
cd "D:\spoofer\spoofer\HWIDSpoof\HardwareInfoCpp\ring0\scripts"
powershell -ExecutionPolicy Bypass -File .\fix-build-driver-simple.ps1

# 3. Test et
.\build-driver.ps1
```

### Seçenek 2: Manuel Düzeltme (Notepad ile)

```powershell
# Dosyayı Notepad ile aç
notepad "D:\spoofer\spoofer\HWIDSpoof\HardwareInfoCpp\ring0\scripts\build-driver.ps1"

# Satır 133 civarında şöyle bir şey göreceksin:

<<<<<<< Updated upstream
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
=======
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
>>>>>>> main

# Sile: <<<<<<< Updated upstream ile >>>>>>> main arasındaki tüm bloğu
# Kaydet (Ctrl+S)
```

### Seçenek 3: GitHub'dan Yeniden İndir

```powershell
# GitHub'daki son halini indir
$githubUrl = "https://raw.githubusercontent.com/sileecher/spoofer/main/ring0/scripts/build-driver.ps1"
Invoke-WebRequest -Uri $githubUrl -OutFile "D:\spoofer\spoofer\HWIDSpoof\HardwareInfoCpp\ring0\scripts\build-driver.ps1"

# Test et
.\build-driver.ps1
```

## Düzeltme Sonrası Test

```powershell
cd "D:\spoofer\spoofer\HWIDSpoof\HardwareInfoCpp\ring0\scripts"

# Syntax kontrolü
powershell.exe -Command ".\build-driver.ps1" -WhatIf

# Gerçek build
.\build-driver.ps1 -Configuration Release -Platform x64
```

## Özet

| Adım | Komut |
|------|-------|
| 1. Düzelt | `.\fix-build-driver-simple.ps1` |
| 2. Test | `.\build-driver.ps1` |
| 3. Build | `.\build-driver.ps1 -Configuration Release -Platform x64` |

## Kaynaklar
- **GitHub**: https://github.com/sileecher/spoofer
- **build-driver.ps1**: https://github.com/sileecher/spoofer/blob/main/ring0/scripts/build-driver.ps1
- **Fix Script**: https://github.com/sileecher/spoofer/blob/main/ring0/scripts/fix-build-driver-simple.ps1
