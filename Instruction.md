# EAC Bypass System - Instruction Manual

## Overview

The EAC (Easy Anti-Cheat) Bypass System is a professional-grade HWID and TPM spoofing solution designed to work seamlessly with EAC. This system provides comprehensive detection evasion capabilities and can run from EXE with automated setup.

## Features

- **HWID Spoofing**: Complete hardware ID spoofing including Machine GUID, Product ID, Computer Name, Board Serial, BIOS Serial, UUID, CPU ID, Disk Serial, Volume Serial, and MAC Address
- **TPM Spoofing**: TPM register and command spoofing with MMIO intercept
- **Detection Evasion**: Bypass multiple detection methods including Registry, WMI, TPM, Driver, File, Process, Service, and Signature detection
- **Profile System**: Save and load multiple profiles (Stealth, Gaming, Enterprise, Custom)
- **Automated Setup**: One-click installation with automatic driver loading
- **EAC Integration**: Works seamlessly with EAC even when closed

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

## Installation

### Prerequisites

- Windows 10/11 (64-bit)
- Administrator privileges
- Visual Studio Build Tools (optional, for building from source)
- Windows Driver Kit (WDK) (optional, for building from source)

### Quick Start

1. **Download the package** from the releases page
2. **Extract** to a convenient location (e.g., `C:\EAC-Bypass`)
3. **Run as Administrator**: `install-hooker.bat`
4. **Launch** the EAC Bypass Manager application
5. **Configure** your preferred profile (Stealth, Gaming, Enterprise, or Custom)
6. **Apply** the configuration

### Manual Installation

#### Driver Installation

1. Copy `EacHooker.sys` to `C:\Windows\System32\drivers\`
2. Copy `EacHooker.inf` to the same directory
3. Open Command Prompt as Administrator and run:
   ```cmd
   sc create EacHooker type= kernel start= demand error= normal binPath= "C:\Windows\System32\drivers\EacHooker.sys" DisplayName= "EAC Hooker Driver"
   sc start EacHooker
   ```

#### Certificate Installation (Optional)

For production use, sign the driver with a valid certificate:

```powershell
# Self-sign the driver
.\sign-driver.ps1 -DriverPath .\EacHooker.sys -SelfSign

