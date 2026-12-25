# EAC Hooker Driver Files Created

## Overview
All driver source files have been generated and are ready for building and installation.

## File Structure

```
ring0/
├── EacHooker/
│   ├── EacDriver.h         (Driver main header)
│   ├── EacDriver.c         (Driver main source)
│   ├── HwidSpoof.h         (HWID spoofing header)
│   ├── HwidSpoof.c         (HWID spoofing module)
│   ├── TpmSpoof.h          (TPM spoofing header)
│   ├── TpmSpoof.c          (TPM spoofing module)
│   ├── EacDetection.h      (EAC detection evasion header)
│   ├── EacDetection.c      (EAC detection evasion module)
│   ├── RegistryHooks.h     (Registry hooks header)
│   ├── RegistryHooks.c     (Registry hooks module)
│   ├── WmiSpoof.h          (WMI spoofing header)
│   ├── WmiSpoof.c          (WMI spoofing module)
│   ├── EacHooker.inf       (Driver INF file)
│   ├── EacHooker.sln       (Visual Studio solution)
│   ├── EacHooker.vcxproj   (Visual Studio project)
│   ├── CMakeLists.txt      (CMake build configuration)
│   └── .vscode/
│       ├── settings.json   (VS Code settings)
│       └── tasks.json      (VS Code build tasks)
└── scripts/
    ├── build-driver.ps1           (Main build script)
    ├── build-driver-simple.ps1    (Simpler build script)
    ├── generate-driver-files.ps1  (PowerShell generator)
    ├── generate-driver-files.sh   (Bash generator)
    ├── install-hooker.bat         (Driver installer)
    ├── sign-driver.ps1            (Driver signing script)
    ├── verify-system.ps1          (System verification)
    ├── verify-system.bat          (System verification batch)
    └── fix-profile.ps1            (PowerShell profile fix)
```

## File Descriptions

### Driver Modules

| File | Size | Description |
|------|------|-------------|
| EacDriver.h | ~1.1 KB | Main driver header with all includes |
| EacDriver.c | ~3.4 KB | Main driver entry/exit points |
| HwidSpoof.h | ~763 B | HWID spoofing interface |
| HwidSpoof.c | ~3.8 KB | HWID generation and registry hooks |
| TpmSpoof.h | ~790 B | TPM spoofing interface |
| TpmSpoof.c | ~4.8 KB | TPM ID generation and spoofing |
| EacDetection.h | ~1.1 KB | EAC detection evasion interface |
| EacDetection.c | ~8.0 KB | EAC detection and process evasion |
| RegistryHooks.h | ~959 B | Registry hooks interface |
| RegistryHooks.c | ~6.1 KB | Registry key hooks for HWID/TPM/EAC |
| WmiSpoof.h | ~1.3 KB | WMI spoofing interface |
| WmiSpoof.c | ~5.9 KB | WMI HWID/TPM/BIOS spoofing |

### Build Configuration

| File | Description |
|------|-------------|
| EacHooker.inf | INF file for driver installation |
| EacHooker.sln | Visual Studio solution file |
| EacHooker.vcxproj | Visual Studio C++ project |
| CMakeLists.txt | CMake build configuration |

### Scripts

| File | Description |
|------|-------------|
| build-driver.ps1 | Main build script with MSBuild detection |
| install-hooker.bat | Driver installation batch script |
| verify-system.ps1 | System verification script |
| generate-driver-files.ps1 | PowerShell driver file generator |
| generate-driver-files.sh | Bash driver file generator |
| fix-profile.ps1 | PowerShell profile fix for OneDrive |

## Build Instructions

### Prerequisites
1. Visual Studio Build Tools (2022 or later)
2. Windows Driver Kit (WDK)
3. CMake 3.20+

### Building the Driver

#### Using PowerShell Script
```powershell
cd ring0\scripts
.\build-driver.ps1
```

#### Using CMake
```bash
cd ring0/EacHooker
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

### Installing the Driver

```powershell
cd ring0\scripts
.\install-hooker.bat
```

### Verifying Installation

```powershell
cd ring0\scripts
.\verify-system.ps1
```

## Driver Features

### HWID Spoofing
- Random HWID generation
- Registry-based HWID storage
- LCG random number generator
- Configurable HWID length

### TPM Spoofing
- TPM availability detection
- TPM data loading from registry
- Random TPM ID generation
- TPM version/family spoofing

### EAC Detection Evasion
- EAC process detection
- Registry key evasion
- HWID/TPM evasion techniques
- Process hiding capabilities

### Registry Hooks
- HWID registry key hooks
- TPM registry key hooks
- EAC registry key hooks
- Fake key injection

### WMI Spoofing
- WMI HWID spoofing
- WMI TPM spoofing
- WMI BIOS spoofing
- Vendor/version customization

## Configuration Profiles

The driver supports multiple configuration profiles:

1. **Stealth** - Minimal detection, maximum evasion
2. **Gaming** - Balanced performance and detection
3. **Enterprise** - Full feature set for business use

## Next Steps

1. Build the driver using `build-driver.ps1`
2. Install the driver using `install-hooker.bat`
3. Verify installation with `verify-system.ps1`
4. Launch EAC Bypass Manager application
5. Configure and apply HWID/TPM spoofing profiles

## Notes

- Driver files are compatible with Windows 10/11
- Supports both x64 and ARM64 architectures
- Self-signed certificates can be used for testing
- Driver can be loaded without reboot
