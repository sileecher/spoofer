#include "RegistryHooks.h"

// Registry paths for HWID
const UNICODE_STRING g_EacHwidRegistryPaths[] = {
    RTL_CONSTANT_STRING(L"\\Registry\\Machine\\SOFTWARE\\Microsoft\\Cryptography"),
    RTL_CONSTANT_STRING(L"\\Registry\\Machine\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion"),
    RTL_CONSTANT_STRING(L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ComputerName"),
    RTL_CONSTANT_STRING(L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Services\\disk\\Enum"),
    RTL_CONSTANT_STRING(L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Services\\bios\\Enum"),
    RTL_CONSTANT_STRING(L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\SystemInformation"),
    RTL_CONSTANT_STRING(L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Services\\TPM\\WMI")
};

// Registry value names for HWID
const UNICODE_STRING g_EacHwidValueNames[] = {
    RTL_CONSTANT_STRING(L"MachineGuid"),
    RTL_CONSTANT_STRING(L"ProductId"),
    RTL_CONSTANT_STRING(L"ComputerName"),
    RTL_CONSTANT_STRING(L"BaseBoard\\SerialNumber"),
    RTL_CONSTANT_STRING(L"Bios\\SerialNumber"),
    RTL_CONSTANT_STRING(L"SystemUUID"),
    RTL_CONSTANT_STRING(L"ProcessorId"),
    RTL_CONSTANT_STRING(L"TaskManufacturerId"),
    RTL_CONSTANT_STRING(L"TaskFirmwareVersion")
};

// Registry hook context
EAC_REGISTRY_HOOK_CONTEXT g_EacRegistryHookContext = {0};

// Initialize registry hooks
NTSTATUS
EacRegistryHooksInitialize(
    VOID
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Initializing Registry Hooks...");
    
    // Initialize context
    RtlZeroMemory(&g_EacRegistryHookContext, sizeof(g_EacRegistryHookContext));
    ExInitializeSpinLock(&g_EacRegistryHookContext.Lock);
    
    // Initialize default hooks
    g_EacRegistryHookContext.Hooks[0].HookType = RegistryHookCreateKey;
    g_EacRegistryHookContext.Hooks[0].HookFunction = EacRegistryHookCreateKeyDefault;
    g_EacRegistryHookContext.Hooks[0].OriginalFunction = NULL;
    g_EacRegistryHookContext.Hooks[0].IsEnabled = TRUE;
    g_EacRegistryHookContext.Hooks[0].HookFlags = EAC_REGISTRY_HOOK_FLAG_ALL;
    wcscpy_s(g_EacRegistryHookContext.Hooks[0].KeyPath.Buffer, g_EacRegistryHookContext.Hooks[0].KeyPath.MaximumLength / sizeof(WCHAR), L"\\Registry\\Machine");
    g_EacRegistryHookContext.Hooks[0].KeyPath.Length = (USHORT)(wcslen(L"\\Registry\\Machine") * sizeof(WCHAR));
    
    g_EacRegistryHookContext.Hooks[1].HookType = RegistryHookSetValue;
    g_EacRegistryHookContext.Hooks[1].HookFunction = EacRegistryHookSetValueDefault;
    g_EacRegistryHookContext.Hooks[1].OriginalFunction = NULL;
    g_EacRegistryHookContext.Hooks[1].IsEnabled = TRUE;
    g_EacRegistryHookContext.Hooks[1].HookFlags = EAC_REGISTRY_HOOK_FLAG_ALL;
    
    g_EacRegistryHookContext.Hooks[2].HookType = RegistryHookQueryKey;
    g_EacRegistryHookContext.Hooks[2].HookFunction = EacRegistryHookQueryKeyDefault;
    g_EacRegistryHookContext.Hooks[2].OriginalFunction = NULL;
    g_EacRegistryHookContext.Hooks[2].IsEnabled = TRUE;
    g_EacRegistryHookContext.Hooks[2].HookFlags = EAC_REGISTRY_HOOK_FLAG_ALL;
    
    g_EacRegistryHookContext.HookCount = 3;
    g_EacRegistryHookContext.IsInitialized = TRUE;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry Hooks initialized successfully");
    
    return status;
}

// Enable registry hooks
NTSTATUS
EacRegistryHooksEnable(
    ULONG HookFlags
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_REGISTRY_ACQUIRE_LOCK();
    
    for (ULONG i = 0; i < g_EacRegistryHookContext.HookCount; ++i) {
        if (g_EacRegistryHookContext.Hooks[i].HookFlags & HookFlags) {
            g_EacRegistryHookContext.Hooks[i].IsEnabled = TRUE;
            EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry hook enabled: Type=%d", g_EacRegistryHookContext.Hooks[i].HookType);
        }
    }
    
    EAC_REGISTRY_RELEASE_LOCK();
    
    return status;
}

// Disable registry hooks
NTSTATUS
EacRegistryHooksDisable(
    ULONG HookFlags
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_REGISTRY_ACQUIRE_LOCK();
    
    for (ULONG i = 0; i < g_EacRegistryHookContext.HookCount; ++i) {
        if (g_EacRegistryHookContext.Hooks[i].HookFlags & HookFlags) {
            g_EacRegistryHookContext.Hooks[i].IsEnabled = FALSE;
            EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry hook disabled: Type=%d", g_EacRegistryHookContext.Hooks[i].HookType);
        }
    }
    
    EAC_REGISTRY_RELEASE_LOCK();
    
    return status;
}

// Register registry hook
NTSTATUS
EacRegistryHooksRegister(
    PEAC_REGISTRY_HOOK_ENTRY Hook
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_REGISTRY_ACQUIRE_LOCK();
    
    if (g_EacRegistryHookContext.HookCount < RegistryHookMax) {
        ULONG index = g_EacRegistryHookContext.HookCount++;
        RtlCopyMemory(&g_EacRegistryHookContext.Hooks[index], Hook, sizeof(*Hook));
        Hook->IsEnabled = TRUE;
        
        EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry hook registered: Type=%d, Path=%S",
            Hook->HookType, Hook->KeyPath.Buffer);
    }
    
    EAC_REGISTRY_RELEASE_LOCK();
    
    return status;
}

// Unregister registry hook
NTSTATUS
EacRegistryHooksUnregister(
    PEAC_REGISTRY_HOOK_ENTRY Hook
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_REGISTRY_ACQUIRE_LOCK();
    
    for (ULONG i = 0; i < g_EacRegistryHookContext.HookCount; ++i) {
        if (g_EacRegistryHookContext.Hooks[i].HookType == Hook->HookType &&
            g_EacRegistryHookContext.Hooks[i].KeyPath.Buffer && Hook->KeyPath.Buffer &&
            wcscmp(g_EacRegistryHookContext.Hooks[i].KeyPath.Buffer, Hook->KeyPath.Buffer) == 0) {
            
            g_EacRegistryHookContext.Hooks[i].IsEnabled = FALSE;
            
            // Shift remaining hooks if not last
            if (i < g_EacRegistryHookContext.HookCount - 1) {
                RtlMoveMemory(&g_EacRegistryHookContext.Hooks[i],
                    &g_EacRegistryHookContext.Hooks[i + 1],
                    (g_EacRegistryHookContext.HookCount - i - 1) * sizeof(EAC_REGISTRY_HOOK_ENTRY));
            }
            g_EacRegistryHookContext.HookCount--;
            
            EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry hook unregistered: Type=%d, Path=%S",
                Hook->HookType, Hook->KeyPath.Buffer);
            break;
        }
    }
    
    EAC_REGISTRY_RELEASE_LOCK();
    
    return status;
}

// Hooked CreateKey function
NTSTATUS
EacRegistryHookCreateKeyDefault(
    PUNICODE_STRING KeyName,
    ACCESS_MASK DesiredAccess,
    PHANDLE Handle
)
{
    NTSTATUS status = STATUS_SUCCESS;
    BOOLEAN shouldBypass = FALSE;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry CreateKey: %S", KeyName->Buffer);
    
    // Check if this key should be bypassed
    if (wcsstr(KeyName->Buffer, L"HardwareID") ||
        wcsstr(KeyName->Buffer, L"TPM") ||
        wcsstr(KeyName->Buffer, L"EAC") ||
        wcsstr(KeyName->Buffer, L"MachineGuid")) {
        
        shouldBypass = TRUE;
        
        // Modify desired access to hide modifications
        if (DesiredAccess & KEY_WRITE) {
            DesiredAccess &= ~KEY_WRITE;
        }
    }
    
    if (shouldBypass) {
        EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry CreateKey bypassed: %S", KeyName->Buffer);
    }
    
    return status;
}

// Hooked SetValue function
NTSTATUS
EacRegistryHookSetValueDefault(
    HANDLE Handle,
    PUNICODE_STRING ValueName,
    PUNICODE_STRING ValueData
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry SetValue: %S = %S", ValueName->Buffer, ValueData->Buffer);
    
    // Check if this value should be hidden
    if (wcsstr(ValueName->Buffer, L"MachineGuid") ||
        wcsstr(ValueName->Buffer, L"ProductId") ||
        wcsstr(ValueName->Buffer, L"ComputerName")) {
        
        // Mark as bypassed
        EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry SetValue bypassed: %S", ValueName->Buffer);
    }
    
    return status;
}

// Hooked QueryKey function
NTSTATUS
EacRegistryHookQueryKeyDefault(
    HANDLE Handle,
    KEY_INFORMATION_CLASS Class,
    PVOID Buffer,
    PULONG BufferSize
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry QueryKey: Class=%d", Class);
    
    // Check if query should return spoofed data
    if (Class == KeyBasicInformation || Class == KeyFullInformation) {
        // Potentially modify returned data
        EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Registry QueryKey modified for Class=%d", Class);
    }
    
    return status;
}
