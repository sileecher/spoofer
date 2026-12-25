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
