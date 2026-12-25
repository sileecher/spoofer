# EAC Hooker - Build Options

## VS Code'dan Build - 3 Farklı Yol

### Yol 1: PowerShell Script (En Kolay) ✅

VS Code Terminal'de:
```bash
cd ring0/EacHooker
.\build-vscode.ps1
```

**Avantajları:**
- Tek komutla configure + build
- Otomatik output gösterimi

---

### Yol 2: CMake Komutları (Manuel)

VS Code Terminal'de:
```bash
cd ring0/EacHooker

# Configure
cmake -G "Visual Studio 17 2022" -A x64 -S . -B build

# Build
cmake --build build --config Release
```

**Avantajları:**
- Tam kontrol
- Hata ayıklama kolay

---

### Yol 3: VS Code Tasks (Entegre)

1. `Ctrl+Shift+P` → `Tasks: Run Task`
2. `Build Driver` seçin

**Önceden tanımlı tasks:**
- Configure CMake
- Build Driver
- Clean & Rebuild

---

## Ön Gereksinimler

### VS Code Uzantıları (Önerilen)

| Uzantı | Açıklama |
|--------|----------|
| **CMake Tools** | CMake entegrasyonu, build, debug |
| **C/C++** | IntelliSense, syntax highlighting |
| **PowerShell** | Script desteği |

### Sistem Gereksinimleri

- **Windows 10/11**
- **CMake v3.20+** (VS Code ile gelir)
- **Visual Studio 2022** (WDK ile birlikte)

---

## Hızlı Başlangıç

```bash
# VS Code'da terminal açın (Ctrl+`)
cd ring0/EacHooker
.\build-vscode.ps1
```

Build tamamlandığında:
```
build/bin/
├── EacHooker.sys   # Ana driver
├── EacHooker.pdb   # Debug symbols
└── EacHooker.inf   # INF dosyası
```

---

## Test Etme

```cmd
# Driver'ı kopyala
xcopy build\bin\EacHooker.sys C:\Windows\System32\drivers\ /Y

# Service oluştur
sc create EacHooker type= kernel start= demand binPath= "C:\Windows\System32\drivers\EacHooker.sys" DisplayName= "EAC Hooker Driver"

# Service başlat
sc start EacHooker

# Durumu kontrol et
sc query EacHooker
```

---

## VS Code Ayarları

`.vscode/settings.json` dosyası ile:
- CMake otomatik configure
- Build before run
- IntelliSense ayarları

`.vscode/tasks.json` ile:
- Build task'ları
- Clean & rebuild task'ı

---

## Özet

| Yol | Komut | Kullanım |
|-----|-------|----------|
| PowerShell | `.\build-vscode.ps1` | En hızlı yol |
| CMake | `cmake --build build` | Tam kontrol |
| VS Code Tasks | `Ctrl+Shift+P` → Tasks | Entegre |

**Önerilen:** PowerShell script ile başlayın, sonra CMake komutlarını deneyin.