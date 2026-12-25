/* EAC Hooker Driver - HWID Spoofing Module
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#include "HwidSpoof.h"
#include "EacDriver.h"

// HWID context
HWID_CONTEXT HwidContext;

// Initialize HWID spoofing
NTSTATUS HwidInitializeSpoofing(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][HWID] Initializing HWID spoofing...\n");
    
    // Initialize context
    RtlZeroMemory(&HwidContext, sizeof(HWID_CONTEXT));
    
    // Load current HWID
    status = HwidLoadCurrentHwid();
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][HWID] Current HWID loaded\n");
    }
    
    // Initialize random generator
    HwidContext.RandomSeed = KeQueryPerformanceCounter().LowPart;
    
    DbgPrint("[EacHooker][HWID] HWID spoofing initialized\n");
    
    return status;
}

// Cleanup HWID spoofing
VOID HwidCleanupSpoofing(VOID)
{
    DbgPrint("[EacHooker][HWID] Cleaning up HWID spoofing...\n");
    
    // Free allocated memory
    if (HwidContext.NewHwid.Buffer) {
        ExFreePool(HwidContext.NewHwid.Buffer);
    }
    
    DbgPrint("[EacHooker][HWID] HWID spoofing cleaned up\n");
}

// Generate new HWID
NTSTATUS HwidGenerateNewHwid(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    ULONG i;
    
    DbgPrint("[EacHooker][HWID] Generating new HWID...\n");
    
    // Generate random HWID
    for (i = 0; i < HWID_LENGTH; i++) {
        HwidContext.NewHwid.Buffer[i] = HwidGenerateRandomChar();
    }
    
    HwidContext.NewHwid.Buffer[HWID_LENGTH] = L'\0';
    HwidContext.NewHwid.Length = HWID_LENGTH * sizeof(WCHAR);
    HwidContext.NewHwid.MaximumLength = (HWID_LENGTH + 1) * sizeof(WCHAR);
    
    DbgPrint("[EacHooker][HWID] New HWID: %wZ\n", &HwidContext.NewHwid);
    
    return status;
}

// Load current HWID from registry
NTSTATUS HwidLoadCurrentHwid(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    HANDLE hKey = NULL;
    OBJECT_ATTRIBUTES attr;
    UNICODE_STRING keyPath;
    UNICODE_STRING valueName;
    PKEY_VALUE_PARTIAL_VALUE valueData = NULL;
    ULONG resultLength;
    
    DbgPrint("[EacHooker][HWID] Loading current HWID from registry...\n");
    
    // Open registry key
    RtlInitUnicodeString(&keyPath, L"\\Registry\\Machine\\HARDWARE\\DEVICEMAP\\SystemResources\\Memory");
    
    InitializeObjectAttributes(&attr, &keyPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
    
    status = ZwOpenKey(&hKey, KEY_READ, &attr);
    
    if (NT_SUCCESS(status)) {
        // Get current HWID
        RtlInitUnicodeString(&valueName, L"SystemHardwareAttributes");
        
        status = ZwQueryValueKey(hKey, &valueName, KeyValuePartialInformation,
                                  NULL, 0, &resultLength);
        
        if (status == STATUS_BUFFER_OVERFLOW || status == STATUS_BUFFER_TOO_SMALL) {
            valueData = ExAllocatePool2(POOL_FLAG_NON_PAGED, resultLength, 'HWID');
            
            if (valueData) {
                status = ZwQueryValueKey(hKey, &valueName, KeyValuePartialInformation,
                                          valueData, resultLength, &resultLength);
                
                if (NT_SUCCESS(status)) {
                    DbgPrint("[EacHooker][HWID] Current HWID found in registry\n");
                }
                
                ExFreePool(valueData);
            }
        }
        
        ZwClose(hKey);
    }
    
    DbgPrint("[EacHooker][HWID] Current HWID loaded: 0x%08X\n", status);
    
    return status;
}

// Generate random character for HWID
WCHAR HwidGenerateRandomChar(VOID)
{
    const WCHAR chars[] = L"0123456789ABCDEF";
    ULONG index;
    
    // Simple LCG random
    HwidContext.RandomSeed = HwidContext.RandomSeed * 1103515245 + 12345;
    index = (HwidContext.RandomSeed >> 16) & 0x7FFF;
    
    return chars[index % (sizeof(chars) - 1)];
}
