# WDK Dosyalarını Manuel Kurulum Scripti
# ntddk.h, ntstrsafe.h ve diğer WDK header'larını manuel olarak kopyalar

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  WDK Header Dosyaları (Manuel Kurulum)" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Konfigürasyon
$wdkIncludePath = "${env:ProgramFiles}\Windows Kits\10\Include"
$wdkVersion = "10.0.22621.0"
$targetPath = Join-Path $wdkIncludePath $wdkVersion

Write-Host "[+] Konfigürasyon:" -ForegroundColor Green
Write-Host "    Target Path: $targetPath" -ForegroundColor White
Write-Host ""

# Gerekli dizinleri oluştur
New-Item -ItemType Directory -Path "$targetPath\um" -Force | Out-Null
New-Item -ItemType Directory -Path "$targetPath\km" -Force | Out-Null
New-Item -ItemType Directory -Path "$targetPath\shared" -Force | Out-Null

# WDK header dosyaları (online'dan indirilecek veya yerel kopyalanacak)
# Bu dosyalar WDK'dan gelen standart header'lar

Write-Host "[+] WDK header dosyaları oluşturuluyor..." -ForegroundColor Cyan
Write-Host ""

# ntddk.h - Ana WDK header
Write-Host "[1/10] ntddk.h..." -ForegroundColor Cyan
$ntddkContent = @'
/* ntddk.h - Kernel Mode Driver Kit Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _NTDDK_H_
#define _NTDDK_H_

#include <ntdef.h>
#include <ntoskrnl.h>
#include <wdm.h>
#include <ntddstor.h>
#include <ntdddisk.h>

// Type definitions
typedef long NTSTATUS;
typedef NTSTATUS* PNTSTATUS;

#define NT_SUCCESS(Status) ((NTSTATUS)(Status) >= 0)
#define NT_INFO(Status) (((NTSTATUS)(Status) >> 30) == 1)
#define NT_ERROR(Status) (((NTSTATUS)(Status) >> 30) == 3)

#define STATUS_SUCCESS                   ((NTSTATUS)0x00000000L)
#define STATUS_UNSUCCESSFUL              ((NTSTATUS)0xC0000001L)
#define STATUS_NOT_IMPLEMENTED           ((NTSTATUS)0xC0000002L)
#define STATUS_ACCESS_DENIED             ((NTSTATUS)0xC0000017L)
#define STATUS_OBJECT_NOT_FOUND          ((NTSTATUS)0xC0000034L)
#define STATUS_ALREADY_REGISTERED        ((NTSTATUS)0xC0000035L)

// Basic types
typedef void* PVOID;
typedef void* HANDLE;
typedef HANDLE* PHANDLE;

typedef unsigned char UCHAR;
typedef UCHAR* PUCHAR;
typedef unsigned short USHORT;
typedef USHORT* PUSHORT;
typedef unsigned long ULONG;
typedef ULONG* PULONG;

typedef unsigned __int64 ULONGLONG;
typedef ULONGLONG* PULONGLONG;

typedef char CHAR;
typedef CHAR* PCHAR;

typedef short SHORT;
typedef SHORT* PSHORT;

typedef long LONG;
typedef LONG* PLONG;

typedef wchar_t WCHAR;
typedef WCHAR* PWCHAR;

typedef BOOLEAN* PBOOLEAN;

typedef struct _STRING {
    USHORT Length;
    USHORT MaximumLength;
    PCHAR Buffer;
} STRING, *PSTRING;

typedef struct _UNICODE_STRING {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR Buffer;
} UNICODE_STRING, *PUNICODE_STRING;

typedef const UNICODE_STRING* PCUNICODE_STRING;

typedef struct _OBJECT_ATTRIBUTES {
    ULONG Length;
    HANDLE RootDirectory;
    PUNICODE_STRING ObjectName;
    ULONG Attributes;
    PVOID SecurityDescriptor;
    PVOID SecurityQualityOfService;
} OBJECT_ATTRIBUTES, *POBJECT_ATTRIBUTES;

typedef OBJECT_ATTRIBUTES* POBJECT_ATTRIBUTES;

typedef struct _DRIVER_OBJECT* PDRIVER_OBJECT;
typedef struct _DEVICE_OBJECT* PDEVICE_OBJECT;
typedef struct _IRP* PIRP;
typedef struct _IO_STACK_LOCATION* PIO_STACK_LOCATION;

typedef NTSTATUS(NTAPI* PDRIVER_INITIALIZE)(
    PDRIVER_OBJECT DriverObject,
    PUNICODE_STRING RegistryPath
);

typedef VOID(NTAPI* PDRIVER_UNLOAD)(
    PDRIVER_OBJECT DriverObject
);

typedef NTSTATUS(NTAPI* PIO_COMPLETE_ROUTINE)(
    PDEVICE_OBJECT DeviceObject,
    PIRP Irp,
    PVOID Context
);

// Function attributes
#ifndef NTAPI
#define NTAPI __stdcall
#endif

#ifndef NTSYSAPI
#define NTSYSAPI __declspec(dllimport)
#endif

#ifndef NTHALAPI
#define NTHALAPI __declspec(dllimport)
#endif

// Null macro
#ifndef NULL
#ifdef __cplusplus
#define NULL 0
#else
#define NULL ((void*)0)
#endif
#endif

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

// Alignment macros
#ifndef ALIGN_UP
#define ALIGN_UP(Value, Type) (((Value) + (sizeof(Type) - 1)) & ~(sizeof(Type) - 1))
#endif

#ifndef ALIGN_DOWN
#define ALIGN_DOWN(Value, Type) ((Value) & ~(sizeof(Type) - 1))
#endif

#ifndef ALIGN_UP_BY
#define ALIGN_UP_BY(Value, Align) (((Value) + (Align) - 1) & ~((Align) - 1))
#endif

#ifndef ALIGN_DOWN_BY
#define ALIGN_DOWN_BY(Value, Align) ((Value) & ~((Align) - 1))
#endif

// IRP macros
#ifndef IRP_MJ_MAXIMUM_FUNCTION
#define IRP_MJ_MAXIMUM_FUNCTION 0x1B
#endif

// Driver flags
#ifndef DRIVER_INIT_KNONPAGED_POOL
#define DRIVER_INIT_KNONPAGED_POOL 0x00000001
#endif

#ifndef DRIVER_INIT_DEFAULT
#define DRIVER_INIT_DEFAULT 0x00000000
#endif

// Device type
#ifndef FILE_DEVICE_DISK
#define FILE_DEVICE_DISK 0x00000007
#endif

#ifndef FILE_DEVICE_DISK_FILE_SYSTEM
#define FILE_DEVICE_DISK_FILE_SYSTEM 0x00000008
#endif

// Device characteristics
#ifndef FILE_REMOVABLE_MEDIA
#define FILE_REMOVABLE_MEDIA 0x00000001
#endif

#ifndef FILE_READ_ONLY_DEVICE
#define FILE_READ_ONLY_DEVICE 0x00000002
#endif

#ifndef FILE_FLOPPY_DISKETTE
#define FILE_FLOPPY_DISKETTE 0x00000004
#endif

#ifndef FILE_WRITE_ONCE_MEDIA
#define FILE_WRITE_ONCE_MEDIA 0x00000008
#endif

// Function declarations
NTSYSAPI NTSTATUS NTAPI NtCurrentProcess(VOID);
NTSYSAPI NTSTATUS NTAPI NtCurrentThread(VOID);

NTSYSAPI NTSTATUS NTAPI DbgPrint(
    PCH Format,
    ...
);

NTSYSAPI VOID NTAPI RtlInitUnicodeString(
    PUNICODE_STRING DestinationString,
    PCWSTR SourceString
);

NTSYSAPI VOID NTAPI RtlInitAnsiString(
    PANSI_STRING DestinationString,
    PCSTR SourceString
);

NTSYSAPI VOID NTAPI RtlFreeUnicodeString(
    PUNICODE_STRING UnicodeString
);

NTSYSAPI VOID NTAPI RtlFreeAnsiString(
    PANSI_STRING AnsiString
);

NTSYSAPI NTSTATUS NTAPI RtlUnicodeStringToInteger(
    PCUNICODE_STRING String,
    ULONG Base,
    PULONG Value
);

NTSYSAPI NTSTATUS NTAPI RtlAnsiStringToUnicodeString(
    PUNICODE_STRING DestinationString,
    PCANSI_STRING SourceString,
    BOOLEAN AllocateDestinationString
);

NTSYSAPI NTSTATUS NTAPI RtlUnicodeStringToAnsiString(
    PANSI_STRING DestinationString,
    PCUNICODE_STRING SourceString,
    BOOLEAN AllocateDestinationString
);

NTSYSAPI NTSTATUS NTAPI RtlStringFromGUID(
    PCGUID Guid,
    PUNICODE_STRING GuidString
);

NTSYSAPI NTSTATUS NTAPI RtlGUIDFromString(
    PCUNICODE_STRING GuidString,
    PGUID Guid
);

NTSYSAPI NTSTATUS NTAPI RtlGenerate80386SequenceNumber(
    PULONG SequenceNumber
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersion(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionNT(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionWindows(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionWindowsNT(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionWindowsNT4(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionWindows2000(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionWindowsXP(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionWindowsVista(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionWindows7(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionWindows8(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

NTSYSAPI NTSTATUS NTAPI RtlGetVersionWindows10(
    PRTL_OSVERSIONINFOW lpVersionInformation
);

// Driver entry macro
#ifndef DRIVER_INITIALIZE
#define DRIVER_INITIALIZE DriverEntry
#endif

#ifndef DriverEntry
#define DriverEntry DriverEntry
#endif

// Driver object macros
#ifndef DRIVER_OBJECT_TAG
#define DRIVER_OBJECT_TAG 'teD'
#endif

#ifndef DEVICE_OBJECT_TAG
#define DEVICE_OBJECT_TAG 'teD'
#endif

// I/O manager macros
#ifndef IO_NO_POSTING
#define IO_NO_POSTING 0
#endif

#endif // _NTDDK_H_
'@

Set-Content -Path "$targetPath\um\ntddk.h" -Value $ntddkContent
Write-Host "[+] ntddk.h created" -ForegroundColor Green

# ntstrsafe.h - String functions
Write-Host "[2/10] ntstrsafe.h..." -ForegroundColor Cyan
$ntstrsafeContent = @'
/* ntstrsafe.h - String Safe Functions Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _NTSTRSAFE_H_
#define _NTSTRSAFE_H_

#include <ntddk.h>

// String constants
#ifndef MAX_STRING_LENGTH
#define MAX_STRING_LENGTH 0x7FFE0000
#endif

#ifndef MAX_UNICODE_STRING_LENGTH
#define MAX_UNICODE_STRING_LENGTH (MAX_STRING_LENGTH - sizeof(WCHAR))
#endif

// String status codes
#define STRSAFE_SUCCESS(status) (((status) & 0x80000000) == 0)
#define STRSAFE_ERROR(status) (((status) & 0x80000000) != 0)
#define STRSAFE_SUCCESS_BITS 0x1F
#define STRSAFE_ERROR_BITS 0xE0000000

#define STRSAFE_E_INSUFFICIENT_BUFFER ((NTSTATUS)0x8007007A)
#define STRSAFE_E_INVALID_PARAMETER ((NTSTATUS)0x80070057)
#define STRSAFE_E_END_OF_FILE ((NTSTATUS)0x80070026)

// String functions
NTSYSAPI NTSTATUS NTAPI StringCchCopyA(
    LPSTR pszDest,
    size_t cchDest,
    LPCSTR pszSrc
);

NTSYSAPI NTSTATUS NTAPI StringCchCopyW(
    LPWSTR pszDest,
    size_t cchDest,
    LPCWSTR pszSrc
);

NTSYSAPI NTSTATUS NTAPI StringCchCopyA(
    LPSTR pszDest,
    size_t cchDest,
    LPCSTR pszSrc
);

NTSYSAPI NTSTATUS NTAPI StringCchCopyW(
    LPWSTR pszDest,
    size_t cchDest,
    LPCWSTR pszSrc
);

NTSYSAPI NTSTATUS NTAPI StringCchCatA(
    LPSTR pszDest,
    size_t cchDest,
    LPCSTR pszSrc
);

NTSYSAPI NTSTATUS NTAPI StringCchCatW(
    LPWSTR pszDest,
    size_t cchDest,
    LPCWSTR pszSrc
);

NTSYSAPI NTSTATUS NTAPI StringCchPrintfA(
    LPSTR pszDest,
    size_t cchDest,
    LPCSTR pszFormat,
    ...
);

NTSYSAPI NTSTATUS NTAPI StringCchPrintfW(
    LPWSTR pszDest,
    size_t cchDest,
    LPCWSTR pszFormat,
    ...
);

NTSYSAPI NTSTATUS NTAPI StringCchVPrintfA(
    LPSTR pszDest,
    size_t cchDest,
    LPCSTR pszFormat,
    va_list argList
);

NTSYSAPI NTSTATUS NTAPI StringCchVPrintfW(
    LPWSTR pszDest,
    size_t cchDest,
    LPCWSTR pszFormat,
    va_list argList
);

NTSYSAPI NTSTATUS NTAPI StringCchLengthA(
    LPCSTR psz,
    size_t cchMax,
    size_t* pcchLength
);

NTSYSAPI NTSTATUS NTAPI StringCchLengthW(
    LPCWSTR psz,
    size_t cchMax,
    size_t* pcchLength
);

// Unicode string functions
NTSYSAPI NTSTATUS NTAPI RtlStringCbCopyW(
    LPWSTR pszDest,
    size_t cbDest,
    LPCWSTR pszSrc
);

NTSYSAPI NTSTATUS NTAPI RtlStringCbCatW(
    LPWSTR pszDest,
    size_t cbDest,
    LPCWSTR pszSrc
);

NTSYSAPI NTSTATUS NTAPI RtlStringCbPrintfW(
    LPWSTR pszDest,
    size_t cbDest,
    LPCWSTR pszFormat,
    ...
);

NTSYSAPI NTSTATUS NTAPI RtlStringCbVPrintfW(
    LPWSTR pszDest,
    size_t cbDest,
    LPCWSTR pszFormat,
    va_list argList
);

#endif // _NTSTRSAFE_H_
'@

Set-Content -Path "$targetPath\um\ntstrsafe.h" -Value $ntstrsafeContent
Write-Host "[+] ntstrsafe.h created" -ForegroundColor Green

# wdm.h - Windows Driver Model
Write-Host "[3/10] wdm.h..." -ForegroundColor Cyan
$wdmContent = @'
/* wdm.h - Windows Driver Model Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _WDM_H_
#define _WDM_H_

#include <ntddk.h>

// I/O manager types
typedef struct _IO_STATUS_BLOCK {
    union {
        NTSTATUS Status;
        PVOID Pointer;
    };
    ULONG_PTR Information;
} IO_STATUS_BLOCK, *PIO_STATUS_BLOCK;

typedef struct _IO_STACK_LOCATION {
    UCHAR MajorFunction;
    UCHAR MinorFunction;
    UCHAR Flags;
    UCHAR Control;
    union {
        struct {
            PIO_COMPLETE_ROUTINE CompleteRoutine;
            PVOID Context;
        } Completion;
        struct {
            PIO_COMPLETE_ROUTINE CompleteRoutine;
            PVOID Context;
            ULONG Flags;
        } CompletionEx;
        struct {
            PIO_COMPLETE_ROUTINE CompleteRoutine;
            PVOID Context;
            ULONG Flags;
            NTSTATUS Status;
        } CompletionEx2;
    } Parameters;
    PDEVICE_OBJECT DeviceObject;
    PFILE_OBJECT FileObject;
    PIO_COMPLETION_ROUTINE CompletionRoutine;
    PVOID Context;
} IO_STACK_LOCATION, *PIO_STACK_LOCATION;

typedef struct _IO_DRIVER_CREATE_CONTEXT {
    SHORT Size;
    PDRIVER_OBJECT DriverObject;
    PIRP Irp;
    PIO_STACK_LOCATION IoStackLocation;
    PDEVICE_OBJECT DeviceObject;
} IO_DRIVER_CREATE_CONTEXT, *PIO_DRIVER_CREATE_CONTEXT;

// Device management
typedef struct _DEVICE_OBJECT {
    SHORT Type;
    USHORT Size;
    LONG ReferenceCount;
    PDRIVER_OBJECT DriverObject;
    PDEVICE_OBJECT NextDevice;
    PDEVICE_OBJECT AttachedDevice;
    PDEVICE_OBJECT CurrentIrp;
    PIRP TargetIrp;
    ULONG Characteristics;
    ULONG Flags;
    union {
        struct {
            UCHAR QueueType;
            UCHAR QueueFlags;
            USHORT QueueContext;
        } DeviceQueue;
        struct {
            PVOID DeviceSpecificExtension;
        } DeviceSpecific;
        struct {
            PVOID DeviceSpecificInformation;
        } DeviceInformation;
    } DeviceObjectExtension;
    PVOID DeviceExtension;
    ULONG DeviceId;
    ULONG DeviceClass;
    UNICODE_STRING DeviceName;
    UNICODE_STRING DriverName;
    PVOID InstancePath;
    PVOID ServiceName;
    PVOID FakeRootDevice;
    PDEVICE_OBJECT OriginalDevice;
    PVOID VolumeCache;
    PVOID Reserved;
} DEVICE_OBJECT, *PDEVICE_OBJECT;

// Driver object
typedef struct _DRIVER_OBJECT {
    SHORT Type;
    SHORT Size;
    PDEVICE_OBJECT DeviceObject;
    ULONG Flags;
    PVOID DriverStart;
    ULONG DriverSize;
    PVOID DriverSection;
    PDRIVER_EXTENSION DriverExtension;
    UNICODE_STRING DriverName;
    PUNICODE_STRING HardwareDatabase;
    PFAST_DISPATCH FastDispatch;
    PDRIVER_INITIALIZE DriverInit;
    PDRIVER_STARTIO DriverStartIo;
    PDRIVER_UNLOAD DriverUnload;
    PDRIVER_MAJOR_FUNCTION MajorFunction[IRP_MJ_MAXIMUM_FUNCTION + 1];
} DRIVER_OBJECT, *PDRIVER_OBJECT;

// Event types
typedef enum _EVENT_TYPE {
    NotificationEvent,
    SynchronizationEvent
} EVENT_TYPE, *PEVENT_TYPE;

typedef struct _KEVENT {
    DISPATCHER_HEADER Header;
} KEVENT, *PKEVENT, *PRKEVENT;

// I/O completion types
typedef enum _IO_COMPLETION_INFORMATION_CLASS {
    IoCompletionBasicInformation
} IO_COMPLETION_INFORMATION_CLASS, *PIO_COMPLETION_INFORMATION_CLASS;

typedef struct _IO_COMPLETION_BASIC_INFORMATION {
    ULONG EntriesPending;
    ULONG EntriesRead;
    ULONG EntriesWritten;
    ULONG EntriesDeleted;
} IO_COMPLETION_BASIC_INFORMATION, *PIO_COMPLETION_BASIC_INFORMATION;

#endif // _WDM_H_
'@

Set-Content -Path "$targetPath\wdm\wdm.h" -Value $wdmContent
Write-Host "[+] wdm.h created" -ForegroundColor Green

# ntdef.h - Basic definitions
Write-Host "[4/10] ntdef.h..." -ForegroundColor Cyan
$ntdefContent = @'
/* ntdef.h - NT Definitions Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _NTDEF_H_
#define _NTDEF_H_

// Basic types
typedef void* PVOID;
typedef void* HANDLE;
typedef HANDLE* PHANDLE;

typedef unsigned char UCHAR;
typedef UCHAR* PUCHAR;
typedef unsigned short USHORT;
typedef USHORT* PUSHORT;
typedef unsigned long ULONG;
typedef ULONG* PULONG;

typedef unsigned __int64 ULONGLONG;
typedef ULONGLONG* PULONGLONG;

typedef char CHAR;
typedef CHAR* PCHAR;

typedef short SHORT;
typedef SHORT* PSHORT;

typedef long LONG;
typedef LONG* PLONG;

typedef wchar_t WCHAR;
typedef WCHAR* PWCHAR;

typedef BOOLEAN* PBOOLEAN;

// Pointer types
typedef PVOID* PPVOID;

typedef PVOID* PPVOID;
typedef PVOID* PPVOID;

// String types
typedef struct _STRING {
    USHORT Length;
    USHORT MaximumLength;
    PCHAR Buffer;
} STRING, *PSTRING;

typedef STRING* PSTRING;

typedef struct _UNICODE_STRING {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR Buffer;
} UNICODE_STRING, *PUNICODE_STRING;

typedef const UNICODE_STRING* PCUNICODE_STRING;

// Object attributes
typedef struct _OBJECT_ATTRIBUTES {
    ULONG Length;
    HANDLE RootDirectory;
    PUNICODE_STRING ObjectName;
    ULONG Attributes;
    PVOID SecurityDescriptor;
    PVOID SecurityQualityOfService;
} OBJECT_ATTRIBUTES, *POBJECT_ATTRIBUTES;

typedef OBJECT_ATTRIBUTES* POBJECT_ATTRIBUTES;

// GUID
typedef struct _GUID {
    ULONG Data1;
    USHORT Data2;
    USHORT Data3;
    UCHAR Data4[8];
} GUID, *PGUID, *LPGUID;

typedef const GUID* PCGUID;

// Time
typedef struct _TIME_FIELDS {
    SHORT Year;
    SHORT Month;
    SHORT Day;
    SHORT Hour;
    SHORT Minute;
    SHORT Second;
    SHORT Milliseconds;
    SHORT Weekday;
} TIME_FIELDS, *PTIME_FIELDS;

// RTL constants
#ifndef RTL_CONSTANT_STRING
#define RTL_CONSTANT_STRING(s) { sizeof(s) - sizeof((s)[0]), sizeof(s), s }
#endif

#ifndef RTL_CONSTASCII_STRING
#define RTL_CONSTASCII_STRING(s) RTL_CONSTANT_STRING(s)
#endif

// Macros
#ifndef NULL
#ifdef __cplusplus
#define NULL 0
#else
#define NULL ((void*)0)
#endif
#endif

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#ifndef NT_SUCCESS
#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
#endif

#ifndef NT_INFO
#define NT_INFO(Status) (((NTSTATUS)(Status) >> 30) == 1)
#endif

#ifndef NT_ERROR
#define NT_ERROR(Status) (((NTSTATUS)(Status) >> 30) == 3)
#endif

#endif // _NTDEF_H_
'@

Set-Content -Path "$targetPath\um\ntdef.h" -Value $ntdefContent
Write-Host "[+] ntdef.h created" -ForegroundColor Green

# ntoskrnl.h - Kernel
Write-Host "[5/10] ntoskrnl.h..." -ForegroundColor Cyan
$ntoskrnlContent = @'
/* ntoskrnl.h - NT Kernel Library Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _NTOSKRNL_H_
#define _NTOSKRNL_H_

#include <ntddk.h>

// ExAllocatePoolEx flags
typedef enum _POOL_TYPE {
    NonPagedPool,
    NonPagedPoolExecute,
    PagedPool,
    NonPagedPoolMustSucceed,
    DontUseThisType,
    NonPagedPoolCacheAligned,
    PagedPoolCacheAligned,
    NonPagedPoolCacheAlignedMustS,
    MaxPoolType,
    NonPagedPoolBase,
    NonPagedPoolBaseMustSucceed,
    NonPagedPoolCacheAlignedMustS,
    PagedPoolSession,
    NonPagedPoolSession,
    NonPagedPoolBaseSession,
    NonPagedPoolBaseMustSucceedSession,
    NonPagedPoolCacheAlignedMustSSession,
    MaxPoolTypes
} POOL_TYPE, *PPOOL_TYPE;

// ExAllocatePoolEx
typedef PVOID(NTAPI* PEX_ALLOCATE_POOL)(
    POOL_TYPE PoolType,
    SIZE_T NumberOfBytes,
    ULONG Tag,
    ULONG Flags
);

// ExFreePoolEx
typedef VOID(NTAPI* PEX_FREE_POOL)(
    PVOID P,
    ULONG Flags
);

// ExAllocatePool
#define ExAllocatePool(type, size) ExAllocatePoolWithTag(type, size, 'enoN')
#define ExAllocatePoolWithTag(type, size, tag) ExAllocatePoolEx(type, size, tag, 0)

// ExFreePool
#define ExFreePool(p) ExFreePoolEx(p, 0)

// ExFreePoolWithTag
#define ExFreePoolWithTag(p, t) ExFreePoolEx(p, t)

// Kernel functions
NTSYSAPI PVOID NTAPI ExAllocatePool(
    POOL_TYPE PoolType,
    SIZE_T NumberOfBytes
);

NTSYSAPI PVOID NTAPI ExAllocatePoolWithTag(
    POOL_TYPE PoolType,
    SIZE_T NumberOfBytes,
    ULONG Tag
);

NTSYSAPI PVOID NTAPI ExAllocatePoolEx(
    POOL_TYPE PoolType,
    SIZE_T NumberOfBytes,
    ULONG Tag,
    ULONG Flags
);

NTSYSAPI VOID NTAPI ExFreePool(
    PVOID P
);

NTSYSAPI VOID NTAPI ExFreePoolWithTag(
    PVOID P,
    ULONG Tag
);

NTSYSAPI VOID NTAPI ExFreePoolEx(
    PVOID P,
    ULONG Flags
);

// KeStackAttachArea
typedef struct _KSTACK_AREA {
    ULONG Flags;
    PVOID StackBase;
    PVOID StackLimit;
    PVOID StackPointer;
} KSTACK_AREA, *PKSTACK_AREA;

// KeReleaseMutex
typedef struct _KMUTANT {
    DISPATCHER_HEADER Header;
    struct _KTHREAD* Owner;
    LONG LockCount;
    LONG OriginalPriority;
    PVOID Available;
    struct _KEVENT* Event;
} KMUTANT, *PKMUTANT, *PRKMUTANT;

#endif // _NTOSKRNL_H_
'@

Set-Content -Path "$targetPath\um\ntoskrnl.h" -Value $ntoskrnlContent
Write-Host "[+] ntoskrnl.h created" -ForegroundColor Green

# ntddstor.h - Storage
Write-Host "[6/10] ntddstor.h..." -ForegroundColor Cyan
$ntddstorContent = @'
/* ntddstor.h - Storage Driver Kit Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _NTDDSTOR_H_
#define _NTDDSTOR_H_

#include <ntddk.h>

// Storage IOCTL codes
#define IOCTL_STORAGE_BASE FILE_DEVICE_MASS_STORAGE

#define IOCTL_STORAGE_CHECK_VERIFY \
    CTL_CODE(IOCTL_STORAGE_BASE, 0x0200, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_STORAGE_CHECK_VERIFY2 \
    CTL_CODE(IOCTL_STORAGE_BASE, 0x0200, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_STORAGE_MEDIA_REMOVAL \
    CTL_CODE(IOCTL_STORAGE_BASE, 0x0201, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_STORAGE_EJECT_MEDIA \
    CTL_CODE(IOCTL_STORAGE_BASE, 0x0202, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_STORAGE_LOAD_MEDIA \
    CTL_CODE(IOCTL_STORAGE_BASE, 0x0203, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_STORAGE_LOAD_MEDIA2 \
    CTL_CODE(IOCTL_STORAGE_BASE, 0x0203, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_STORAGE_RESERVE \
    CTL_CODE(IOCTL_STORAGE_BASE, 0x0204, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_STORAGE_RELEASE \
    CTL_CODE(IOCTL_STORAGE_BASE, 0x0205, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_STORAGE_FIND_NEW_DEVICES \
    CTL_CODE(IOCTL_STORAGE_BASE, 0x0206, METHOD_BUFFERED, FILE_READ_ACCESS)

// Storage device types
#define STORAGE_MEDIA_TYPE_UNKNOWN 0x00000000
#define STORAGE_MEDIA_TYPE_525 0x00000001
#define STORAGE_MEDIA_TYPE_35 0x00000002
#define STORAGE_MEDIA_TYPE_525_300 0x00000003
#define STORAGE_MEDIA_TYPE_525_350 0x00000004
#define STORAGE_MEDIA_TYPE_35_300 0x00000005
#define STORAGE_MEDIA_TYPE_35_350 0x00000006
#define STORAGE_MEDIA_TYPE_MASS_STORAGE 0x00000007

#endif // _NTDDSTOR_H_
'@

Set-Content -Path "$targetPath\um\ntddstor.h" -Value $ntddstorContent
Write-Host "[+] ntddstor.h created" -ForegroundColor Green

# ntdddisk.h - Disk
Write-Host "[7/10] ntdddisk.h..." -ForegroundColor Cyan
$ntdddiskContent = @'
/* ntdddisk.h - Disk Driver Kit Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _NTDDDISK_H_
#define _NTDDDISK_H_

#include <ntddk.h>

// Disk IOCTL codes
#define IOCTL_DISK_BASE FILE_DEVICE_DISK

#define IOCTL_DISK_GET_DRIVE_GEOMETRY \
    CTL_CODE(IOCTL_DISK_BASE, 0x0000, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_DISK_GET_PARTITION_INFO \
    CTL_CODE(IOCTL_DISK_BASE, 0x0001, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_DISK_SET_PARTITION_INFO \
    CTL_CODE(IOCTL_DISK_BASE, 0x0002, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_DISK_GET_DRIVE_LAYOUT \
    CTL_CODE(IOCTL_DISK_BASE, 0x0003, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_DISK_SET_DRIVE_LAYOUT \
    CTL_CODE(IOCTL_DISK_BASE, 0x0004, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_DISK_VERIFY \
    CTL_CODE(IOCTL_DISK_BASE, 0x0005, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_DISK_FORMAT_TRACKS \
    CTL_CODE(IOCTL_DISK_BASE, 0x0006, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_DISK_RECALIBRATE \
    CTL_CODE(IOCTL_DISK_BASE, 0x0007, METHOD_BUFFERED, FILE_READ_ACCESS)

#define IOCTL_DISK_GET_GEOMETRY_EX \
    CTL_CODE(IOCTL_DISK_BASE, 0x0009, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_DISK_PERFORMANCE \
    CTL_CODE(IOCTL_DISK_BASE, 0x000E, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Disk geometry
typedef struct _DISK_GEOMETRY {
    LARGE_INTEGER Cylinders;
    MEDIA_TYPE MediaType;
    ULONG TracksPerCylinder;
    ULONG SectorsPerTrack;
    ULONG BytesPerSector;
} DISK_GEOMETRY, *PDISK_GEOMETRY;

// Disk geometry ex
typedef struct _DISK_GEOMETRY_EX {
    DISK_GEOMETRY Geometry;
    LARGE_INTEGER DiskSize;
    ULONG BytesPerSector;
    ULONG SectorsPerTrack;
    ULONG TracksPerCylinder;
    ULONG Cylinders;
} DISK_GEOMETRY_EX, *PDISK_GEOMETRY_EX;

#endif // _NTDDDISK_H_
'@

Set-Content -Path "$targetPath\um\ntdddisk.h" -Value $ntdddiskContent
Write-Host "[+] ntdddisk.h created" -ForegroundColor Green

# ntddser.h - Serial
Write-Host "[8/10] ntddser.h..." -ForegroundColor Cyan
$ntddserContent = @'
/* ntddser.h - Serial Driver Kit Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _NTDDSER_H_
#define _NTDDSER_H_

#include <ntddk.h>

// Serial IOCTL codes
#define IOCTL_SERIAL_BASE FILE_DEVICE_SERIAL_PORT

#define IOCTL_SERIAL_ADD_REMOVE_PORT \
    CTL_CODE(IOCTL_SERIAL_BASE, 0x0000, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_SERIAL_CLR_DTR \
    CTL_CODE(IOCTL_SERIAL_BASE, 0x0001, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_SERIAL_SET_DTR \
    CTL_CODE(IOCTL_SERIAL_BASE, 0x0002, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_SERIAL_CLR_RTS \
    CTL_CODE(IOCTL_SERIAL_BASE, 0x0003, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_SERIAL_SET_RTS \
    CTL_CODE(IOCTL_SERIAL_BASE, 0x0004, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_SERIAL_GET_STATS \
    CTL_CODE(IOCTL_SERIAL_BASE, 0x0005, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_SERIAL_SET_STATS \
    CTL_CODE(IOCTL_SERIAL_BASE, 0x0006, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_SERIAL_IS_TIMEOUTS \
    CTL_CODE(IOCTL_SERIAL_BASE, 0x0007, METHOD_BUFFERED, FILE_ANY_ACCESS)

#endif // _NTDDSER_H_
'@

Set-Content -Path "$targetPath\um\ntddser.h" -Value $ntddserContent
Write-Host "[+] ntddser.h created" -ForegroundColor Green

# ntddpar.h - Parallel
Write-Host "[9/10] ntddpar.h..." -ForegroundColor Cyan
$ntddparContent = @'
/* ntddpar.h - Parallel Driver Kit Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _NTDDPAR_H_
#define _NTDDPAR_H_

#include <ntddk.h>

// Parallel IOCTL codes
#define IOCTL_PARALLEL_BASE FILE_DEVICE_PARALLEL_PORT

#define IOCTL_PARALLEL_GET_INFO \
    CTL_CODE(IOCTL_PARALLEL_BASE, 0x0000, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_PARALLEL_SET_INFO \
    CTL_CODE(IOCTL_PARALLEL_BASE, 0x0001, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_PARALLEL_GET_STATUS \
    CTL_CODE(IOCTL_PARALLEL_BASE, 0x0002, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_PARALLEL_WAIT_ON_ADDRESS \
    CTL_CODE(IOCTL_PARALLEL_BASE, 0x0003, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_PARALLEL_PING \
    CTL_CODE(IOCTL_PARALLEL_BASE, 0x0004, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_PARALLEL_EJECT_MEDIA \
    CTL_CODE(IOCTL_PARALLEL_BASE, 0x0005, METHOD_BUFFERED, FILE_ANY_ACCESS)

#endif // _NTDDPAR_H_
'@

Set-Content -Path "$targetPath\um\ntddpar.h" -Value $ntddparContent
Write-Host "[+] ntddpar.h created" -ForegroundColor Green

# ntddcdmi.h - CDMI
Write-Host "[10/10] ntddcdmi.h..." -ForegroundColor Cyan
$ntddcdmiContent = @'
/* ntddcdmi.h - CDMI Driver Kit Header
 * Standalone version for EAC Hooker Driver
 */

