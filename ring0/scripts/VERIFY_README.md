# EAC Hooker - System Verification

## verify-system.ps1 - Sistem Kontrol Scripti

Bu script, sistemin EAC bypass için tamamen hazır olup olmadığını kontrol eder.

### Nasıl Çalıştırılır

```powershell
# PowerShell'de çalıştırın
cd ring0/scripts
.\verify-system.ps1
```

### Kontrol Edilen Konular

| Section | Kontrol Edilen |
|---------|----------------|
| **1. File Structure** | Tüm driver dosyaları (C/H/INF) |
| **2. CMake** | CMake sürümü (≥3.20 önerilir) |
| **3. Visual Studio** | VS + WDK kurulumu |
| **4. Driver Service** | EacHooker servisi |
| **5. Registry** | HWID, Product ID, TPM registry'leri |
| **6. EAC Integration** | EAC klasörleri ve driver konumu |

### Çıktı Örneği

```
========================================
  EAC Hooker System Verification
========================================

[1/6] Checking file structure...
[OK] EacDriver.c - Found - Main driver source (11 KB)
[OK] EacDriver.h - Found - Main driver header (5 KB)
[OK] HwidSpoof.c - Found - HWID spoofing module (10 KB)
...

[2/6] Checking CMake...
[OK] CMake - Installed - cmake version 3.31.10
[OK] CMake Version - OK - v3.31 (required: >=3.20)
...

[6/6] Checking EAC integration...
[OK] EAC Client - Found - 150 items
[OK] EAC Engine - Found - 80 items
...

========================================
  Verification Summary
========================================
Passed:    25
Warnings:  3
Failed:    0

Overall Status: READY
========================================
```

### Sonuç Kategorileri

| Renk | Açıklama |
|------|----------|
| 🟢 Green | Tamam - Sistem hazır |
| 🟡 Yellow | Uyarı - İsteğe bağlı |
| 🔴 Red | Hata - Düzeltme gerekli |

### Öneriler

Script sonunda sistemin durumu ve sonraki adımlar gösterilir:

```
✅ System is ready for EAC bypass!

Next steps:
  1. Build driver: .\build-driver.ps1
  2. Install driver: .\install-hooker.bat
  3. Launch EAC Bypass Manager
  4. Configure and apply profiles
```

### Hızlı Başlangıç

```powershell
# Tüm scriptleri çalıştırın
cd ring0/scripts

# 1. Sistemi kontrol et
.\verify-system.ps1

# 2. Driver'ı build et
.\build-driver.ps1

# 3. Driver'ı yükle
.\install-hooker.bat
```

### VS Code Entegrasyonu

VS Code'da Terminal'den direkt çalıştırın:
```bash
cd ring0/scripts
.\verify-system.ps1
```

### Otomatik Kontrol

Script her çalıştırıldığında:
- ✅ Dosya yapısı kontrol edilir
- ✅ Gerekli araçlar (CMake, VS, WDK) kontrol edilir
- ✅ Driver servisi kontrol edilir
- ✅ Registry ayarları kontrol edilir
- ✅ EAC entegrasyonu kontrol edilir

---

**Not:** Script herhangi bir değişiklik yapmaz - sadece kontrol eder ve rapor verir.