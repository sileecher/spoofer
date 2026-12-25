/* EAC Hooker Driver - TPM Spoofing Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 * Compatible with WDK and standalone builds
 */

#ifndef _TPM_SPOOF_H_
#define _TPM_SPOOF_H_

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

// TPM constants
#define TPM_ID_LENGTH 40
#define TPM_MAX_DATA_SIZE 256

// TPM context structure
typedef struct _TPM_CONTEXT {
    BOOLEAN IsAvailable;
    UNICODE_STRING TpmData;
    UNICODE_STRING NewTpmId;
    ULONG RandomSeed;
    UCHAR TpmVersion;
    UCHAR TpmFamily;
} TPM_CONTEXT, *PTPM_CONTEXT;

// Function prototypes
NTSTATUS TpmInitializeSpoofing(VOID);
VOID TpmCleanupSpoofing(VOID);
NTSTATUS TpmCheckAvailability(VOID);
NTSTATUS TpmLoadCurrentData(VOID);
NTSTATUS TpmGenerateNewId(VOID);
WCHAR TpmGenerateRandomChar(VOID);

// Global context
extern TPM_CONTEXT TpmContext;

#endif // _TPM_SPOOF_H_