/* EAC Hooker Driver - Registry Hooks Header
 * Easy Anti-Cheat HWID/TPM Bypass Driver
 * Compatible with WDK and standalone builds
 */

#ifndef _REGISTRY_HOOKS_H_
#define _REGISTRY_HOOKS_H_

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

// Registry hooks context structure
typedef struct _REGISTRY_HOOKS_CONTEXT {
    BOOLEAN EnableHwidHooks;
    BOOLEAN EnableTpmHooks;
    BOOLEAN EnableEacHooks;
    ULONG HookFlags;
} REGISTRY_HOOKS_CONTEXT, *PREGISTRY_HOOKS_CONTEXT;

// Function prototypes
NTSTATUS RegistryHooksInitialize(VOID);
VOID RegistryHooksCleanup(VOID);
NTSTATUS RegistryHooksInitHooks(VOID);
VOID RegistryHooksCleanupHooks(VOID);
NTSTATUS RegistryHooksHookHwidKey(VOID);
NTSTATUS RegistryHooksHookTpmKey(VOID);
NTSTATUS RegistryHooksHookEacKey(VOID);
VOID RegistryHooksApplyHwidHooks(HANDLE hKey);
VOID RegistryHooksApplyTpmHooks(HANDLE hKey);
VOID RegistryHooksApplyEacHooks(HANDLE hKey);

// Global context
extern REGISTRY_HOOKS_CONTEXT RegistryHooksContext;

#endif // _REGISTRY_HOOKS_H_