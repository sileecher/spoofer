# EAC Hooker Driver - Build Guide

## VS Code'dan Build

### Ön Gereksinimler

VS Code'dan build yapabilmek için şu araçların kurulu olması gerekir:

1. **CMake** (v3.20 veya üzeri)
   ```bash
   cmake --version
   ```

2. **Visual Studio Build Tools** (2019 veya 2022)
   - WDK (Windows Driver Kit) ile birlikte gelir

3. **Windows Driver Kit (WDK)**
   - VS kurulumu sırasında seçilebilir

### Adım 1: VS Code'da Aç

1. VS Code'u açın
2. `Ctrl+Shift+P` → `File: Open Folder`
3. `C:\projects\spoofer\ring0\EacHooker` klasörünü seçin

### Adım 2: Terminal Açın

VS Code'da Terminal açın:
- `Ctrl+` (backtick) veya
- View → Terminal

### Adım 3: Build Komutları

#### Seçenek A: CMake ile Build (Önerilen)

```bash
# CMake ile configure
cmake -G "Visual Studio 17 2022" -A x64 -S . -B build

# Build
cmake --build build --config Release
```

#### Seçenek B: PowerShell Script ile Build

```bash
# PowerShell'de çalıştırın
cd ring0/scripts
.\build-driver-simple.ps1 -Configuration Release -Install
```

#### Seçenek C: MSBuild ile Build

```bash
# Visual Studio Developer Command Prompt'da
msbuild EacHooker.sln /p:Configuration=Release /p:Platform=x64
```

### Adım 4: Output Dosyaları

Build sonrası şu dosyalar oluşur:

```
build/
├── bin/
│   ├── EacHooker.sys   # Ana driver dosyası
│   ├── EacHooker.pdb   # Debug symbols
│   └── EacHooker.inf   # INF dosyası
└── obj/
    └── ...
```

### Adım 5: Driver'ı Test Et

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

## Hata Ayıklama

### Build Hataları

**WDK bulunamadı:**
```bash
# WDK yolunu ekleyin
$env:PATH += ";C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\shared"
```

**CMake hatası:**
```bash
# Debug mode ile çalıştırın
cmake --build build --config Release --verbose
```

### Driver Yükleme Hataları

**Test signing gerekli:**
```cmd
bcdedit /set testsigning on
```

**Event Viewer'da hataları görün:**
- Windows Logs → System
- Filter by "EacHooker"

## Hızlı Başlangıç (VS Code için)

1. **VS Code'da terminal açın**
2. **Aşağıdaki komutları sırayla çalıştırın:**

```bash
cd ring0/EacHooker
cmake -G "Visual Studio 17 2022" -A x64 -S . -B build
cmake --build build --config Release
```

3. **Build tamamlandığında:**
   - `build/bin/EacHooker.sys` dosyası hazır
   - `install-hooker.bat` ile sisteme kurun
   - `EacWindow.exe` ile test edin

## Özet

| Adım | Komut | Açıklama |
|------|-------|----------|
| 1 | `cmake -G "VS 17 2022" -A x64 -S . -B build` | Configure |
| 2 | `cmake --build build --config Release` | Build |
| 3 | `xcopy build\bin\EacHooker.sys C:\Windows\System32\drivers\ /Y` | Copy |
| 4 | `sc create EacHooker ...` | Install |
| 5 | `sc start EacHooker` | Run |

## VS Code Uzantıları (Önerilen)

- **CMake Tools** - CMake entegrasyonu
- **C/C++** - IntelliSense ve debug
- **PowerShell** - Script desteği

## İleri Seviye Build

```bash
# Debug build
cmake --build build --config Debug

# Clean build
rm -rf build
cmake -G "Visual Studio 17 2022" -A x64 -S . -B build

# Install target
cmake --build build --target install
```
