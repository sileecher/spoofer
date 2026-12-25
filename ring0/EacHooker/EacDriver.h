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
#include <ntdef.h>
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

#ifndef STATUS_BUFFER_OVERFLOW
#define STATUS_BUFFER_OVERFLOW ((NTSTATUS)0x8000000EL)
#endif

#ifndef STATUS_BUFFER_TOO_SMALL
#define STATUS_BUFFER_TOO_SMALL ((NTSTATUS)0x80000005L)
#endif

#ifndef STATUS_OBJECT_NAME_NOT_FOUND
#define STATUS_OBJECT_NAME_NOT_FOUND ((NTSTATUS)0x8000000DL)
#endif

#ifndef STATUS_INFO_LENGTH_MISMATCH
#define STATUS_INFO_LENGTH_MISMATCH ((NTSTATUS)0xC0000004L)
#endif

#ifndef PDRIVER_OBJECT
typedef struct _DRIVER_OBJECT* PDRIVER_OBJECT;
#endif

#ifndef DRIVER_OBJECT
typedef struct _DRIVER_OBJECT {
    SHORT Type;
    SHORT Size;
    PDRIVER_OBJECT NextDriver;
    PDRIVER_INITIALIZE DriverInit;
    PDRIVER_UNLOAD DriverUnload;
    PVOID MajorFunction[28];
    ULONG LowStackQuantity;
    ULONG CommonBuffer[2];
    PVOID DeviceObject;
    ULONG Flags;
    PVOID DriverStart;
    ULONG DriverSize;
    PVOID DriverSection;
    PVOID DriverExtension;
    UNICODE_STRING DriverName;
    PUNICODE_STRING HardwareDatabase;
    PVOID FastIoDispatch;
    PVOID DriverInitStart;
    ULONG DriverInitSize;
    PVOID CalloutList;
} DRIVER_OBJECT, *PDRIVER_OBJECT;
#endif

#ifndef PDEVICE_OBJECT
typedef struct _DEVICE_OBJECT* PDEVICE_OBJECT;
#endif

#ifndef DEVICE_OBJECT
typedef struct _DEVICE_OBJECT {
    SHORT Type;
    USHORT Size;
    LONG ReferenceCount;
    PDRIVER_OBJECT DriverObject;
    PDEVICE_OBJECT NextDevice;
    PDEVICE_OBJECT AttachedDevice;
    PIRP CurrentIrp;
    PIO_STACK_LOCATION CurrentStackLocation;
    ULONG Flags;
    PVOID DeviceExtension;
    ULONG DeviceType;
    CCHAR StackSize;
    ULONG ForegroundPriority;
    ULONG BackgroundPriority;
    ULONG Priority;
    PUNICODE_STRING DeviceName;
    PUNICODE_STRING DeviceTypeName;
} DEVICE_OBJECT, *PDEVICE_OBJECT;
#endif

#ifndef PIRP
typedef struct _IRP* PIRP;
#endif

#ifndef IRP
typedef struct _IRP {
    SHORT Type;
    USHORT Size;
    PIRP NextIrp;
    PDEVICE_OBJECT DeviceObject;
    PIRP Context;
    ULONG Flags;
    PIO_STACK_LOCATION StackLocation[8];
    PVOID Buffer;
    NTSTATUS Status;
    PVOID Information;
} IRP, *PIRP;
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

#ifndef PCUNICODE_STRING
typedef const UNICODE_STRING* PCUNICODE_STRING;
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

// Driver unload type
#ifndef PDRIVER_UNLOAD
typedef VOID (NTAPI* PDRIVER_UNLOAD)(PDRIVER_OBJECT DriverObject);
#define DRIVER_UNLOAD PDRIVER_UNLOAD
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

// HANDLE type
#ifndef HANDLE
typedef PVOID HANDLE;
typedef HANDLE* PHANDLE;
#endif

// UCHAR, ULONG, USHORT, PVOID, PWSTR definitions
#ifndef UCHAR
typedef unsigned char UCHAR;
#endif

#ifndef ULONG
typedef unsigned long ULONG;
#endif

#ifndef USHORT
typedef unsigned short USHORT;
#endif

#ifndef PVOID
typedef void* PVOID;
#endif

#ifndef PWSTR
typedef WCHAR* PWSTR;
#endif

#ifndef WCHAR
typedef wchar_t WCHAR;
#endif

// Pointer definitions
#ifndef PCHAR
typedef char* PCHAR;
#endif

#ifndef PULONG
typedef ULONG* PULONG;
#endif

#ifndef PUSHORT
typedef USHORT* PUSHORT;
#endif

#ifndef PBOOLEAN
typedef BOOLEAN* PBOOLEAN;
#endif

// ACCESS_MASK for registry operations
#ifndef ACCESS_MASK
typedef ULONG ACCESS_MASK;
#endif

#ifndef KEY_READ
#define KEY_READ 0x20019
#define KEY_WRITE 0x20006
#define KEY_ALL_ACCESS 0x2003F
#endif

// Pool allocation flags (if not from WDK)
#ifndef POOL_FLAG_NON_PAGED
#define POOL_FLAG_NON_PAGED 0x00000000
#endif

#ifndef POOL_FLAG_PAGED
#define POOL_FLAG_PAGED 0x00000001
#endif

