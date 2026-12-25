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
#include <ntddk.h>  // Include if available, otherwise use built-in types
#endif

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