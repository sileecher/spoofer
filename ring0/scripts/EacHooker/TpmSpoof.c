/* EAC Hooker Driver - TPM Spoofing Module
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#include "TpmSpoof.h"
#include "EacDriver.h"

// TPM context
TPM_CONTEXT TpmContext;

// Initialize TPM spoofing
NTSTATUS TpmInitializeSpoofing(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][TPM] Initializing TPM spoofing...\n");
    
    // Initialize context
    RtlZeroMemory(&TpmContext, sizeof(TPM_CONTEXT));
    
    // Check if TPM is available
    status = TpmCheckAvailability();
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][TPM] TPM is available\n");
        
        // Load current TPM data
        status = TpmLoadCurrentData();
        
        if (NT_SUCCESS(status)) {
            DbgPrint("[EacHooker][TPM] Current TPM data loaded\n");
        }
    } else {
        DbgPrint("[EacHooker][TPM] TPM not available, spoofing will be simulated\n");
    }
    
    DbgPrint("[EacHooker][TPM] TPM spoofing initialized\n");
    
    return status;
}

// Cleanup TPM spoofing
VOID TpmCleanupSpoofing(VOID)
{
    DbgPrint("[EacHooker][TPM] Cleaning up TPM spoofing...\n");
    
    // Free allocated memory
    if (TpmContext.TpmData.Buffer) {
        ExFreePool(TpmContext.TpmData.Buffer);
    }
    
    DbgPrint("[EacHooker][TPM] TPM spoofing cleaned up\n");
}

// Check if TPM is available
NTSTATUS TpmCheckAvailability(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    HANDLE hKey = NULL;
    OBJECT_ATTRIBUTES attr;
    UNICODE_STRING keyPath;
    
    DbgPrint("[EacHooker][TPM] Checking TPM availability...\n");
    
    // Check TPM registry key
    RtlInitUnicodeString(&keyPath, L"\\Registry\\Machine\\HARDWARE\\DEVICEMAP\\Tpm");
    
    InitializeObjectAttributes(&attr, &keyPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
    
    status = ZwOpenKey(&hKey, KEY_READ, &attr);
    
    if (NT_SUCCESS(status)) {
        TpmContext.IsAvailable = TRUE;
        DbgPrint("[EacHooker][TPM] TPM registry key found\n");
        ZwClose(hKey);
    } else {
        TpmContext.IsAvailable = FALSE;
        DbgPrint("[EacHooker][TPM] TPM registry key not found (will spoof)\n");
    }
    
    return status;
}

// Load current TPM data from registry
NTSTATUS TpmLoadCurrentData(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    HANDLE hKey = NULL;
    OBJECT_ATTRIBUTES attr;
    UNICODE_STRING keyPath;
    UNICODE_STRING valueName;
    PKEY_VALUE_PARTIAL_VALUE valueData = NULL;
    ULONG resultLength;
    
    DbgPrint("[EacHooker][TPM] Loading current TPM data...\n");
    
    // Open TPM registry key
    RtlInitUnicodeString(&keyPath, L"\\Registry\\Machine\\HARDWARE\\DEVICEMAP\\Tpm");
    
    InitializeObjectAttributes(&attr, &keyPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
    
    status = ZwOpenKey(&hKey, KEY_READ, &attr);
    
    if (NT_SUCCESS(status)) {
        // Get TPM data
        RtlInitUnicodeString(&valueName, L"TpmData");
        
        status = ZwQueryValueKey(hKey, &valueName, KeyValuePartialInformation,
                                  NULL, 0, &resultLength);
        
        if (status == STATUS_BUFFER_OVERFLOW || status == STATUS_BUFFER_TOO_SMALL) {
            valueData = ExAllocatePool2(POOL_FLAG_NON_PAGED, resultLength, 'TPMD');
            
            if (valueData) {
                status = ZwQueryValueKey(hKey, &valueName, KeyValuePartialInformation,
                                          valueData, resultLength, &resultLength);
                
                if (NT_SUCCESS(status)) {
                    DbgPrint("[EacHooker][TPM] TPM data loaded\n");
                }
                
                ExFreePool(valueData);
            }
        }
        
        ZwClose(hKey);
    }
    
    DbgPrint("[EacHooker][TPM] TPM data loaded: 0x%08X\n", status);
    
    return status;
}

// Generate new TPM ID
NTSTATUS TpmGenerateNewId(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    ULONG i;
    
    DbgPrint("[EacHooker][TPM] Generating new TPM ID...\n");
    
    // Generate random TPM ID
    for (i = 0; i < TPM_ID_LENGTH; i++) {
        TpmContext.NewTpmId.Buffer[i] = TpmGenerateRandomChar();
    }
    
    TpmContext.NewTpmId.Buffer[TPM_ID_LENGTH] = L'\0';
    TpmContext.NewTpmId.Length = TPM_ID_LENGTH * sizeof(WCHAR);
    TpmContext.NewTpmId.MaximumLength = (TPM_ID_LENGTH + 1) * sizeof(WCHAR);
    
    DbgPrint("[EacHooker][TPM] New TPM ID: %wZ\n", &TpmContext.NewTpmId);
    
    return status;
}

// Generate random character for TPM ID
WCHAR TpmGenerateRandomChar(VOID)
{
    const WCHAR chars[] = L"0123456789ABCDEF";
    ULONG index;
    
    // Simple LCG random
    TpmContext.RandomSeed = TpmContext.RandomSeed * 1103515245 + 12345;
    index = (TpmContext.RandomSeed >> 16) & 0x7FFF;
    
    return chars[index % (sizeof(chars) - 1)];
}
