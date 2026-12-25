#pragma once
#include <ntddk.h>
#include <ntdef.h>
#include <wdf.h>
#include "EacDriver.h"

// HWID Spoofing Module

// Registry key paths for HWID
#define REGISTRY_PATH_CRYPTOGRAPHY      L"\\Registry\\Machine\\SOFTWARE\\Microsoft\\Cryptography"
#define REGISTRY_PATH_WINDOWS_NT        L"\\Registry\\Machine\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion"
#define REGISTRY_PATH_COMPUTER_NAME     L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ComputerName"
#define REGISTRY_PATH_DISK_ENUM         L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Services\\disk\\Enum"
#define REGISTRY_PATH_BIOS_ENUM         L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Services\\bios\\Enum"
#define REGISTRY_PATH_SYSTEM_INFO       L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\SystemInformation"
#define REGISTRY_PATH_TPM_WMI           L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Services\\TPM\\WMI"

// HWID Registry Value Names
#define REG_VALUE_MACHINE_GUID          L"MachineGuid"
#define REG_VALUE_PRODUCT_ID            L"ProductId"
#define REG_VALUE_COMPUTER_NAME         L"ComputerName"
#define REG_VALUE_BOARD_SERIAL          L"BaseBoard\\SerialNumber"
#define REG_VALUE_BIOS_SERIAL           L"Bios\\SerialNumber"
#define REG_VALUE_SYSTEM_UUID           L"SystemUUID"
#define REG_VALUE_PROCESSOR_ID          L"ProcessorId"
#define REG_VALUE_TASK_MANUFACTURER_ID  L"TaskManufacturerId"
#define REG_VALUE_TASK_FIRMWARE_VERSION L"TaskFirmwareVersion"

// HWID Profile Structure
typedef struct _EAC_HWID_PROFILE {
    WCHAR MachineGuid[64];
    WCHAR ProductId[64];
    WCHAR ComputerName[64];
    WCHAR BoardSerial[64];
    WCHAR BiosSerial[64];
    WCHAR Uuid[64];
    WCHAR CpuId[64];
    WCHAR DiskSerial[64];
    WCHAR VolumeSerial[32];
    WCHAR MacAddress[32];
    ULONG IsStealthMode;
    ULONG IsEnterprise;
    ULONG Timestamp;
} EAC_HWID_PROFILE, *PEAC_HWID_PROFILE;

// Function prototypes
NTSTATUS EacReadRegistryValue(HKEY Key, PCWSTR ValueName, PWSTR* Output);
NTSTATUS EacWriteRegistryValue(HKEY Key, PCWSTR ValueName, PCWSTR Data, ULONG Type);
NTSTATUS EacSpoofRegistryHwid(PEAC_HWID_PROFILE Profile);
NTSTATUS EacSpoofTpmHwid(PEAC_HWID_PROFILE Profile);
NTSTATUS EacGenerateRandomGuid(PWSTR Buffer, ULONG BufferSize);
NTSTATUS EacGenerateRandomSerial(PWSTR Buffer, ULONG BufferSize, ULONG Length);

// Helper functions
NTSTATUS EacReadRegistryValue(
    HKEY Key,
    PCWSTR ValueName,
    PWSTR* Output
);

NTSTATUS EacWriteRegistryValue(
    HKEY Key,
    PCWSTR ValueName,
    PCWSTR Data,
    ULONG Type
);

NTSTATUS EacSpoofRegistryHwid(
    PEAC_HWID_PROFILE Profile
);

NTSTATUS EacSpoofTpmHwid(
    PEAC_HWID_PROFILE Profile
);

NTSTATUS EacGenerateRandomGuid(
    PWSTR Buffer,
    ULONG BufferSize
);

NTSTATUS EacGenerateRandomSerial(
    PWSTR Buffer,
    ULONG BufferSize,
    ULONG Length
);

// Registry spoofing helper
typedef struct _EAC_REGISTRY_SPOOF_ENTRY {
    PCWSTR KeyPath;
    PCWSTR ValueName;
    PCWSTR ValueData;
    ULONG ValueType;
} EAC_REGISTRY_SPOOF_ENTRY, *PEAC_REGISTRY_SPOOF_ENTRY;

// Default HWID spoof entries
extern const EAC_REGISTRY_SPOOF_ENTRY g_EacHwidSpoofEntries[];

// Random data generation
VOID EacGenerateRandomMacAddress(
    PWSTR Buffer,
    ULONG BufferSize
);

VOID EacGenerateRandomVolumeSerial(
    PWSTR Buffer,
    ULONG BufferSize
);

// Profile management
NTSTATUS EacLoadHwidProfile(
    PCWSTR ProfilePath,
    PEAC_HWID_PROFILE Profile
);

NTSTATUS EacSaveHwidProfile(
    PCWSTR ProfilePath,
    PEAC_HWID_PROFILE Profile
);
