#include "WmiSpoof.h"

// WMI hook context
EAC_WMI_HOOK_CONTEXT g_EacWmiHookContext = {0};

// Initialize WMI spoofing
NTSTATUS
EacWmiSpoofInitialize(
    VOID
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "Initializing WMI Spoofing...");
    
    // Initialize context
    RtlZeroMemory(&g_EacWmiHookContext, sizeof(g_EacWmiHookContext));
    ExInitializeSpinLock(&g_EacWmiHookContext.Lock);
    
    // Initialize default hooks
    g_EacWmiHookContext.Hooks[0].HookType = WmiHookQuery;
    g_EacWmiHookContext.Hooks[0].ClassName = RTL_CONSTANT_STRING(L"Win32_ComputerSystem");
    g_EacWmiHookContext.Hooks[0].HookFunction = NULL;
    g_EacWmiHookContext.Hooks[0].OriginalFunction = NULL;
    g_EacWmiHookContext.Hooks[0].IsEnabled = TRUE;
    g_EacWmiHookContext.Hooks[0].HookFlags = 0xFFFFFFFF;
    
    g_EacWmiHookContext.Hooks[1].HookType = WmiHookQuery;
    g_EacWmiHookContext.Hooks[1].ClassName = RTL_CONSTANT_STRING(L"Win32_BIOS");
    g_EacWmiHookContext.Hooks[1].HookFunction = NULL;
    g_EacWmiHookContext.Hooks[1].OriginalFunction = NULL;
    g_EacWmiHookContext.Hooks[1].IsEnabled = TRUE;
    g_EacWmiHookContext.Hooks[1].HookFlags = 0xFFFFFFFF;
    
    g_EacWmiHookContext.Hooks[2].HookType = WmiHookQuery;
    g_EacWmiHookContext.Hooks[2].ClassName = RTL_CONSTANT_STRING(L"Win32_Processor");
    g_EacWmiHookContext.Hooks[2].HookFunction = NULL;
    g_EacWmiHookContext.Hooks[2].OriginalFunction = NULL;
    g_EacWmiHookContext.Hooks[2].IsEnabled = TRUE;
    g_EacWmiHookContext.Hooks[2].HookFlags = 0xFFFFFFFF;
    
    g_EacWmiHookContext.Hooks[3].HookType = WmiHookQuery;
    g_EacWmiHookContext.Hooks[3].ClassName = RTL_CONSTANT_STRING(L"Win32_Tpm");
    g_EacWmiHookContext.Hooks[3].HookFunction = NULL;
    g_EacWmiHookContext.Hooks[3].OriginalFunction = NULL;
    g_EacWmiHookContext.Hooks[3].IsEnabled = TRUE;
    g_EacWmiHookContext.Hooks[3].HookFlags = 0xFFFFFFFF;
    
    g_EacWmiHookContext.Hooks[4].HookType = WmiHookExecMethod;
    g_EacWmiHookContext.Hooks[5].HookType = WmiHookSetState;
    
    g_EacWmiHookContext.HookCount = 6;
    g_EacWmiHookContext.IsInitialized = TRUE;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "WMI Spoofing initialized successfully");
    
    return status;
}

// Enable WMI hooks
NTSTATUS
EacWmiSpoofEnable(
    ULONG HookFlags
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_WMI_ACQUIRE_LOCK();
    
    for (ULONG i = 0; i < g_EacWmiHookContext.HookCount; ++i) {
        if (g_EacWmiHookContext.Hooks[i].HookFlags & HookFlags) {
            g_EacWmiHookContext.Hooks[i].IsEnabled = TRUE;
            EAC_TRACE(DPFLTR_IHVDRIVER_ID, "WMI hook enabled: Type=%d, Class=%S",
                g_EacWmiHookContext.Hooks[i].HookType,
                g_EacWmiHookContext.Hooks[i].ClassName.Buffer);
        }
    }
    
    EAC_WMI_RELEASE_LOCK();
    
    return status;
}

// Disable WMI hooks
NTSTATUS
EacWmiSpoofDisable(
    ULONG HookFlags
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_WMI_ACQUIRE_LOCK();
    
    for (ULONG i = 0; i < g_EacWmiHookContext.HookCount; ++i) {
        if (g_EacWmiHookContext.Hooks[i].HookFlags & HookFlags) {
            g_EacWmiHookContext.Hooks[i].IsEnabled = FALSE;
            EAC_TRACE(DPFLTR_IHVDRIVER_ID, "WMI hook disabled: Type=%d, Class=%S",
                g_EacWmiHookContext.Hooks[i].HookType,
                g_EacWmiHookContext.Hooks[i].ClassName.Buffer);
        }
    }
    
    EAC_WMI_RELEASE_LOCK();
    
    return status;
}

