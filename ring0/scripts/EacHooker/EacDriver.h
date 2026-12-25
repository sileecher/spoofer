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