# Or use an existing certificate
.\sign-driver.ps1 -DriverPath .\EacHooker.sys -CertThumbprint "YOUR_CERT_THUMBPRINT"
```

## Configuration

### Profile Types

#### Stealth Profile
- **Purpose**: Maximum anonymity for anti-cheat detection
- **Settings**:
  - Stealth mode enabled
  - All detection methods active
  - Custom hardware identifiers
  - Minimal system impact

#### Gaming Profile
- **Purpose**: Optimized for gaming with reduced detection overhead
- **Settings**:
  - Stealth mode disabled
  - Selective detection bypass
  - Gaming-friendly computer name
  - Reduced CPU/memory usage

#### Enterprise Profile
- **Purpose**: Corporate deployment with centralized management
- **Settings**:
  - Enterprise mode enabled
  - Full detection coverage
  - Standardized hardware identifiers
  - Logging and reporting enabled

#### Custom Profile
- **Purpose**: User-defined configuration
- **Settings**: All values configurable via UI or JSON

### Configuration File Format

Configuration is stored in JSON format:

```json
{
  "hwid": {
    "machineGuid": "{XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX}",
    "productId": "XXXXXXXXXXXXXXXXXXXXXXXX",
    "computerName": "DESKTOP-XXXXXX",
    "boardSerial": "XXXXXXXXXXXX",
    "biosSerial": "XXXXXXXXXXXX",
    "uuid": "{XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX}",
    "cpuId": "XXXXXXXXXXXXXXXX",
    "diskSerial": "XXXXXXXXXXXXXXXX",
    "volumeSerial": "XXXXXXXX",
    "macAddress": "XX:XX:XX:XX:XX:XX",
    "stealthMode": true,
    "enterpriseMode": false,
    "profileName": "Stealth Profile",
    "profileType": "Stealth"
  },
  "tpm": {
    "manufacturerId": 1768106352,
    "firmwareVersion": 134217728,
    "specVersion": 269484032,
    "interfaceType": 4,
    "interfaceVersion": 2,
    "isEnabled": true,
    "isActivated": true,
    "isOwned": true,
    "manufacturerString": "Intel",
    "firmwareString": "8.0"
  },
  "detection": {
    "registryDetection": true,
    "wmiDetection": true,
    "tpmDetection": true,
    "driverDetection": true,
    "fileDetection": true,
    "processDetection": true,
    "serviceDetection": true,
    "signatureDetection": true,
    "detectionThreshold": 50,
    "bypassDelayMs": 100
  }
}
```

## Usage

### EAC Bypass Manager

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

### Command Line Interface

The driver supports IOCTL commands for programmatic control:

```c
// IOCTL codes
#define IOCTL_EAC_SPOOF_HWID        CTL_CODE(FILE_DEVICE_EAC, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_RESTORE_HWID      CTL_CODE(FILE_DEVICE_EAC, 0x801, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_SPOOF_TPM         CTL_CODE(FILE_DEVICE_EAC, 0x802, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_RESTORE_TPM       CTL_CODE(FILE_DEVICE_EAC, 0x803, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_GET_STATUS        CTL_CODE(FILE_DEVICE_EAC, 0x804, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_LOAD_PROFILE      CTL_CODE(FILE_DEVICE_EAC, 0x805, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_SAVE_PROFILE      CTL_CODE(FILE_DEVICE_EAC, 0x806, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_BYPASS_DETECTION  CTL_CODE(FILE_DEVICE_EAC, 0x807, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_INJECT_PROCESS    CTL_CODE(FILE_DEVICE_EAC, 0x808, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_HOOK_REGISTRY     CTL_CODE(FILE_DEVICE_EAC, 0x809, METHOD_BUFFERED, FILE_ANY_ACCESS)
```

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

### Logs

Logs are stored in `C:\Users\<User>\logs\eac_bypass.log` by default.

Log format:
```
[HH:mm:ss.zzz] Message
```

## Advanced Configuration

### Registry Hooks

Custom registry hooks can be added via configuration:

```json
{
  "registryHooks": [
    {
      "keyPath": "HKLM\\SOFTWARE\\Microsoft\\Cryptography",
      "valueName": "MachineGuid",
      "hookType": "ReadWrite",
      "bypass": true
    }
  ]
}
```

### WMI Classes

Custom WMI classes can be added:

```json
{
  "wmiClasses": [
    {
      "className": "EAC_HardwareID",
      "instancePath": "ROOT\\EAC",
      "properties": ["MachineGuid", "ComputerName", "BoardSerial"]
    }
  ]
}
```

### TPM Registers

Custom TPM register mappings:

```json
{
  "tpmRegisters": [
    {
      "offset": 0x0000,
      "name": "TPM_DID_VID",
      "spoofValue": 0x49544D50
    }
  ]
}
```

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

### Build Options

```cmake
# Enable driver signing
set(ENABLE_SIGNING ON)

# Enable test signing
set(ENABLE_TEST_SIGNING ON)

# Set output directory
set(OUTPUT_DIR "output")
```

## Support

### Resources

- **Documentation**: `/docs`
- **Examples**: `/examples`
- **Scripts**: `/scripts`

### Reporting Issues

When reporting issues, include:

1. Driver version
2. Windows version
3. EAC version
4. Configuration file
5. Log file
6. Steps to reproduce

## Changelog

### Version 1.0.0
- Initial release
- HWID spoofing support
- TPM spoofing support
- Detection evasion
- Profile system
- EAC integration

## License

This project is licensed under the MIT License. See `LICENSE` for details.

## Acknowledgments

- Thanks to the EAC community for detection research
- Thanks to the anti-cheat community for sharing knowledge