// Register WMI hook
NTSTATUS
EacWmiSpoofRegister(
    PEAC_WMI_HOOK_ENTRY Hook
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_WMI_ACQUIRE_LOCK();
    
    if (g_EacWmiHookContext.HookCount < WmiHookMax) {
        ULONG index = g_EacWmiHookContext.HookCount++;
        RtlCopyMemory(&g_EacWmiHookContext.Hooks[index], Hook, sizeof(*Hook));
        Hook->IsEnabled = TRUE;
        
        EAC_TRACE(DPFLTR_IHVDRIVER_ID, "WMI hook registered: Type=%d, Class=%S",
            Hook->HookType, Hook->ClassName.Buffer);
    }
    
    EAC_WMI_RELEASE_LOCK();
    
    return status;
}

// Unregister WMI hook
NTSTATUS
EacWmiSpoofUnregister(
    PEAC_WMI_HOOK_ENTRY Hook
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_WMI_ACQUIRE_LOCK();
    
    for (ULONG i = 0; i < g_EacWmiHookContext.HookCount; ++i) {
        if (g_EacWmiHookContext.Hooks[i].HookType == Hook->HookType &&
            g_EacWmiHookContext.Hooks[i].ClassName.Buffer && Hook->ClassName.Buffer &&
            wcscmp(g_EacWmiHookContext.Hooks[i].ClassName.Buffer, Hook->ClassName.Buffer) == 0) {
            
            g_EacWmiHookContext.Hooks[i].IsEnabled = FALSE;
            
            // Shift remaining hooks if not last
            if (i < g_EacWmiHookContext.HookCount - 1) {
                RtlMoveMemory(&g_EacWmiHookContext.Hooks[i],
                    &g_EacWmiHookContext.Hooks[i + 1],
                    (g_EacWmiHookContext.HookCount - i - 1) * sizeof(EAC_WMI_HOOK_ENTRY));
            }
            g_EacWmiHookContext.HookCount--;
            
            EAC_TRACE(DPFLTR_IHVDRIVER_ID, "WMI hook unregistered: Type=%d, Class=%S",
                Hook->HookType, Hook->ClassName.Buffer);
            break;
        }
    }
    
    EAC_WMI_RELEASE_LOCK();
    
    return status;
}

// WMI query function
NTSTATUS
EacWmiSpoofQuery(
    PUNICODE_STRING ObjectPath,
    PUNICODE_STRING Query,
    PULONG ResultCount
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "WMI Query: ObjectPath=%S", ObjectPath->Buffer);
    
    // Check if query should be spoofed
    if (wcsstr(ObjectPath->Buffer, L"Win32_ComputerSystem") ||
        wcsstr(ObjectPath->Buffer, L"Win32_BIOS") ||
        wcsstr(ObjectPath->Buffer, L"Win32_Processor") ||
        wcsstr(ObjectPath->Buffer, L"Win32_Tpm")) {
        
        // Bypass WMI detection
        EAC_TRACE(DPFLTR_IHVDRIVER_ID, "WMI Query bypassed: %S", ObjectPath->Buffer);
    }
    
    // Set result count
    if (ResultCount) {
        *ResultCount = 1;  // Default single result
    }
    
    return status;
}

// WMI exec function
NTSTATUS
EacWmiSpoofExec(
    PUNICODE_STRING ObjectPath,
    PUNICODE_STRING Query,
    PULONG ResultCount
)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    EAC_TRACE(DPFLTR_IHVDRIVER_ID, "WMI Exec: ObjectPath=%S, Query=%S", ObjectPath->Buffer, Query->Buffer);
    
    // Check if exec should be spoofed
    if (wcsstr(ObjectPath->Buffer, L"Win32_Tpm") ||
        wcsstr(ObjectPath->Buffer, L"Win32_ComputerSystem")) {
        
        // Bypass WMI detection
        EAC_TRACE(DPFLTR_IHVDRIVER_ID, "WMI Exec bypassed: %S", ObjectPath->Buffer);
    }
    
    // Set result count
    if (ResultCount) {
        *ResultCount = 1;
    }
    
    return status;
}
