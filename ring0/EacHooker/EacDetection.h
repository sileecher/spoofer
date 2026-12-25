/* EAC Hooker Driver - EAC Detection Evasion Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 * Compatible with WDK and standalone builds
 */

#ifndef _EAC_DETECTION_H_
#define _EAC_DETECTION_H_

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

// EAC detection context structure
typedef struct _EAC_DETECTION_CONTEXT {
    BOOLEAN EnableHwidEvasion;
    BOOLEAN EnableTpmEvasion;
    BOOLEAN EnableProcessEvasion;
    BOOLEAN EnableRegistryEvasion;
    BOOLEAN IsEacRunning;
    ULONG EvasionFlags;
} EAC_DETECTION_CONTEXT, *PEAC_DETECTION_CONTEXT;

// Function prototypes
NTSTATUS EacDetectionInitialize(VOID);
VOID EacDetectionCleanup(VOID);
NTSTATUS EacDetectionInitEvasionTechniques(VOID);
VOID EacDetectionCleanupEvasionTechniques(VOID);
BOOLEAN EacDetectionIsEacRunning(VOID);
BOOLEAN EacDetectionCheckProcess(PCUNICODE_STRING ProcessName);
NTSTATUS EacDetectionApplyEvasion(VOID);
NTSTATUS EacDetectionApplyHwidEvasion(VOID);
NTSTATUS EacDetectionApplyTpmEvasion(VOID);
NTSTATUS EacDetectionApplyProcessEvasion(VOID);
NTSTATUS EacDetectionApplyRegistryEvasion(VOID);

// Global context
extern EAC_DETECTION_CONTEXT EacDetectionContext;

#endif // _EAC_DETECTION_H_