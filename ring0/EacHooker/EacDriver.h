/* EAC Hooker Driver - Main Driver Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#ifndef _EAC_DRIVER_H_
#define _EAC_DRIVER_H_

#include <ntddk.h>
#include <ntstrsafe.h>

// Driver constants
#define EAC_DRIVER_NAME L"EacHooker"
#define EAC_DEVICE_NAME L"\\Device\\EacHooker"
#define EAC_SYMLINK_NAME L"\\DosDevices\\EacHooker"

// Function prototypes
NTSTATUS EacInitializeDriver(PDRIVER_OBJECT DriverObject);
VOID EacCleanupDriver(PDRIVER_OBJECT DriverObject);

// IOCTL codes
#define IOCTL_EAC_BASE 0x8000

#define IOCTL_EAC_IOCTL_BASE (IOCTL_EAC_BASE << 2)

// Device control functions
NTSTATUS EacDispatchCreate(PDEVICE_OBJECT DeviceObject, PIRP Irp);
NTSTATUS EacDispatchClose(PDEVICE_OBJECT DeviceObject, PIRP Irp);
NTSTATUS EacDispatchIoctl(PDEVICE_OBJECT DeviceObject, PIRP Irp);

// Driver-wide context
typedef struct _EAC_DRIVER_CONTEXT {
    PDEVICE_OBJECT DeviceObject;
    UNICODE_STRING DeviceName;
    UNICODE_STRING SymbolicName;
    BOOLEAN IsInitialized;
} EAC_DRIVER_CONTEXT, *PEAC_DRIVER_CONTEXT;

// Global context
extern EAC_DRIVER_CONTEXT EacDriverContext;

#endif // _EAC_DRIVER_H_