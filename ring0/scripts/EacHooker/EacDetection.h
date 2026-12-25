/* EAC Hooker Driver - EAC Detection Evasion Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 */

#ifndef _EAC_DETECTION_H_
#define _EAC_DETECTION_H_

#include <ntddk.h>
#include <ntstrsafe.h>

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
