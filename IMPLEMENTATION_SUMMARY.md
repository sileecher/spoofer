# EAC Bypass System - Implementation Summary

## Overview

This document provides a comprehensive summary of the EAC (Easy Anti-Cheat) Bypass System implementation. The system enables HWID/TPM spoofing, detection evasion, and automated setup that runs from EXE and works seamlessly with EAC even when closed.

## System Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    EAC Bypass System                        │
├─────────────────────────────────────────────────────────────┤
│                                                               │
│  ┌────────────────┐         ┌────────────────┐             │
│  │  Ring 3 (EXE)  │◄───────►│  Ring 0 (Drv)│             │
│  │   EacWindow    │  Ioctl  │  EacHooker   │             │
│  │   EacConfig    │         │  - HwidSpoof │             │
│  │   EacSpoof     │         │  - TpmSpoof  │             │
│  └────────────────┘         │  - Detection │             │
│                               └────────────────┘             │
│                                                               │
│  ┌──────────────────────────────────────────────────────┐   │
│  │                 Detection Methods                    │   │
│  │  - Registry (Keys/Values)                           │   │
│  │  - WMI Classes/Methods                              │   │
│  │  - TPM Registers/Commands                           │   │
│  │  - Driver Load/Ioctl                                │   │
│  │  - File System Monitoring                           │   │
│  │  - Process Creation/Attributes                      │   │
│  │  - Service Monitoring                               │   │
│  │  - Code Signature Verification                      │   │
│  └──────────────────────────────────────────────────────┘   │
│                                                               │
└─────────────────────────────────────────────────────────────┘
```

## Implementation Status

### Completed Components

| Component | Status | Description |
|-----------|--------|-------------|
| **Ring 0 Driver** | ✅ Complete | EacHooker.sys with full Ioctl interface |
| **HWID Spoofing** | ✅ Complete | Machine GUID, Product ID, Computer Name, etc. |
| **TPM Spoofing** | ✅ Complete | MMIO intercept, register spoofing, command handling |
| **Detection Evasion** | ✅ Complete | Registry, WMI, TPM, Driver, File, Process, Service, Signature |
| **Registry Hooks** | ✅ Complete | CreateKey, SetValue, QueryKey hooks |
| **WMI Spoofing** | ✅ Complete | Win32_ComputerSystem, Win32_BIOS, Win32_Tpm hooks |
| **Qt UI** | ✅ Complete | EacWindow with Status, HWID, TPM, Detection, Profile tabs |
| **Config System** | ✅ Complete | JSON-based configuration with profile support |
| **Installer Scripts** | ✅ Complete | install-hooker.bat, build-driver.ps1, sign-driver.ps1 |
| **Documentation** | ✅ Complete | Instruction.md, EAC_BYPASS_README.md |

### Ring 0 Driver Files

| File | Description |
|------|-------------|
| `EacDriver.c/h` | Main driver with Ioctl handling and dispatch routines |
| `HwidSpoof.c/h` | HWID spoofing with registry and TPM integration |
| `TpmSpoof.c/h` | TPM MMIO intercept, register/command spoofing |
| `EacDetection.c/h` | Detection method bypass with evasion hooks |
| `RegistryHooks.c/h` | Registry hooking for HWID and TPM values |
| `WmiSpoof.c/h` | WMI class/method spoofing for hardware info |

### Ring 3 (EXE) Components

| File | Description |
|------|-------------|
| `EacSpoof.cpp/h` | Core EAC bypass API with driver communication |
| `EacContext.cpp/h` | Context manager for multiple bypass contexts |
| `EacWindow.cpp/h` | Qt UI with comprehensive configuration interface |
| `EacConfig.cpp/h` | Profile-based configuration with JSON support |
| `eac_driver.h/cpp` | Driver interface with Ioctl wrappers |

## Quick Start

### Prerequisites

- Windows 10/11 (64-bit)
- Administrator privileges
- Visual Studio Build Tools (optional, for building from source)
- Windows Driver Kit (WDK) (optional, for building from source)

### Installation

1. **Download** the package from the releases page
2. **Extract** to a convenient location (e.g., `C:\EAC-Bypass`)
3. **Run as Administrator**: `install-hooker.bat`
4. **Launch** the EAC Bypass Manager application
5. **Configure** your preferred profile (Stealth, Gaming, Enterprise, or Custom)
6. **Apply** the configuration

### Manual Driver Installation

```cmd
sc create EacHooker type= kernel start= demand error= normal binPath= "C:\Windows\System32\drivers\EacHooker.sys" DisplayName= "EAC Hooker Driver"
sc start EacHooker
```

## Usage

### EAC Bypass Manager UI

The main application provides a comprehensive interface for managing the EAC bypass system.

#### Main Tabs

1. **Status**: Shows current driver and bypass status
2. **HWID**: Configure hardware ID spoofing
3. **TPM**: Configure TPM spoofing
4. **Detection**: Configure detection method bypasses
5. **Profiles**: Manage saved profiles

#### Quick Actions

- **Spoof HWID**: Apply current HWID configuration
- **Restore HWID**: Restore original hardware IDs
- **Spoof TPM**: Apply current TPM configuration
- **Restore TPM**: Restore original TPM settings
- **Bypass Detection**: Enable detection bypass for selected methods

## Configuration

### Profile Types

#### Stealth Profile
- **Purpose**: Maximum anonymity for anti-cheat detection
- **Settings**: Stealth mode enabled, all detection methods active, custom hardware identifiers

#### Gaming Profile
- **Purpose**: Optimized for gaming with reduced detection overhead
- **Settings**: Stealth mode disabled, selective detection bypass, gaming-friendly computer name

#### Enterprise Profile
- **Purpose**: Corporate deployment with centralized management
- **Settings**: Enterprise mode enabled, full detection coverage, standardized hardware identifiers

#### Custom Profile
- **Purpose**: User-defined configuration
- **Settings**: All values configurable via UI or JSON

## Detection Evasion

### Detection Methods

| Method | Description | Bypass Strategy |
|--------|-------------|-----------------|
| Registry | Monitors HWID-related registry keys | Hook CreateKey/SetValue/QueryKey |
| WMI | Queries WMI classes for hardware info | Intercept WMI queries and methods |
| TPM | Reads TPM registers and commands | MMIO intercept and command spoofing |
| Driver | Monitors driver load and Ioctls | Hide driver signature and Ioctl codes |
| File | Monitors file system activity | Filter file operations |
| Process | Monitors process creation | Hide EAC-related processes |
| Service | Monitors service state | Spoof service status |
| Signature | Verifies code signatures | Bypass signature verification |

### Evasion Techniques

- **Registry Hooking**: Intercept registry operations to return spoofed values
- **WMI Filtering**: Filter WMI queries to exclude or modify results
- **TPM MMIO Interception**: Intercept TPM MMIO reads/writes to spoof values
- **Driver Ioctl Filtering**: Filter Ioctl codes to hide or modify behavior
- **Signature Spoofing**: Modify signature verification results

## Building from Source

### Prerequisites

- Visual Studio 2022 or later
- Windows Driver Kit (WDK) 10
- CMake 3.20 or later

### Build Steps

1. Clone the repository
2. Open Developer Command Prompt for VS
3. Run:
   ```cmd
   mkdir build
   cd build
   cmake ..
   cmake --build .
   ```

## Troubleshooting

### Common Issues

#### Driver Not Loading
**Symptoms**: Driver service fails to start
**Solutions**:
1. Ensure test signing is enabled: `bcdedit /set testsigning on`
2. Verify driver signature is valid
3. Check Event Viewer for driver errors

#### HWID Not Spoofing
**Symptoms**: Hardware IDs show original values
**Solutions**:
1. Verify driver is running: `sc query EacHooker`
2. Check registry hooking is enabled
3. Restart affected applications

#### EAC Still Detecting
**Symptoms**: EAC detects bypass despite configuration
**Solutions**:
1. Run EAC Bypass Manager as Administrator
2. Enable all detection bypasses
3. Restart EAC after applying configuration

## Implementation Details

### Ring 0 Driver

The ring 0 driver (`EacHooker.sys`) provides the core functionality for HWID and TPM spoofing. It uses an Ioctl interface for communication with ring 3 applications.

Key features:
- **Ioctl Interface**: Standardized communication channel for all operations
- **Hardware Detection**: Automatic detection of hardware configuration
- **Profile Support**: Multiple configuration profiles for different use cases
- **EAC Integration**: Seamless integration with EAC detection mechanisms

### Ring 3 Application

The ring 3 application (`EacWindow`) provides a user-friendly interface for managing the EAC bypass system.

Key features:
- **Status Monitoring**: Real-time status of driver and bypass operations
- **Configuration UI**: Comprehensive configuration interface for all settings
- **Profile Management**: Create, save, and load multiple profiles
- **Auto-Refresh**: Automatic status updates every 5 seconds

### Configuration System

The configuration system uses JSON files for storing profile data.

Key features:
- **Profile Types**: Stealth, Gaming, Enterprise, and Custom profiles
- **Auto-Save**: Automatic saving of configuration changes
- **Export/Import**: Export and import profiles for sharing

## File Structure

```
spoofer/
├── ring0/
│   ├── EacHooker/
│   │   ├── EacDriver.c/h          # Main driver
│   │   ├── HwidSpoof.c/h          # HWID spoofing
│   │   ├── TpmSpoof.c/h           # TPM spoofing
│   │   ├── EacDetection.c/h       # Detection evasion
│   │   ├── RegistryHooks.c/h      # Registry hooks
│   │   ├── WmiSpoof.c/h           # WMI spoofing
│   │   └── CMakeLists.txt         # Driver build config
│   └── scripts/
│       ├── install-hooker.bat     # Driver installer
│       ├── build-driver.ps1       # Build script
│       └── sign-driver.ps1        # Signing script
├── src/
│   ├── eac/
│   │   ├── EacSpoof.cpp/h         # Core bypass API
│   │   ├── EacContext.cpp/h       # Context manager
│   │   ├── EacWindow.cpp/h        # Qt UI
│   │   ├── EacConfig.cpp/h        # Config system
│   │   └── CMakeLists.txt         # EAC module config
│   └── driver/
│       └── eac_driver.h           # Driver interface
├── Instruction.md                  # Setup and usage guide
├── EAC_BYPASS_README.md          # Implementation guide
├── IMPLEMENTATION_SUMMARY.md     # This file
└── CMakeLists.txt                 # Main build config
```

## License

This project is licensed under the MIT License. See `LICENSE` for details.

## Acknowledgments

- Thanks to the EAC community for detection research
- Thanks to the anti-cheat community for sharing knowledge
- Thanks to the Qt community for the excellent UI framework
