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
#include <ntddk.h>  // Include if available, otherwise use built-in types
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