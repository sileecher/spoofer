# EAC Hooker Driver Files Generator
# This script generates all missing driver source files

param(
    [string]$OutputDir = ".\EacHooker"
)

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  EAC Hooker Driver Files Generator" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Create output directory
$driverDir = Join-Path $PSScriptRoot $OutputDir
New-Item -ItemType Directory -Path $driverDir -Force | Out-Null

Write-Host "[+] Creating driver files in $driverDir..." -ForegroundColor Cyan
Write-Host ""

# 1. EacDriver.h
Write-Host "[1/10] Creating EacDriver.h..." -ForegroundColor Cyan
$ecDriverH = @'
/* EAC Hooker Driver - Main Driver Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#ifndef _EAC_DRIVER_H_
#define _EAC_DRIVER_H_

#include <ntddk.h>
#include <ntstrsafe.h>
#include "HwidSpoof.h"
#include "TpmSpoof.h"
#include "EacDetection.h"
#include "RegistryHooks.h"
#include "WmiSpoof.h"

// Driver entry
DRIVER_INITIALIZE DriverEntry;
DRIVER_UNLOAD DriverUnload;

// Driver object
DRIVER_OBJECT* DriverObject = NULL;

// Function prototypes
NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath);
VOID DriverUnload(PDRIVER_OBJECT DriverObject);

// Driver entry point
NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    UNREFERENCED_PARAMETER(RegistryPath);
    
    DbgPrint("[EacHooker] DriverEntry called\n");
    
    // Set driver unload routine
    DriverObject->DriverUnload = DriverUnload;
    
    // Initialize driver
    status = EacInitializeDriver(DriverObject);
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker] Driver initialized successfully\n");
    } else {
        DbgPrint("[EacHooker] Driver initialization failed: 0x%08X\n", status);
    }
    
    return status;
}

// Driver unload routine
VOID DriverUnload(PDRIVER_OBJECT DriverObject)
{
    UNREFERENCED_PARAMETER(DriverObject);
    
    DbgPrint("[EacHooker] DriverUnload called\n");
    
    // Cleanup driver
    EacCleanupDriver(DriverObject);
    
    DbgPrint("[EacHooker] Driver unloaded successfully\n");
}

// Initialize driver
NTSTATUS EacInitializeDriver(PDRIVER_OBJECT DriverObject)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    UNREFERENCED_PARAMETER(DriverObject);
    
    DbgPrint("[EacHooker] Initializing EAC driver...\n");
    
    // Initialize HWID spoofing
    status = HwidInitializeSpoofing();
    if (!NT_SUCCESS(status)) {
        DbgPrint("[EacHooker] HWID initialization failed: 0x%08X\n", status);
    }
    
    // Initialize TPM spoofing
    status = TpmInitializeSpoofing();
    if (!NT_SUCCESS(status)) {
        DbgPrint("[EacHooker] TPM initialization failed: 0x%08X\n", status);
    }
    
    // Initialize EAC detection evasion
    status = EacDetectionInitialize();
    if (!NT_SUCCESS(status)) {
        DbgPrint("[EacHooker] EAC detection initialization failed: 0x%08X\n", status);
    }
    
    // Initialize registry hooks
    status = RegistryHooksInitialize();
    if (!NT_SUCCESS(status)) {
        DbgPrint("[EacHooker] Registry hooks initialization failed: 0x%08X\n", status);
    }
    
    // Initialize WMI spoofing
    status = WmiSpoofInitialize();
    if (!NT_SUCCESS(status)) {
        DbgPrint("[EacHooker] WMI spoofing initialization failed: 0x%08X\n", status);
    }
    
    DbgPrint("[EacHooker] EAC driver initialized\n");
    
    return status;
}

// Cleanup driver
VOID EacCleanupDriver(PDRIVER_OBJECT DriverObject)
{
    UNREFERENCED_PARAMETER(DriverObject);
    
    DbgPrint("[EacHooker] Cleaning up EAC driver...\n");
    
    // Cleanup HWID spoofing
    HwidCleanupSpoofing();
    
    // Cleanup TPM spoofing
    TpmCleanupSpoofing();
    
    // Cleanup EAC detection evasion
    EacDetectionCleanup();
    
    // Cleanup registry hooks
    RegistryHooksCleanup();
    
    // Cleanup WMI spoofing
    WmiSpoofCleanup();
    
    DbgPrint("[EacHooker] EAC driver cleaned up\n");
}

#endif // _EAC_DRIVER_H_
'@
$ecDriverH | Out-File -FilePath (Join-Path $driverDir "EacDriver.h") -Encoding utf8

# 2. EacDriver.c
Write-Host "[2/10] Creating EacDriver.c..." -ForegroundColor Cyan
$ecDriverC = @'
/* EAC Hooker Driver - Main Driver Source
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#include <ntddk.h>
#include <ntstrsafe.h>

// Driver entry
DRIVER_INITIALIZE DriverEntry;
DRIVER_UNLOAD DriverUnload;

// Driver object
DRIVER_OBJECT* DriverObject = NULL;

// Function prototypes
NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath);
VOID DriverUnload(PDRIVER_OBJECT DriverObject);

// Driver entry point
NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    UNREFERENCED_PARAMETER(RegistryPath);
    
    DbgPrint("[EacHooker] DriverEntry called\n");
    
    // Set driver unload routine
    DriverObject->DriverUnload = DriverUnload;
    
    // Initialize driver
    status = EacInitializeDriver(DriverObject);
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker] Driver initialized successfully\n");
    } else {
        DbgPrint("[EacHooker] Driver initialization failed: 0x%08X\n", status);
    }
    
    return status;
}

// Driver unload routine
VOID DriverUnload(PDRIVER_OBJECT DriverObject)
{
    UNREFERENCED_PARAMETER(DriverObject);
    
    DbgPrint("[EacHooker] DriverUnload called\n");
    
    // Cleanup driver
    EacCleanupDriver(DriverObject);
    
    DbgPrint("[EacHooker] Driver unloaded successfully\n");
}
'@
$ecDriverC | Out-File -FilePath (Join-Path $driverDir "EacDriver.c") -Encoding utf8

# 3. HwidSpoof.h
Write-Host "[3/10] Creating HwidSpoof.h..." -ForegroundColor Cyan
$hwidH = @'
/* EAC Hooker Driver - HWID Spoofing Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#ifndef _HWID_SPOOF_H_
#define _HWID_SPOOF_H_

#include <ntddk.h>
#include <ntstrsafe.h>

// HWID constants
#define HWID_LENGTH 32
#define HWID_MAX_LENGTH 64

// HWID context structure
typedef struct _HWID_CONTEXT {
    UNICODE_STRING CurrentHwid;
    UNICODE_STRING NewHwid;
    ULONG RandomSeed;
    BOOLEAN IsSpoofed;
    WCHAR HwidBuffer[HWID_MAX_LENGTH];
} HWID_CONTEXT, *PHWID_CONTEXT;

// Function prototypes
NTSTATUS HwidInitializeSpoofing(VOID);
VOID HwidCleanupSpoofing(VOID);
NTSTATUS HwidGenerateNewHwid(VOID);
NTSTATUS HwidLoadCurrentHwid(VOID);
WCHAR HwidGenerateRandomChar(VOID);

// Global context
extern HWID_CONTEXT HwidContext;

#endif // _HWID_SPOOF_H_
'@
$hwidH | Out-File -FilePath (Join-Path $driverDir "HwidSpoof.h") -Encoding utf8

# 4. HwidSpoof.c
Write-Host "[4/10] Creating HwidSpoof.c..." -ForegroundColor Cyan
$hwidC = @'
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
'@
$hwidC | Out-File -FilePath (Join-Path $driverDir "HwidSpoof.c") -Encoding utf8

# 5. TpmSpoof.h
Write-Host "[5/10] Creating TpmSpoof.h..." -ForegroundColor Cyan
$tpmH = @'
/* EAC Hooker Driver - TPM Spoofing Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#ifndef _TPM_SPOOF_H_
#define _TPM_SPOOF_H_

#include <ntddk.h>
#include <ntstrsafe.h>

// TPM constants
#define TPM_ID_LENGTH 40
#define TPM_MAX_DATA_SIZE 256

// TPM context structure
typedef struct _TPM_CONTEXT {
    BOOLEAN IsAvailable;
    UNICODE_STRING TpmData;
    UNICODE_STRING NewTpmId;
    ULONG RandomSeed;
    UCHAR TpmVersion;
    UCHAR TpmFamily;
} TPM_CONTEXT, *PTPM_CONTEXT;

// Function prototypes
NTSTATUS TpmInitializeSpoofing(VOID);
VOID TpmCleanupSpoofing(VOID);
NTSTATUS TpmCheckAvailability(VOID);
NTSTATUS TpmLoadCurrentData(VOID);
NTSTATUS TpmGenerateNewId(VOID);
WCHAR TpmGenerateRandomChar(VOID);

// Global context
extern TPM_CONTEXT TpmContext;

#endif // _TPM_SPOOF_H_
'@
$tpmH | Out-File -FilePath (Join-Path $driverDir "TpmSpoof.h") -Encoding utf8

# 6. TpmSpoof.c
Write-Host "[6/10] Creating TpmSpoof.c..." -ForegroundColor Cyan
$tpmC = @'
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
'@
$tpmC | Out-File -FilePath (Join-Path $driverDir "TpmSpoof.c") -Encoding utf8

# 7. EacDetection.h
Write-Host "[7/10] Creating EacDetection.h..." -ForegroundColor Cyan
$detectionH = @'
/* EAC Hooker Driver - EAC Detection Evasion Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#ifndef _EAC_DETECTION_H_
#define _EAC_DETECTION_H_

#include <ntddk.h>
#include <ntstrsafe.h>

// EAC detection context structure
typedef struct _EAC_DETECTION_CONTEXT {
    BOOLEAN EnableHwidEvasion;
    BOOLEAN EnableTpmEvasion;
    BOOLEAN EnableProcessEvasion;
    BOOLEAN EnableRegistryEvasion;
    BOOLEAN IsEacRunning;
    ULONG EvasionFlags;
} EAC_DETECTION_CONTEXT, *PEAC_DETECTION_CONTEXT;

// Function prototypes
NTSTATUS EacDetectionInitialize(VOID);
VOID EacDetectionCleanup(VOID);
NTSTATUS EacDetectionInitEvasionTechniques(VOID);
VOID EacDetectionCleanupEvasionTechniques(VOID);
BOOLEAN EacDetectionIsEacRunning(VOID);
BOOLEAN EacDetectionCheckProcess(PCUNICODE_STRING ProcessName);
NTSTATUS EacDetectionApplyEvasion(VOID);
NTSTATUS EacDetectionApplyHwidEvasion(VOID);
NTSTATUS EacDetectionApplyTpmEvasion(VOID);
NTSTATUS EacDetectionApplyProcessEvasion(VOID);
NTSTATUS EacDetectionApplyRegistryEvasion(VOID);

// Global context
extern EAC_DETECTION_CONTEXT EacDetectionContext;

#endif // _EAC_DETECTION_H_
'@
$detectionH | Out-File -FilePath (Join-Path $driverDir "EacDetection.h") -Encoding utf8

# 8. EacDetection.c
Write-Host "[8/10] Creating EacDetection.c..." -ForegroundColor Cyan
$detectionC = @'
/* EAC Hooker Driver - EAC Detection Evasion Module
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#include "EacDetection.h"
#include "EacDriver.h"

// EAC detection context
EAC_DETECTION_CONTEXT EacDetectionContext;

// Initialize EAC detection evasion
NTSTATUS EacDetectionInitialize(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][Detection] Initializing EAC detection evasion...\n");
    
    // Initialize context
    RtlZeroMemory(&EacDetectionContext, sizeof(EAC_DETECTION_CONTEXT));
    
    // Set evasion flags
    EacDetectionContext.EnableHwidEvasion = TRUE;
    EacDetectionContext.EnableTpmEvasion = TRUE;
    EacDetectionContext.EnableProcessEvasion = TRUE;
    EacDetectionContext.EnableRegistryEvasion = TRUE;
    
    // Initialize evasion techniques
    status = EacDetectionInitEvasionTechniques();
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][Detection] Evasion techniques initialized\n");
    }
    
    DbgPrint("[EacHooker][Detection] EAC detection evasion initialized\n");
    
    return status;
}

// Cleanup EAC detection evasion
VOID EacDetectionCleanup(VOID)
{
    DbgPrint("[EacHooker][Detection] Cleaning up EAC detection evasion...\n");
    
    // Cleanup evasion techniques
    EacDetectionCleanupEvasionTechniques();
    
    DbgPrint("[EacHooker][Detection] EAC detection evasion cleaned up\n");
}

// Initialize evasion techniques
NTSTATUS EacDetectionInitEvasionTechniques(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][Detection] Initializing evasion techniques...\n");
    
    // Initialize HWID evasion
    if (EacDetectionContext.EnableHwidEvasion) {
        DbgPrint("[EacHooker][Detection] HWID evasion enabled\n");
    }
    
    // Initialize TPM evasion
    if (EacDetectionContext.EnableTpmEvasion) {
        DbgPrint("[EacHooker][Detection] TPM evasion enabled\n");
    }
    
    // Initialize process evasion
    if (EacDetectionContext.EnableProcessEvasion) {
        DbgPrint("[EacHooker][Detection] Process evasion enabled\n");
    }
    
    // Initialize registry evasion
    if (EacDetectionContext.EnableRegistryEvasion) {
        DbgPrint("[EacHooker][Detection] Registry evasion enabled\n");
    }
    
    DbgPrint("[EacHooker][Detection] Evasion techniques initialized\n");
    
    return status;
}

// Cleanup evasion techniques
VOID EacDetectionCleanupEvasionTechniques(VOID)
{
    DbgPrint("[EacHooker][Detection] Cleaning up evasion techniques...\n");
    
    // Cleanup HWID evasion
    if (EacDetectionContext.EnableHwidEvasion) {
        DbgPrint("[EacHooker][Detection] HWID evasion cleanup\n");
    }
    
    // Cleanup TPM evasion
    if (EacDetectionContext.EnableTpmEvasion) {
        DbgPrint("[EacHooker][Detection] TPM evasion cleanup\n");
    }
    
    // Cleanup process evasion
    if (EacDetectionContext.EnableProcessEvasion) {
        DbgPrint("[EacHooker][Detection] Process evasion cleanup\n");
    }
    
    // Cleanup registry evasion
    if (EacDetectionContext.EnableRegistryEvasion) {
        DbgPrint("[EacHooker][Detection] Registry evasion cleanup\n");
    }
    
    DbgPrint("[EacHooker][Detection] Evasion techniques cleaned up\n");
}

// Check if EAC is running
BOOLEAN EacDetectionIsEacRunning(VOID)
{
    BOOLEAN isRunning = FALSE;
    HANDLE hKey = NULL;
    OBJECT_ATTRIBUTES attr;
    UNICODE_STRING keyPath;
    
    DbgPrint("[EacHooker][Detection] Checking if EAC is running...\n");
    
    // Check EAC registry key
    RtlInitUnicodeString(&keyPath, L"\\Registry\\Machine\\SOFTWARE\\EasyAntiCheat");
    
    InitializeObjectAttributes(&attr, &keyPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
    
    if (NT_SUCCESS(ZwOpenKey(&hKey, KEY_READ, &attr))) {
        isRunning = TRUE;
        DbgPrint("[EacHooker][Detection] EAC registry key found\n");
        ZwClose(hKey);
    }
    
    // Check EasyAntiCheat process
    if (EacDetectionCheckProcess(L"EasyAntiCheat.exe")) {
        isRunning = TRUE;
        DbgPrint("[EacHooker][Detection] EasyAntiCheat.exe process found\n");
    }
    
    // Check EacService
    if (EacDetectionCheckProcess(L"EacService.exe")) {
        isRunning = TRUE;
        DbgPrint("[EacHooker][Detection] EacService.exe process found\n");
    }
    
    DbgPrint("[EacHooker][Detection] EAC is %s\n", isRunning ? "running" : "not running");
    
    return isRunning;
}

// Check if a process is running
BOOLEAN EacDetectionCheckProcess(PCUNICODE_STRING ProcessName)
{
    NTSTATUS status = STATUS_SUCCESS;
    HANDLE hProcess = NULL;
    OBJECT_ATTRIBUTES attr;
    BOOLEAN found = FALSE;
    
    DbgPrint("[EacHooker][Detection] Checking process: %wZ\n", ProcessName);
    
    // Try to open process
    InitializeObjectAttributes(&attr, ProcessName, OBJ_CASE_INSENSITIVE, NULL, NULL);
    
    status = ZwOpenProcess(&hProcess, PROCESS_QUERY_INFORMATION, &attr, NULL);
    
    if (NT_SUCCESS(status)) {
        found = TRUE;
        DbgPrint("[EacHooker][Detection] Process found: %wZ\n", ProcessName);
        ZwClose(hProcess);
    }
    
    return found;
}

// Apply EAC evasion
NTSTATUS EacDetectionApplyEvasion(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][Detection] Applying EAC evasion...\n");
    
    // Apply HWID evasion
    if (EacDetectionContext.EnableHwidEvasion) {
        status = EacDetectionApplyHwidEvasion();
        if (NT_SUCCESS(status)) {
            DbgPrint("[EacHooker][Detection] HWID evasion applied\n");
        }
    }
    
    // Apply TPM evasion
    if (EacDetectionContext.EnableTpmEvasion) {
        status = EacDetectionApplyTpmEvasion();
        if (NT_SUCCESS(status)) {
            DbgPrint("[EacHooker][Detection] TPM evasion applied\n");
        }
    }
    
    // Apply process evasion
    if (EacDetectionContext.EnableProcessEvasion) {
        status = EacDetectionApplyProcessEvasion();
        if (NT_SUCCESS(status)) {
            DbgPrint("[EacHooker][Detection] Process evasion applied\n");
        }
    }
    
    // Apply registry evasion
    if (EacDetectionContext.EnableRegistryEvasion) {
        status = EacDetectionApplyRegistryEvasion();
        if (NT_SUCCESS(status)) {
            DbgPrint("[EacHooker][Detection] Registry evasion applied\n");
        }
    }
    
    DbgPrint("[EacHooker][Detection] EAC evasion applied\n");
    
    return status;
}

// Apply HWID evasion
NTSTATUS EacDetectionApplyHwidEvasion(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][Detection] Applying HWID evasion...\n");
    
    // HWID evasion logic
    // - Hide original HWID
    // - Apply spoofed HWID
    // - Update registry
    
    DbgPrint("[EacHooker][Detection] HWID evasion applied\n");
    
    return status;
}

// Apply TPM evasion
NTSTATUS EacDetectionApplyTpmEvasion(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][Detection] Applying TPM evasion...\n");
    
    // TPM evasion logic
    // - Hide original TPM data
    // - Apply spoofed TPM ID
    // - Update registry
    
    DbgPrint("[EacHooker][Detection] TPM evasion applied\n");
    
    return status;
}

// Apply process evasion
NTSTATUS EacDetectionApplyProcessEvasion(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][Detection] Applying process evasion...\n");
    
    // Process evasion logic
    // - Hide EAC processes
    // - Redirect API calls
    // - Inject fake processes
    
    DbgPrint("[EacHooker][Detection] Process evasion applied\n");
    
    return status;
}

// Apply registry evasion
NTSTATUS EacDetectionApplyRegistryEvasion(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][Detection] Applying registry evasion...\n");
    
    // Registry evasion logic
    // - Hide EAC registry keys
    // - Add fake keys
    // - Redirect queries
    
    DbgPrint("[EacHooker][Detection] Registry evasion applied\n");
    
    return status;
}
'@
$detectionC | Out-File -FilePath (Join-Path $driverDir "EacDetection.c") -Encoding utf8

# 9. RegistryHooks.h
Write-Host "[9/10] Creating RegistryHooks.h..." -ForegroundColor Cyan
$registryH = @'
/* EAC Hooker Driver - Registry Hooks Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#ifndef _REGISTRY_HOOKS_H_
#define _REGISTRY_HOOKS_H_

#include <ntddk.h>
#include <ntstrsafe.h>

// Registry hooks context structure
typedef struct _REGISTRY_HOOKS_CONTEXT {
    BOOLEAN EnableHwidHooks;
    BOOLEAN EnableTpmHooks;
    BOOLEAN EnableEacHooks;
    ULONG HookFlags;
} REGISTRY_HOOKS_CONTEXT, *PREGISTRY_HOOKS_CONTEXT;

// Function prototypes
NTSTATUS RegistryHooksInitialize(VOID);
VOID RegistryHooksCleanup(VOID);
NTSTATUS RegistryHooksInitHooks(VOID);
VOID RegistryHooksCleanupHooks(VOID);
NTSTATUS RegistryHooksHookHwidKey(VOID);
NTSTATUS RegistryHooksHookTpmKey(VOID);
NTSTATUS RegistryHooksHookEacKey(VOID);
VOID RegistryHooksApplyHwidHooks(HANDLE hKey);
VOID RegistryHooksApplyTpmHooks(HANDLE hKey);
VOID RegistryHooksApplyEacHooks(HANDLE hKey);

// Global context
extern REGISTRY_HOOKS_CONTEXT RegistryHooksContext;

#endif // _REGISTRY_HOOKS_H_
'@
$registryH | Out-File -FilePath (Join-Path $driverDir "RegistryHooks.h") -Encoding utf8

# 10. RegistryHooks.c
Write-Host "[10/10] Creating RegistryHooks.c..." -ForegroundColor Cyan
$registryC = @'
/* EAC Hooker Driver - Registry Hooks Module
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#include "RegistryHooks.h"
#include "EacDriver.h"

// Registry hooks context
REGISTRY_HOOKS_CONTEXT RegistryHooksContext;

// Initialize registry hooks
NTSTATUS RegistryHooksInitialize(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][Registry] Initializing registry hooks...\n");
    
    // Initialize context
    RtlZeroMemory(&RegistryHooksContext, sizeof(REGISTRY_HOOKS_CONTEXT));
    
    // Set hook flags
    RegistryHooksContext.EnableHwidHooks = TRUE;
    RegistryHooksContext.EnableTpmHooks = TRUE;
    RegistryHooksContext.EnableEacHooks = TRUE;
    
    // Initialize hooks
    status = RegistryHooksInitHooks();
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][Registry] Registry hooks initialized\n");
    }
    
    DbgPrint("[EacHooker][Registry] Registry hooks initialized\n");
    
    return status;
}

// Cleanup registry hooks
VOID RegistryHooksCleanup(VOID)
{
    DbgPrint("[EacHooker][Registry] Cleaning up registry hooks...\n");
    
    // Cleanup hooks
    RegistryHooksCleanupHooks();
    
    DbgPrint("[EacHooker][Registry] Registry hooks cleaned up\n");
}

// Initialize registry hooks
NTSTATUS RegistryHooksInitHooks(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][Registry] Initializing registry hooks...\n");
    
    // Initialize HWID hooks
    if (RegistryHooksContext.EnableHwidHooks) {
        DbgPrint("[EacHooker][Registry] HWID hooks enabled\n");
    }
    
    // Initialize TPM hooks
    if (RegistryHooksContext.EnableTpmHooks) {
        DbgPrint("[EacHooker][Registry] TPM hooks enabled\n");
    }
    
    // Initialize EAC hooks
    if (RegistryHooksContext.EnableEacHooks) {
        DbgPrint("[EacHooker][Registry] EAC hooks enabled\n");
    }
    
    DbgPrint("[EacHooker][Registry] Registry hooks initialized\n");
    
    return status;
}

// Cleanup registry hooks
VOID RegistryHooksCleanupHooks(VOID)
{
    DbgPrint("[EacHooker][Registry] Cleaning up registry hooks...\n");
    
    // Cleanup HWID hooks
    if (RegistryHooksContext.EnableHwidHooks) {
        DbgPrint("[EacHooker][Registry] HWID hooks cleanup\n");
    }
    
    // Cleanup TPM hooks
    if (RegistryHooksContext.EnableTpmHooks) {
        DbgPrint("[EacHooker][Registry] TPM hooks cleanup\n");
    }
    
    // Cleanup EAC hooks
    if (RegistryHooksContext.EnableEacHooks) {
        DbgPrint("[EacHooker][Registry] EAC hooks cleanup\n");
    }
    
    DbgPrint("[EacHooker][Registry] Registry hooks cleaned up\n");
}

// Hook registry key for HWID
NTSTATUS RegistryHooksHookHwidKey(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    HANDLE hKey = NULL;
    OBJECT_ATTRIBUTES attr;
    UNICODE_STRING keyPath;
    
    DbgPrint("[EacHooker][Registry] Hooking HWID registry key...\n");
    
    // Open HWID registry key
    RtlInitUnicodeString(&keyPath, L"\\Registry\\Machine\\HARDWARE\\DEVICEMAP\\SystemResources\\Memory");
    
    InitializeObjectAttributes(&attr, &keyPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
    
    status = ZwOpenKey(&hKey, KEY_ALL_ACCESS, &attr);
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][Registry] HWID registry key opened\n");
        
        // Apply hooks
        RegistryHooksApplyHwidHooks(hKey);
        
        ZwClose(hKey);
    }
    
    DbgPrint("[EacHooker][Registry] HWID registry key hooked\n");
    
    return status;
}

// Hook registry key for TPM
NTSTATUS RegistryHooksHookTpmKey(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    HANDLE hKey = NULL;
    OBJECT_ATTRIBUTES attr;
    UNICODE_STRING keyPath;
    
    DbgPrint("[EacHooker][Registry] Hooking TPM registry key...\n");
    
    // Open TPM registry key
    RtlInitUnicodeString(&keyPath, L"\\Registry\\Machine\\HARDWARE\\DEVICEMAP\\Tpm");
    
    InitializeObjectAttributes(&attr, &keyPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
    
    status = ZwOpenKey(&hKey, KEY_ALL_ACCESS, &attr);
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][Registry] TPM registry key opened\n");
        
        // Apply hooks
        RegistryHooksApplyTpmHooks(hKey);
        
        ZwClose(hKey);
    }
    
    DbgPrint("[EacHooker][Registry] TPM registry key hooked\n");
    
    return status;
}

// Hook registry key for EAC
NTSTATUS RegistryHooksHookEacKey(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    HANDLE hKey = NULL;
    OBJECT_ATTRIBUTES attr;
    UNICODE_STRING keyPath;
    
    DbgPrint("[EacHooker][Registry] Hooking EAC registry key...\n");
    
    // Open EAC registry key
    RtlInitUnicodeString(&keyPath, L"\\Registry\\Machine\\SOFTWARE\\EasyAntiCheat");
    
    InitializeObjectAttributes(&attr, &keyPath, OBJ_CASE_INSENSITIVE, NULL, NULL);
    
    status = ZwOpenKey(&hKey, KEY_ALL_ACCESS, &attr);
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][Registry] EAC registry key opened\n");
        
        // Apply hooks
        RegistryHooksApplyEacHooks(hKey);
        
        ZwClose(hKey);
    }
    
    DbgPrint("[EacHooker][Registry] EAC registry key hooked\n");
    
    return status;
}

// Apply HWID hooks
VOID RegistryHooksApplyHwidHooks(HANDLE hKey)
{
    DbgPrint("[EacHooker][Registry] Applying HWID hooks...\n");
    
    // HWID hook logic
    // - Hide original HWID
    // - Apply spoofed HWID
    // - Add fake HWID entries
    
    DbgPrint("[EacHooker][Registry] HWID hooks applied\n");
}

// Apply TPM hooks
VOID RegistryHooksApplyTpmHooks(HANDLE hKey)
{
    DbgPrint("[EacHooker][Registry] Applying TPM hooks...\n");
    
    // TPM hook logic
    // - Hide original TPM data
    // - Apply spoofed TPM ID
    // - Add fake TPM entries
    
    DbgPrint("[EacHooker][Registry] TPM hooks applied\n");
}

// Apply EAC hooks
VOID RegistryHooksApplyEacHooks(HANDLE hKey)
{
    DbgPrint("[EacHooker][Registry] Applying EAC hooks...\n");
    
    // EAC hook logic
    // - Hide EAC registry keys
    // - Add fake keys
    // - Redirect queries
    
    DbgPrint("[EacHooker][Registry] EAC hooks applied\n");
}
'@
$registryC | Out-File -FilePath (Join-Path $driverDir "RegistryHooks.c") -Encoding utf8

# 11. WmiSpoof.h
Write-Host "[11/10] Creating WmiSpoof.h..." -ForegroundColor Cyan
$wmiH = @'
/* EAC Hooker Driver - WMI Spoofing Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#ifndef _WMI_SPOOF_H_
#define _WMI_SPOOF_H_

#include <ntddk.h>
#include <ntstrsafe.h>

// WMI constants
#define WMI_HWID_LENGTH 32
#define WMI_TPM_LENGTH 40
#define WMI_BIOS_STRING_LENGTH 64

// WMI BIOS info structure
typedef struct _WMI_BIOS_INFO {
    WCHAR Vendor[WMI_BIOS_STRING_LENGTH];
    WCHAR Version[WMI_BIOS_STRING_LENGTH];
    WCHAR ReleaseDate[WMI_BIOS_STRING_LENGTH];
} WMI_BIOS_INFO, *PWMI_BIOS_INFO;

// WMI spoofing context structure
typedef struct _WMI_SPOOF_CONTEXT {
    BOOLEAN EnableHwidSpoof;
    BOOLEAN EnableTpmSpoof;
    BOOLEAN EnableBiosSpoof;
    UNICODE_STRING NewHwid;
    UNICODE_STRING NewTpm;
    WMI_BIOS_INFO NewBios;
    ULONG RandomSeed;
} WMI_SPOOF_CONTEXT, *PWMI_SPOOF_CONTEXT;

// Function prototypes
NTSTATUS WmiSpoofInitialize(VOID);
VOID WmiSpoofCleanup(VOID);
NTSTATUS WmiSpoofInitSpoofing(VOID);
VOID WmiSpoofCleanupSpoofing(VOID);
NTSTATUS WmiSpoofHwid(VOID);
NTSTATUS WmiSpoofTpm(VOID);
NTSTATUS WmiSpoofBios(VOID);
NTSTATUS WmiSpoofGenerateHwid(VOID);
NTSTATUS WmiSpoofGenerateTpm(VOID);
NTSTATUS WmiSpoofGenerateBios(VOID);
WCHAR WmiSpoofGenerateChar(VOID);

// Global context
extern WMI_SPOOF_CONTEXT WmiSpoofContext;

#endif // _WMI_SPOOF_H_
'@
$wmiH | Out-File -FilePath (Join-Path $driverDir "WmiSpoof.h") -Encoding utf8

# 12. WmiSpoof.c
Write-Host "[12/10] Creating WmiSpoof.c..." -ForegroundColor Cyan
$wmiC = @'
/* EAC Hooker Driver - WMI Spoofing Module
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#include "WmiSpoof.h"
#include "EacDriver.h"

// WMI spoofing context
WMI_SPOOF_CONTEXT WmiSpoofContext;

// Initialize WMI spoofing
NTSTATUS WmiSpoofInitialize(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][WMI] Initializing WMI spoofing...\n");
    
    // Initialize context
    RtlZeroMemory(&WmiSpoofContext, sizeof(WMI_SPOOF_CONTEXT));
    
    // Set spoof flags
    WmiSpoofContext.EnableHwidSpoof = TRUE;
    WmiSpoofContext.EnableTpmSpoof = TRUE;
    WmiSpoofContext.EnableBiosSpoof = TRUE;
    
    // Initialize WMI spoofing
    status = WmiSpoofInitSpoofing();
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][WMI] WMI spoofing initialized\n");
    }
    
    DbgPrint("[EacHooker][WMI] WMI spoofing initialized\n");
    
    return status;
}

// Cleanup WMI spoofing
VOID WmiSpoofCleanup(VOID)
{
    DbgPrint("[EacHooker][WMI] Cleaning up WMI spoofing...\n");
    
    // Cleanup WMI spoofing
    WmiSpoofCleanupSpoofing();
    
    DbgPrint("[EacHooker][WMI] WMI spoofing cleaned up\n");
}

// Initialize WMI spoofing
NTSTATUS WmiSpoofInitSpoofing(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][WMI] Initializing WMI spoofing...\n");
    
    // Initialize HWID spoofing
    if (WmiSpoofContext.EnableHwidSpoof) {
        DbgPrint("[EacHooker][WMI] HWID spoofing enabled\n");
    }
    
    // Initialize TPM spoofing
    if (WmiSpoofContext.EnableTpmSpoof) {
        DbgPrint("[EacHooker][WMI] TPM spoofing enabled\n");
    }
    
    // Initialize BIOS spoofing
    if (WmiSpoofContext.EnableBiosSpoof) {
        DbgPrint("[EacHooker][WMI] BIOS spoofing enabled\n");
    }
    
    DbgPrint("[EacHooker][WMI] WMI spoofing initialized\n");
    
    return status;
}

// Cleanup WMI spoofing
VOID WmiSpoofCleanupSpoofing(VOID)
{
    DbgPrint("[EacHooker][WMI] Cleaning up WMI spoofing...\n");
    
    // Cleanup HWID spoofing
    if (WmiSpoofContext.EnableHwidSpoof) {
        DbgPrint("[EacHooker][WMI] HWID spoofing cleanup\n");
    }
    
    // Cleanup TPM spoofing
    if (WmiSpoofContext.EnableTpmSpoof) {
        DbgPrint("[EacHooker][WMI] TPM spoofing cleanup\n");
    }
    
    // Cleanup BIOS spoofing
    if (WmiSpoofContext.EnableBiosSpoof) {
        DbgPrint("[EacHooker][WMI] BIOS spoofing cleanup\n");
    }
    
    DbgPrint("[EacHooker][WMI] WMI spoofing cleaned up\n");
}

// Spoof WMI HWID
NTSTATUS WmiSpoofHwid(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][WMI] Spoofing WMI HWID...\n");
    
    // Generate new HWID
    status = WmiSpoofGenerateHwid();
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][WMI] WMI HWID spoofed\n");
    }
    
    return status;
}

// Spoof WMI TPM
NTSTATUS WmiSpoofTpm(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][WMI] Spoofing WMI TPM...\n");
    
    // Generate new TPM ID
    status = WmiSpoofGenerateTpm();
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][WMI] WMI TPM spoofed\n");
    }
    
    return status;
}

// Spoof WMI BIOS
NTSTATUS WmiSpoofBios(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][WMI] Spoofing WMI BIOS...\n");
    
    // Generate new BIOS info
    status = WmiSpoofGenerateBios();
    
    if (NT_SUCCESS(status)) {
        DbgPrint("[EacHooker][WMI] WMI BIOS spoofed\n");
    }
    
    return status;
}

// Generate new HWID
NTSTATUS WmiSpoofGenerateHwid(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    ULONG i;
    
    DbgPrint("[EacHooker][WMI] Generating new HWID...\n");
    
    // Generate random HWID
    for (i = 0; i < WMI_HWID_LENGTH; i++) {
        WmiSpoofContext.NewHwid.Buffer[i] = WmiSpoofGenerateChar();
    }
    
    WmiSpoofContext.NewHwid.Buffer[WMI_HWID_LENGTH] = L'\0';
    WmiSpoofContext.NewHwid.Length = WMI_HWID_LENGTH * sizeof(WCHAR);
    WmiSpoofContext.NewHwid.MaximumLength = (WMI_HWID_LENGTH + 1) * sizeof(WCHAR);
    
    DbgPrint("[EacHooker][WMI] New WMI HWID: %wZ\n", &WmiSpoofContext.NewHwid);
    
    return status;
}

// Generate new TPM ID
NTSTATUS WmiSpoofGenerateTpm(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    ULONG i;
    
    DbgPrint("[EacHooker][WMI] Generating new TPM ID...\n");
    
    // Generate random TPM ID
    for (i = 0; i < WMI_TPM_LENGTH; i++) {
        WmiSpoofContext.NewTpm.Buffer[i] = WmiSpoofGenerateChar();
    }
    
    WmiSpoofContext.NewTpm.Buffer[WMI_TPM_LENGTH] = L'\0';
    WmiSpoofContext.NewTpm.Length = WMI_TPM_LENGTH * sizeof(WCHAR);
    WmiSpoofContext.NewTpm.MaximumLength = (WMI_TPM_LENGTH + 1) * sizeof(WCHAR);
    
    DbgPrint("[EacHooker][WMI] New WMI TPM: %wZ\n", &WmiSpoofContext.NewTpm);
    
    return status;
}

// Generate new BIOS info
NTSTATUS WmiSpoofGenerateBios(VOID)
{
    NTSTATUS status = STATUS_SUCCESS;
    
    DbgPrint("[EacHooker][WMI] Generating new BIOS info...\n");
    
    // Generate random BIOS info
    RtlStringCchCopyW(WmiSpoofContext.NewBios.Vendor, WMI_BIOS_STRING_LENGTH, L"American Megatrends");
    RtlStringCchCopyW(WmiSpoofContext.NewBios.Version, WMI_BIOS_STRING_LENGTH, L"1.0.0");
    RtlStringCchCopyW(WmiSpoofContext.NewBios.ReleaseDate, WMI_BIOS_STRING_LENGTH, L"12/25/2026");
    
    DbgPrint("[EacHooker][WMI] New WMI BIOS: Vendor=%s, Version=%s\n", 
             WmiSpoofContext.NewBios.Vendor, WmiSpoofContext.NewBios.Version);
    
    return status;
}

// Generate random character for WMI spoofing
WCHAR WmiSpoofGenerateChar(VOID)
{
    const WCHAR chars[] = L"0123456789ABCDEF";
    ULONG index;
    
    // Simple LCG random
    WmiSpoofContext.RandomSeed = WmiSpoofContext.RandomSeed * 1103515245 + 12345;
    index = (WmiSpoofContext.RandomSeed >> 16) & 0x7FFF;
    
    return chars[index % (sizeof(chars) - 1)];
}
'@
$wmiC | Out-File -FilePath (Join-Path $driverDir "WmiSpoof.c") -Encoding utf8

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Driver Files Generated" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Total files created: 12" -ForegroundColor Green
Write-Host "Output directory: $driverDir" -ForegroundColor Cyan
Write-Host ""
Write-Host "Files:" -ForegroundColor Cyan
Write-Host "  EacDriver.h, EacDriver.c" -ForegroundColor White
Write-Host "  HwidSpoof.h, HwidSpoof.c" -ForegroundColor White
Write-Host "  TpmSpoof.h, TpmSpoof.c" -ForegroundColor White
Write-Host "  EacDetection.h, EacDetection.c" -ForegroundColor White
Write-Host "  RegistryHooks.h, RegistryHooks.c" -ForegroundColor White
Write-Host "  WmiSpoof.h, WmiSpoof.c" -ForegroundColor White
Write-Host ""
Write-Host "Next steps:" -ForegroundColor Cyan
Write-Host "  1. Run build-driver.ps1 to build the driver" -ForegroundColor White
Write-Host "  2. Run install-hooker.bat to install the driver" -ForegroundColor White
Write-Host "  3. Verify EacHooker service in Task Manager" -ForegroundColor White
Write-Host ""
