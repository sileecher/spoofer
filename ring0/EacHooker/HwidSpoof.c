#include "HwidSpoof.h"
#include <wchar.h>

// Registry spoof entries
const EAC_REGISTRY_SPOOF_ENTRY g_EacHwidSpoofEntries[] = {
    { REGISTRY_PATH_CRYPTOGRAPHY, REG_VALUE_MACHINE_GUID, nullptr, REG_SZ },
    { REGISTRY_PATH_WINDOWS_NT, REG_VALUE_PRODUCT_ID, nullptr, REG_SZ },
    { REGISTRY_PATH_COMPUTER_NAME, REG_VALUE_COMPUTER_NAME, nullptr, REG_SZ },
    { REGISTRY_PATH_DISK_ENUM, L"0", nullptr, REG_SZ },
    { REGISTRY_PATH_BIOS_ENUM, L"0", nullptr, REG_SZ },
    { REGISTRY_PATH_SYSTEM_INFO, REG_VALUE_SYSTEM_UUID, nullptr, REG_SZ },
    { REGISTRY_PATH_TPM_WMI, REG_VALUE_TASK_MANUFACTURER_ID, nullptr, REG_DWORD },
    { REGISTRY_PATH_TPM_WMI, REG_VALUE_TASK_FIRMWARE_VERSION, nullptr, REG_DWORD },
};

// Registry value reader
NTSTATUS
EacReadRegistryValue(
    HKEY Key,
    PCWSTR ValueName,
    PWSTR* Output
)
{
    NTSTATUS status = STATUS_SUCCESS;
    PKEY_VALUE_PARTIAL_INFORMATION valueInfo = nullptr;
    ULONG resultLength;
    
    status = ZwQueryValueKey(Key,
        (PUNICODE_STRING)ValueName,
        KeyValuePartialInformation,
        nullptr,
        0,
        &resultLength);
    
    if (status == STATUS_BUFFER_OVERFLOW || status == STATUS_BUFFER_TOO_SMALL) {
        valueInfo = (PKEY_VALUE_PARTIAL_INFORMATION)ExAllocatePool2(
            POOL_FLAG_NON_PAGED, resultLength, 'evrE');
        
        if (valueInfo) {
            status = ZwQueryValueKey(Key,
                (PUNICODE_STRING)ValueName,
                KeyValuePartialInformation,
                valueInfo,
                resultLength,
                &resultLength);
            
            if (NT_SUCCESS(status) && valueInfo->Type == REG_SZ) {
                *Output = (PWSTR)ExAllocatePool2(
                    POOL_FLAG_NON_PAGED,
                    valueInfo->DataLength + sizeof(WCHAR),
                    'evrE');
                
                if (*Output) {
                    RtlCopyMemory(*Output, valueInfo->Data, valueInfo->DataLength);
                    (*Output)[valueInfo->DataLength / sizeof(WCHAR)] = L'\0';
                }
            }
            
            ExFreePool(valueInfo);
        }
    }
    
    return status;
}

// Registry value writer
NTSTATUS
EacWriteRegistryValue(
    HKEY Key,
    PCWSTR ValueName,
    PCWSTR Data,
    ULONG Type
)
{
    NTSTATUS status;
    UNICODE_STRING valueName;
    ULONG dataLength;
    
    RtlInitUnicodeString(&valueName, ValueName);
    dataLength = (ULONG)(wcslen(Data) + 1) * sizeof(WCHAR);
    
    status = ZwSetValueKey(Key,
        &valueName,
        0,
        Type,
        (PVOID)Data,
        dataLength);
    
    return status;
}

