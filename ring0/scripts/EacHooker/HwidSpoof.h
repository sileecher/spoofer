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
