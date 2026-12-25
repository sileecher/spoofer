# EAC Hooker - VS Code ile Build

## 🚀 Hızlı Başlangıç

Bu klasördeki driver'ı VS Code'dan build etmek için:

### Adım 1: VS Code'da Aç
```
VS Code → File → Open Folder → ring0/EacHooker
```

### Adım 2: Build Et

**Terminal ile (önerilen):**
```bash
# Terminal açın (Ctrl+`)
cmake -G "Visual Studio 17 2022" -A x64 -S . -B build
cmake --build build --config Release
```

**PowerShell ile:**
```powershell
cd scripts
.\build-driver-simple.ps1
```

### Adım 3: Output Dosyaları

Build sonrası:
```
build/bin/
├── EacHooker.sys   # Ana driver
├── EacHooker.pdb   # Debug symbols
└── EacHooker.inf   # INF dosyası
```

### Adım 4: Test Et
```cmd
xcopy build\bin\EacHooker.sys C:\Windows\System32\drivers\ /Y
sc create EacHooker type= kernel start= demand binPath= "C:\Windows\System32\drivers\EacHooker.sys"
sc start EacHooker
```

## 📁 Dosyalar

| Dosya | Açıklama |
|-------|----------|
| `CMakeLists.txt` | CMake yapılandırması |
| `EacDriver.c/h` | Ana driver |
| `HwidSpoof.c/h` | HWID spoofing |
| `TpmSpoof.c/h` | TPM spoofing |
| `EacDetection.c/h` | Detection evasion |

## ⚙️ VS Code Uzantıları

Önerilen uzantılar:
- **CMake Tools**
- **C/C++**
- **PowerShell**