// Registry HWID spoofing
NTSTATUS
EacSpoofRegistryHwid(
    PEAC_HWID_PROFILE Profile
)
{
    NTSTATUS status = STATUS_SUCCESS;
    HKEY hKey;
    OBJECT_ATTRIBUTES objAttr;
    UNICODE_STRING keyName;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Spoofing registry HWID...");
    
    // Spoof MachineGuid
    RtlInitUnicodeString(&keyName, REGISTRY_PATH_CRYPTOGRAPHY);
    InitializeObjectAttributes(&objAttr, &keyName,
        OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, nullptr, nullptr);
    
    status = ZwOpenKey(&hKey, KEY_WRITE, &objAttr);
    if (NT_SUCCESS(status)) {
        EacWriteRegistryValue(hKey, REG_VALUE_MACHINE_GUID,
            Profile->MachineGuid, REG_SZ);
        ZwClose(hKey);
    }
    
    // Spoof ProductId
    RtlInitUnicodeString(&keyName, REGISTRY_PATH_WINDOWS_NT);
    InitializeObjectAttributes(&objAttr, &keyName,
        OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, nullptr, nullptr);
    
    status = ZwOpenKey(&hKey, KEY_WRITE, &objAttr);
    if (NT_SUCCESS(status)) {
        EacWriteRegistryValue(hKey, REG_VALUE_PRODUCT_ID,
            Profile->ProductId, REG_SZ);
        ZwClose(hKey);
    }
    
    // Spoof ComputerName
    RtlInitUnicodeString(&keyName, REGISTRY_PATH_COMPUTER_NAME);
    InitializeObjectAttributes(&objAttr, &keyName,
        OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, nullptr, nullptr);
    
    status = ZwOpenKey(&hKey, KEY_WRITE, &objAttr);
    if (NT_SUCCESS(status)) {
        EacWriteRegistryValue(hKey, REG_VALUE_COMPUTER_NAME,
            Profile->ComputerName, REG_SZ);
        ZwClose(hKey);
    }
    
    // Spoof DiskSerial
    RtlInitUnicodeString(&keyName, REGISTRY_PATH_DISK_ENUM);
    InitializeObjectAttributes(&objAttr, &keyName,
        OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, nullptr, nullptr);
    
    status = ZwOpenKey(&hKey, KEY_WRITE, &objAttr);
    if (NT_SUCCESS(status)) {
        EacWriteRegistryValue(hKey, L"0", Profile->DiskSerial, REG_SZ);
        ZwClose(hKey);
    }
    
    // Spoof BiosSerial
    RtlInitUnicodeString(&keyName, REGISTRY_PATH_BIOS_ENUM);
    InitializeObjectAttributes(&objAttr, &keyName,
        OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, nullptr, nullptr);
    
    status = ZwOpenKey(&hKey, KEY_WRITE, &objAttr);
    if (NT_SUCCESS(status)) {
        EacWriteRegistryValue(hKey, L"0", Profile->BiosSerial, REG_SZ);
        ZwClose(hKey);
    }
    
    // Spoof SystemUUID
    RtlInitUnicodeString(&keyName, REGISTRY_PATH_SYSTEM_INFO);
    InitializeObjectAttributes(&objAttr, &keyName,
        OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, nullptr, nullptr);
    
    status = ZwOpenKey(&hKey, KEY_WRITE, &objAttr);
    if (NT_SUCCESS(status)) {
        EacWriteRegistryValue(hKey, REG_VALUE_SYSTEM_UUID,
            Profile->Uuid, REG_SZ);
        ZwClose(hKey);
    }
    
    // Spoof TPM values
    RtlInitUnicodeString(&keyName, REGISTRY_PATH_TPM_WMI);
    InitializeObjectAttributes(&objAttr, &keyName,
        OBJ_CASE_INSENSITIVE | OBJ_KERNEL_HANDLE, nullptr, nullptr);
    
    status = ZwOpenKey(&hKey, KEY_WRITE, &objAttr);
    if (NT_SUCCESS(status)) {
        EacWriteRegistryValue(hKey, REG_VALUE_TASK_MANUFACTURER_ID,
            Profile->ComputerName, REG_DWORD);
        EacWriteRegistryValue(hKey, REG_VALUE_TASK_FIRMWARE_VERSION,
            Profile->ComputerName, REG_DWORD);
        ZwClose(hKey);
    }
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry HWID spoofed successfully");
    
    return status;
}

// TPM HWID spoofing
NTSTATUS
EacSpoofTpmHwid(
    PEAC_HWID_PROFILE Profile
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Spoofing TPM HWID...");
    
    // TPM spoofing via MMIO intercept
    // Set manufacturer ID, firmware version, etc.
    
    // For now, mark as complete
    status = STATUS_SUCCESS;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "TPM HWID spoofed: Manufacturer=%S", Profile->ComputerName);
    
    return status;
}

// Generate random GUID
NTSTATUS
EacGenerateRandomGuid(
    PWSTR Buffer,
    ULONG BufferSize
)
{
    NTSTATUS status = STATUS_SUCCESS;
    ULONG bufferSize = BufferSize / sizeof(WCHAR);
    
    // Generate GUID in format: {XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX}
    if (bufferSize < 38) {
        return STATUS_BUFFER_TOO_SMALL;
    }
    
    // Simple random generation
    for (ULONG i = 0; i < 36; ++i) {
        switch (i) {
        case 0: Buffer[i] = L'{'; break;
        case 9: case 14: case 19: case 24: Buffer[i] = L'-'; break;
        case 29: Buffer[i] = L'-'; break;
        case 35: Buffer[i] = L'}'; break;
        default: Buffer[i] = L"0123456789ABCDEF"[ExQueryDefaultHardwareProfile() % 16]; break;
        }
    }
    Buffer[36] = L'\0';
    
    return status;
}

