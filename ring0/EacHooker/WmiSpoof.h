/* EAC Hooker Driver - WMI Spoofing Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 * Compatible with WDK and standalone builds
 */

#ifndef _WMI_SPOOF_H_
#define _WMI_SPOOF_H_

// WDK includes (optional - will use stubs if not available)
#if defined(__WDK__)
#include <ntddk.h>
#include <ntstrsafe.h>
#else
// Standalone mode - minimal WDK stubs
// ntddk.h will be included via EacDriver.h which provides stubs

// LARGE_INTEGER for random seed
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