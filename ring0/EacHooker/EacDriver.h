/* EAC Hooker Driver - Main Driver Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 * Compatible with WDK and standalone builds
 */

#ifndef _EAC_DRIVER_H_
#define _EAC_DRIVER_H_

// WDK includes (optional - will use stubs if not available)
#if defined(__WDK__)
#include <ntddk.h>
#include <ntstrsafe.h>
#else
// Standalone mode - provide minimal stubs for common WDK types

// Basic types if not defined
#ifndef NTSTATUS
typedef LONG NTSTATUS;
#endif

#ifndef NT_SUCCESS
#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
#endif

#ifndef STATUS_SUCCESS
#define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
#endif

#ifndef STATUS_UNSUCCESSFUL
#define STATUS_UNSUCCESSFUL ((NTSTATUS)0xC0000001L)
#endif

#ifndef PDRIVER_OBJECT
typedef struct _DRIVER_OBJECT* PDRIVER_OBJECT;
#endif

#ifndef PDEVICE_OBJECT
typedef struct _DEVICE_OBJECT* PDEVICE_OBJECT;
#endif

#ifndef PIRP
typedef struct _IRP* PIRP;
#endif

#ifndef UNICODE_STRING
typedef struct _UNICODE_STRING {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR Buffer;
} UNICODE_STRING, *PUNICODE_STRING;
#endif

#ifndef PUNICODE_STRING
typedef UNICODE_STRING* PUNICODE_STRING;
#endif

// Function return type
#ifndef NTAPI
#define NTAPI __stdcall
#endif

// Driver entry type
#ifndef DRIVER_INITIALIZE
typedef NTSTATUS (NTAPI* PDRIVER_INITIALIZE)(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath);
#define DRIVER_INITIALIZE PDRIVER_INITIALIZE
#endif

// Driver entry macro
#ifndef DRIVER_INITIALIZE
#define DRIVER_INITIALIZE DriverEntry
#endif

// Null macro
#ifndef NULL
#define NULL ((PVOID)0)
#endif

// Boolean
#ifndef BOOLEAN
typedef UCHAR BOOLEAN;
typedef BOOLEAN* PBOOLEAN;
#endif

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#endif // __WDK__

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
NTSYSAPI NTSTATUS NTAPI EacDispatchCreate(PDEVICE_OBJECT DeviceObject, PIRP Irp);
NTSYSAPI NTSTATUS NTAPI EacDispatchClose(PDEVICE_OBJECT DeviceObject, PIRP Irp);
NTSYSAPI NTSTATUS NTAPI EacDispatchIoctl(PDEVICE_OBJECT DeviceObject, PIRP Irp);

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