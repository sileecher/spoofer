/* EAC Hooker Driver - HWID Spoofing Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 * Compatible with WDK and standalone builds
 */

#ifndef _HWID_SPOOF_H_
#define _HWID_SPOOF_H_

// WDK includes (optional - will use stubs if not available)
#if defined(__WDK__)
#include <ntddk.h>
#include <ntstrsafe.h>
#else
// Standalone mode - minimal WDK stubs
// ntddk.h will be included via EacDriver.h which provides stubs

// LARGE_INTEGER for performance counter
#ifndef LARGE_INTEGER
typedef union _LARGE_INTEGER {
    struct {
        ULONG LowPart;
        LONG HighPart;
    };
    struct {
        ULONG LowPart;
        LONG HighPart;
    } u;
    LONGLONG QuadPart;
} LARGE_INTEGER, *PLARGE_INTEGER;
#endif

#ifndef ULARGE_INTEGER
typedef union _ULARGE_INTEGER {
    struct {
        ULONG LowPart;
        ULONG HighPart;
    };
    struct {
        ULONG LowPart;
        ULONG HighPart;
    } u;
    ULONGLONG QuadPart;
} ULARGE_INTEGER, *PULARGE_INTEGER;
#endif
#endif

// Basic includes for standalone mode
#if !defined(__WDK__) && !defined(_EAC_DRIVER_H_)
// If EacDriver.h hasn't been included yet, include minimal stubs
#ifndef NTSTATUS
typedef LONG NTSTATUS;
#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
#define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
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

#ifndef PDRIVER_INITIALIZE
typedef NTSTATUS (NTAPI* PDRIVER_INITIALIZE)(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath);
#endif

#ifndef NTAPI
#define NTAPI __stdcall
#endif

#ifndef NULL
#define NULL ((PVOID)0)
#endif

#ifndef BOOLEAN
typedef UCHAR BOOLEAN;
#define TRUE 1
#define FALSE 0
#endif

#ifndef RtlZeroMemory
#define RtlZeroMemory(p, s) memset((p), 0, (s))
#endif

#ifndef DbgPrint
#define DbgPrint(fmt, ...) printf(fmt, ##__VA_ARGS__)
#endif
#endif // !__WDK__ && !defined(_EAC_DRIVER_H_)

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