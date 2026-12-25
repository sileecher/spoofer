# EAC Hooker Driver - build-driver.ps1 Düzeltme

## Sorun
`build-driver.ps1` dosyasında git merge çakışması işaretleri var:
```
<<<<<<< Updated upstream
=======
>>>>>>> main
```

Bu işaretler PowerShell için geçersiz syntax ve dosyanın çalışmasını engelliyor.

## Çözüm Seçenekleri

### Seçenek 1: Otomatik Düzeltme (Önerilen)
Yeni oluşturulan `fix-build-driver.ps1` betiğini çalıştır:

```powershell
# Kullanıcı lokalindeki dosyaya göre path
.\ring0\scripts\fix-build-driver.ps1 `
    -Path "D:\spoofer\spoofer\HWIDSpoof\HardwareInfoCpp\ring0\scripts\build-driver.ps1"
```

Bu betik:
- Merge conflict işaretlerini otomatik kaldırır
- Orijinal dosyanın yedeğini alır (`build-driver.ps1.backup`)
- Düzeltmeyi dosyaya kaydeder

### Seçenek 2: Manuel Düzeltme
`build-driver.ps1` dosyasını bir metin editörü ile aç ve şu adımları izle:

1. **Satır 133 civarını bul** - Orada `<<<<<<< Updated upstream` göreceksin
2. **Conflict bloklarını kaldır** - Şunları sil:
   ```
   <<<<<<< Updated upstream
   ... (bu satırlar arasındakiler) ...
   =======
   ... (bu satırlar arasındakiler) ...
   >>>>>>> main
   ```
3. **Kaydet** - Dosyayı kaydet ve PowerShell'de tekrar çalıştır

### Seçenek 3: GitHub'dan Yeniden İndir
GitHub'daki son halini doğrudan kullan:

```powershell
# GitHub'dan son halini indir
$githubUrl = "https://raw.githubusercontent.com/sileecher/spoofer/main/ring0/scripts/build-driver.ps1"
Invoke-WebRequest -Uri $githubUrl -OutFile "D:\spoofer\spoofer\HWIDSpoof\HardwareInfoCpp\ring0\scripts\build-driver.ps1"
```

## Test Etme
Düzeltmeden sonra:
```powershell
# PowerShell'de syntax kontrolü
powershell.exe -Command "Get-Command .\build-driver.ps1"  # Syntax hatası olmamalı

# Çalıştırma
.\build-driver.ps1 -Configuration Release -Platform x64
```

## Kaynaklar
- **GitHub**: https://github.com/sileecher/spoofer/blob/main/ring0/scripts/build-driver.ps1
- **Yedek**: `build-driver.ps1.backup` (otomatik oluşturulur)
- **Fix Script**: `ring0/scripts/fix-build-driver.ps1`

## Özet
Sorun: Git merge çakışması işaretleri  
Çözüm: `fix-build-driver.ps1` çalıştır veya manuel düzelt  
Sonuç: `build-driver.ps1` düzgün çalışacak
