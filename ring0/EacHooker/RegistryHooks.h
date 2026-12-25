#pragma once
#include <ntddk.h>
#include <ntdef.h>
#include <wdf.h>
#include "EacDriver.h"

// Registry Hooks Module

// Registry hook types
typedef enum _EAC_REGISTRY_HOOK_TYPE {
    RegistryHookCreateKey,
    RegistryHookSetValue,
    RegistryHookQueryKey,
    RegistryHookEnumerateKey,
    RegistryHookEnumerateValueKey,
    RegistryHookDeleteKey,
    RegistryHookDeleteValueKey,
    RegistryHookMax
} EAC_REGISTRY_HOOK_TYPE, *PEAC_REGISTRY_HOOK_TYPE;

// Registry hook flags
#define EAC_REGISTRY_HOOK_FLAG_HWID       0x00000001
#define EAC_REGISTRY_HOOK_FLAG_TPM        0x00000002
#define EAC_REGISTRY_HOOK_FLAG_PROCESSOR  0x00000004
#define EAC_REGISTRY_HOOK_FLAG_DISK       0x00000008
#define EAC_REGISTRY_HOOK_FLAG_BIOS       0x00000010
#define EAC_REGISTRY_HOOK_FLAG_ALL        0x000000FF

// Registry hook structure
typedef struct _EAC_REGISTRY_HOOK_ENTRY {
    EAC_REGISTRY_HOOK_TYPE HookType;
    UNICODE_STRING KeyPath;
    UNICODE_STRING ValueName;
    PVOID HookFunction;
    PVOID OriginalFunction;
    PVOID Context;
    BOOLEAN IsEnabled;
    BOOLEAN IsHidden;
    ULONG HookFlags;
} EAC_REGISTRY_HOOK_ENTRY, *PEAC_REGISTRY_HOOK_ENTRY;

// Registry hook context
typedef struct _EAC_REGISTRY_HOOK_CONTEXT {
    EX_SPIN_LOCK Lock;
    EAC_REGISTRY_HOOK_ENTRY Hooks[RegistryHookMax];
    ULONG HookCount;
    BOOLEAN IsInitialized;
} EAC_REGISTRY_HOOK_CONTEXT, *PEAC_REGISTRY_HOOK_CONTEXT;

// Function prototypes
NTSTATUS EacRegistryHooksInitialize(VOID);
NTSTATUS EacRegistryHooksEnable(ULONG HookFlags);
NTSTATUS EacRegistryHooksDisable(ULONG HookFlags);
NTSTATUS EacRegistryHooksRegister(PEAC_REGISTRY_HOOK_ENTRY Hook);
NTSTATUS EacRegistryHooksUnregister(PEAC_REGISTRY_HOOK_ENTRY Hook);
NTSTATUS EacRegistryHooksHookCreateKey(PUNICODE_STRING KeyName, ACCESS_MASK DesiredAccess, PHANDLE Handle);
NTSTATUS EacRegistryHooksHookSetValue(HANDLE Handle, PUNICODE_STRING ValueName, PUNICODE_STRING ValueData);
NTSTATUS EacRegistryHooksHookQueryKey(HANDLE Handle, KEY_INFORMATION_CLASS Class, PVOID Buffer, PULONG BufferSize);

// Hooked registry functions
typedef NTSTATUS(*EAC_REGISTRY_CREATE_KEY_HOOK)(PUNICODE_STRING KeyName, ACCESS_MASK DesiredAccess, PHANDLE Handle);
typedef NTSTATUS(*EAC_REGISTRY_SET_VALUE_HOOK)(HANDLE Handle, PUNICODE_STRING ValueName, PUNICODE_STRING ValueData);
typedef NTSTATUS(*EAC_REGISTRY_QUERY_KEY_HOOK)(HANDLE Handle, KEY_INFORMATION_CLASS Class, PVOID Buffer, PULONG BufferSize);

// Registry path patterns for HWID
extern const UNICODE_STRING g_EacHwidRegistryPaths[];

// Registry value patterns for HWID
extern const UNICODE_STRING g_EacHwidValueNames[];

// Hook function prototypes
NTSTATUS EacRegistryHookCreateKeyDefault(PUNICODE_STRING KeyName, ACCESS_MASK DesiredAccess, PHANDLE Handle);
NTSTATUS EacRegistryHookSetValueDefault(HANDLE Handle, PUNICODE_STRING ValueName, PUNICODE_STRING ValueData);
NTSTATUS EacRegistryHookQueryKeyDefault(HANDLE Handle, KEY_INFORMATION_CLASS Class, PVOID Buffer, PULONG BufferSize);

// Registry context extern
extern EAC_REGISTRY_HOOK_CONTEXT g_EacRegistryHookContext;

// Macros
#define EAC_REGISTRY_ACQUIRE_LOCK() ExAcquireSpinLock(&g_EacRegistryHookContext.Lock)
#define EAC_REGISTRY_RELEASE_LOCK() ExReleaseSpinLock(&g_EacRegistryHookContext.Lock)