#ifndef POOL_FLAG_WRITE
#define POOL_FLAG_WRITE 0x20000000
#endif

#ifndef POOL_FLAG_CRITICAL
#define POOL_FLAG_CRITICAL 0x00000002
#endif

// Object attributes (for registry operations)
#ifndef _OBJECT_ATTRIBUTES
#define _OBJECT_ATTRIBUTES 1
typedef struct _OBJECT_ATTRIBUTES {
    ULONG Length;
    HANDLE RootDirectory;
    PUNICODE_STRING ObjectName;
    ULONG Attributes;
    PVOID SecurityDescriptor;
    PVOID SecurityQualityOfService;
} OBJECT_ATTRIBUTES, *POBJECT_ATTRIBUTES;
#endif

#ifndef InitializeObjectAttributes
#define InitializeObjectAttributes( p, n, a, r, s ) { \
    (p)->Length = sizeof(OBJECT_ATTRIBUTES);          \
    (p)->RootDirectory = r;                           \
    (p)->Attributes = a;                              \
    (p)->ObjectName = n;                              \
    (p)->SecurityDescriptor = s;                      \
    (p)->SecurityQualityOfService = NULL;             \
}
#endif

// DbgPrint for debugging
#ifndef DbgPrint
#ifdef __WDK__
#define DbgPrint(fmt, ...) kprintf(fmt, ##__VA_ARGS__)
#else
// Fallback for standalone builds
__inline void DbgPrint(const char* fmt, ...) {
    // Simplified DbgPrint implementation
    va_list args;
    va_start(args, fmt);
    // In real driver, this would go to debug output
    (void)fmt;
    (void)args;
}
#endif
#endif

// RtlZeroMemory for memory zeroing
#ifndef RtlZeroMemory
#define RtlZeroMemory(p, s) memset((p), 0, (s))
#endif

// RtlInitUnicodeString for unicode string initialization
#ifndef RtlInitUnicodeString
#define RtlInitUnicodeString(p, s) do { \
    (p)->Length = (USHORT)wcslen(s) * sizeof(WCHAR); \
    (p)->MaximumLength = (USHORT)(wcslen(s) + 1) * sizeof(WCHAR); \
    (p)->Buffer = (PWSTR)(s);             \
} while(0)
#endif

// ExAllocatePool2 for pool allocation (standalone stub)
#ifndef ExAllocatePool2
PVOID NTAPI ExAllocatePool2(ULONG PoolFlags, SIZE_T NumberOfBytes, ULONG Tag);
#endif

#ifndef ExFreePool
#ifdef __WDK__
#define ExFreePool(p) ExFreePoolWithTag((p), 0)
#else
#define ExFreePool(p) free((p))
#endif
#endif

// malloc/free stubs for standalone builds
#ifndef __WDK__
#include <stdlib.h>
#include <string.h>
#define malloc(s) malloc(s)
#define free(p) free(p)
#define calloc(n, s) calloc(n, s)
#define realloc(p, s) realloc((p), (s))
#endif

// KeQueryPerformanceCounter for timing
#ifndef KeQueryPerformanceCounter
LARGE_INTEGER NTAPI KeQueryPerformanceCounter(VOID);
#endif

// Zw functions for registry operations
#ifndef ZwOpenKey
NTSTATUS NTAPI ZwOpenKey(PHANDLE KeyHandle, ACCESS_MASK DesiredAccess, POBJECT_ATTRIBUTES ObjectAttributes);
#endif

#ifndef ZwQueryValueKey
NTSTATUS NTAPI ZwQueryValueKey(HANDLE KeyHandle, PUNICODE_STRING ValueName, KEY_VALUE_INFORMATION_CLASS KeyValueInformationClass, PVOID KeyValueInformation, ULONG Length, PULONG ResultLength);
#endif

#ifndef ZwClose
NTSTATUS NTAPI ZwClose(HANDLE Handle);
#endif

// KEY_VALUE_PARTIAL_VALUE for registry value data
#ifndef KEY_VALUE_PARTIAL_VALUE
typedef struct _KEY_VALUE_PARTIAL_VALUE {
    ULONG TitleIndex;
    ULONG Type;
    ULONG DataSize;
    UCHAR Data[1];
} KEY_VALUE_PARTIAL_VALUE, *PKEY_VALUE_PARTIAL_VALUE;
#endif

// KEY_VALUE_INFORMATION_CLASS
#ifndef KEY_VALUE_INFORMATION_CLASS
typedef enum _KEY_VALUE_INFORMATION_CLASS {
    KeyValueBasicInformation,
    KeyValueFullInformation,
    KeyValuePartialInformation,
    KeyValueFullInformationAlign64,
    KeyValuePartialInformationAlign64,
    KeyValueNameInformation,
    KeyValueLocationInformation,
    KeyValueDisassociateInformation,
    KeyValueEntryInformation,
    KeyValueEndOfInformation
} KEY_VALUE_INFORMATION_CLASS;
#endif

// KEY_READ, KEY_WRITE, KEY_ALL_ACCESS
#ifndef KEY_READ
#define KEY_READ 0x20019
#define KEY_WRITE 0x20006
#define KEY_ALL_ACCESS 0x2003F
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