#pragma once
#include <ntddk.h>
#include <ntdef.h>
#include <wdf.h>
#include "EacDriver.h"

// WMI Spoofing Module

// WMI namespace paths
#define WMI_NAMESPACE_ROOT        L"ROOT"
#define WMI_NAMESPACE_CIMV2       L"ROOT\\CIMV2"
#define WMI_NAMESPACE_WMI         L"ROOT\\WMI"
#define WMI_NAMESPACE_HARDWARE    L"ROOT\\Hardware"
#define WMI_NAMESPACE_DRIVER      L"ROOT\\Driver"
#define WMI_NAMESPACE_EAC         L"ROOT\\EAC"

// WMI classes for HWID/TPM
#define WMI_CLASS_COMPUTERSYSTEM          L"Win32_ComputerSystem"
#define WMI_CLASS_COMPUTERSYSTEMPRODUCT   L"Win32_ComputerSystemProduct"
#define WMI_CLASS_BIOS                    L"Win32_BIOS"
#define WMI_CLASS_PROCESSOR               L"Win32_Processor"
#define WMI_CLASS_BASEBOARD               L"Win32_BaseBoard"
#define WMI_CLASS_DISKDRIVE               L"Win32_DiskDrive"
#define WMI_CLASS_LOGICALDISK             L"Win32_LogicalDisk"
#define WMI_CLASS_TPM                     L"Win32_Tpm"
#define WMI_CLASS_TPMINTERNAL             L"Win32_TpmInternal"
#define WMI_CLASS_HWID                    L"EAC_HardwareID"
#define WMI_CLASS_TPMINFO                 L"EAC_TPMInfo"

// WMI properties
#define WMI_PROPERTY_NAME                 L"Name"
#define WMI_PROPERTY_MANUFACTURER         L"Manufacturer"
#define WMI_PROPERTY_VERSION              L"Version"
#define WMI_PROPERTY_SERIALNUMBER         L"SerialNumber"
#define WMI_PROPERTY_PRODUCT              L"Product"
#define WMI_PROPERTY_SKUNUMBER            L"SkuNumber"
#define WMI_PROPERTY_SYSTEM FAMILY        L"SystemFamily"
#define WMI_PROPERTY_SYSTEM PRODUCTNAME   L"SystemProductName"
#define WMI_PROPERTY_UNIQUEID             L"UniqueId"
#define WMI_PROPERTY_PROCESSORID          L"ProcessorId"
#define WMI_PROPERTY_PNPDEVICEID          L"PnPDeviceID"
#define WMI_PROPERTY_DEVICEID             L"DeviceID"

// WMI method names
#define WMI_METHOD_SETSTATE               L"SetState"
#define WMI_METHOD_RESETPCR               L"ResetPCR"
#define WMI_METHOD_EXTENDPCR              L"ExtendPCR"
#define WMI_METHOD_GETCAPABILITIES        L"GetCapabilities"
#define WMI_METHOD_GETTPMOBJECTS          L"GetTpmObjects"

// WMI hook types
typedef enum _EAC_WMI_HOOK_TYPE {
    WmiHookQuery,
    WmiHookExecMethod,
    WmiHookSetState,
    WmiHookEnumerateInstances,
    WmiHookMax
} EAC_WMI_HOOK_TYPE, *PEAC_WMI_HOOK_TYPE;

// WMI hook structure
typedef struct _EAC_WMI_HOOK_ENTRY {
    EAC_WMI_HOOK_TYPE HookType;
    UNICODE_STRING ClassName;
    UNICODE_STRING InstancePath;
    PVOID HookFunction;
    PVOID OriginalFunction;
    PVOID Context;
    BOOLEAN IsEnabled;
    BOOLEAN IsHidden;
    ULONG HookFlags;
} EAC_WMI_HOOK_ENTRY, *PEAC_WMI_HOOK_ENTRY;

// WMI hook context
typedef struct _EAC_WMI_HOOK_CONTEXT {
    EX_SPIN_LOCK Lock;
    EAC_WMI_HOOK_ENTRY Hooks[WmiHookMax];
    ULONG HookCount;
    BOOLEAN IsInitialized;
} EAC_WMI_HOOK_CONTEXT, *PEAC_WMI_HOOK_CONTEXT;

// Function prototypes
NTSTATUS EacWmiSpoofInitialize(VOID);
NTSTATUS EacWmiSpoofEnable(ULONG HookFlags);
NTSTATUS EacWmiSpoofDisable(ULONG HookFlags);
NTSTATUS EacWmiSpoofRegister(PEAC_WMI_HOOK_ENTRY Hook);
NTSTATUS EacWmiSpoofUnregister(PEAC_WMI_HOOK_ENTRY Hook);
NTSTATUS EacWmiSpoofQuery(PUNICODE_STRING ObjectPath, PUNICODE_STRING Query, PULONG ResultCount);
NTSTATUS EacWmiSpoofExec(PUNICODE_STRING ObjectPath, PUNICODE_STRING Query, PULONG ResultCount);

// Hooked WMI functions
typedef NTSTATUS(*EAC_WMI_QUERY_HOOK)(PUNICODE_STRING ObjectPath, PUNICODE_STRING Query, PULONG ResultCount);
typedef NTSTATUS(*EAC_WMI_EXEC_HOOK)(PUNICODE_STRING ObjectPath, PUNICODE_STRING Query, PULONG ResultCount);

// WMI context extern
extern EAC_WMI_HOOK_CONTEXT g_EacWmiHookContext;

// Macros
#define EAC_WMI_ACQUIRE_LOCK() ExAcquireSpinLock(&g_EacWmiHookContext.Lock)
#define EAC_WMI_RELEASE_LOCK() ExReleaseSpinLock(&g_EacWmiHookContext.Lock)