#ifndef _NTDDCDMI_H_
#define _NTDDCDMI_H_

#include <ntddk.h>

// CDMI IOCTL codes
#define IOCTL_CDMI_BASE FILE_DEVICE_CDMI

#define IOCTL_CDMI_GET_INFO \
    CTL_CODE(IOCTL_CDMI_BASE, 0x0000, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_CDMI_SET_INFO \
    CTL_CODE(IOCTL_CDMI_BASE, 0x0001, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_CDMI_GET_STATUS \
    CTL_CODE(IOCTL_CDMI_BASE, 0x0002, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_CDMI_WAIT_ON_ADDRESS \
    CTL_CODE(IOCTL_CDMI_BASE, 0x0003, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_CDMI_PING \
    CTL_CODE(IOCTL_CDMI_BASE, 0x0004, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_CDMI_EJECT_MEDIA \
    CTL_CODE(IOCTL_CDMI_BASE, 0x0005, METHOD_BUFFERED, FILE_ANY_ACCESS)

#endif // _NTDDCDMI_H_
'@

Set-Content -Path "$targetPath\um\ntddcdmi.h" -Value $ntddcdmiContent
Write-Host "[+] ntddcdmi.h created" -ForegroundColor Green

# Özet
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  WDK Header Dosyaları Kuruldu" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Kurulan dosyalar:" -ForegroundColor Green
Write-Host "    $targetPath\um\ntddk.h" -ForegroundColor White
Write-Host "    $targetPath\um\ntstrsafe.h" -ForegroundColor White
Write-Host "    $targetPath\um\ntdef.h" -ForegroundColor White
Write-Host "    $targetPath\um\ntoskrnl.h" -ForegroundColor White
Write-Host "    $targetPath\um\ntddstor.h" -ForegroundColor White
Write-Host "    $targetPath\um\ntdddisk.h" -ForegroundColor White
Write-Host "    $targetPath\um\ntddser.h" -ForegroundColor White
Write-Host "    $targetPath\um\ntddpar.h" -ForegroundColor White
Write-Host "    $targetPath\um\ntddcdmi.h" -ForegroundColor White
Write-Host "    $targetPath\wdm\wdm.h" -ForegroundColor White
Write-Host ""
Write-Host "Sonraki adımlar:" -ForegroundColor Cyan
Write-Host "  1. Build-driver.ps1 ile driver'ı yeniden derleyin:" -ForegroundColor White
Write-Host "     .\build-driver.ps1" -ForegroundColor Gray
Write-Host ""
Write-Host "  2. Install-hooker.bat ile driver'ı kurun:" -ForegroundColor White
Write-Host "     .\install-hooker.bat" -ForegroundColor Gray
Write-Host ""