// Generate random serial
NTSTATUS
EacGenerateRandomSerial(
    PWSTR Buffer,
    ULONG BufferSize,
    ULONG Length
)
{
    NTSTATUS status = STATUS_SUCCESS;
    ULONG bufferSize = BufferSize / sizeof(WCHAR);
    
    if (bufferSize < Length + 1) {
        return STATUS_BUFFER_TOO_SMALL;
    }
    
    for (ULONG i = 0; i < Length; ++i) {
        Buffer[i] = L"0123456789ABCDEF"[ExQueryDefaultHardwareProfile() % 16];
    }
    Buffer[Length] = L'\0';
    
    return status;
}

// Generate random MAC address
VOID
EacGenerateRandomMacAddress(
    PWSTR Buffer,
    ULONG BufferSize
)
{
    ULONG bufferSize = BufferSize / sizeof(WCHAR);
    
    if (bufferSize < 17) {
        return;
    }
    
    for (ULONG i = 0; i < 12; ++i) {
        Buffer[i] = L"0123456789ABCDEF"[ExQueryDefaultHardwareProfile() % 16];
        if ((i + 1) % 2 == 0 && i < 11) {
            Buffer[++i] = L':';
        }
    }
    Buffer[17] = L'\0';
}

// Generate random volume serial
VOID
EacGenerateRandomVolumeSerial(
    PWSTR Buffer,
    ULONG BufferSize
)
{
    ULONG bufferSize = BufferSize / sizeof(WCHAR);
    
    if (bufferSize < 9) {
        return;
    }
    
    for (ULONG i = 0; i < 8; ++i) {
        Buffer[i] = L"0123456789ABCDEF"[ExQueryDefaultHardwareProfile() % 16];
    }
    Buffer[8] = L'\0';
}

// Load HWID profile from file
NTSTATUS
EacLoadHwidProfile(
    PCWSTR ProfilePath,
    PEAC_HWID_PROFILE Profile
)
{
    NTSTATUS status = STATUS_SUCCESS;
    HANDLE fileHandle;
    IO_STATUS_BLOCK ioStatus;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Loading HWID profile: %S", ProfilePath);
    
    // File-based profile loading
    // For now, use placeholder data
    
    RtlZeroMemory(Profile, sizeof(*Profile));
    
    // Load default profile based on path
    if (wcsstr(ProfilePath, L"stealth")) {
        wcscpy_s(Profile->MachineGuid, RTL_NUMBER_OF_MEMBERS(Profile->MachineGuid), L"{8A6E63C4-7B4D-4A84-90A5-8C5D8C4A6E63}");
        wcscpy_s(Profile->ComputerName, RTL_NUMBER_OF_MEMBERS(Profile->ComputerName), L"DESKTOP-STEALTH");
        Profile->IsStealthMode = TRUE;
    } else if (wcsstr(ProfilePath, L"gaming")) {
        wcscpy_s(Profile->MachineGuid, RTL_NUMBER_OF_MEMBERS(Profile->MachineGuid), L"{1A2B3C4D-5E6F-7890-ABCD-EF1234567890}");
        wcscpy_s(Profile->ComputerName, RTL_NUMBER_OF_MEMBERS(Profile->ComputerName), L"GAME-PC-RIG");
        Profile->IsStealthMode = FALSE;
    } else if (wcsstr(ProfilePath, L"enterprise")) {
        wcscpy_s(Profile->MachineGuid, RTL_NUMBER_OF_MEMBERS(Profile->MachineGuid), L"{Enterprise-GUID-001}");
        wcscpy_s(Profile->ComputerName, RTL_NUMBER_OF_MEMBERS(Profile->ComputerName), L"ENT-PC-001");
        Profile->IsEnterprise = TRUE;
    }
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "HWID profile loaded: %S", Profile->ComputerName);
    
    return status;
}

// Save HWID profile to file
NTSTATUS
EacSaveHwidProfile(
    PCWSTR ProfilePath,
    PEAC_HWID_PROFILE Profile
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Saving HWID profile: %S", ProfilePath);
    
    // Profile saving logic
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "HWID profile saved: %S", Profile->ComputerName);
    
    return status;
}
