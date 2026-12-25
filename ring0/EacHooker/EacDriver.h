#pragma once
#include <ntddk.h>
#include <ntdef.h>
#include <ntddser.h>
#include <wdf.h>

// EAC Hooker Ring0 Driver

typedef struct _EAC_DRIVER_CONTEXT {
    PDEVICE_OBJECT DeviceObject;
    UNICODE_STRING DeviceName;
    UNICODE_STRING SymlinkName;
    EX_SPIN_LOCK SpinLock;
    BOOLEAN IsStealthMode;
    BOOLEAN IsEnterprise;
    ULONG DetectionMethods;
    LARGE_INTEGER LastTimestamp;
} EAC_DRIVER_CONTEXT, *PEAC_DRIVER_CONTEXT;

// Ioctl kodları
#define FILE_DEVICE_EAC 0x8000

#define IOCTL_EAC_SPOOF_HWID    CTL_CODE(FILE_DEVICE_EAC, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_RESTORE_HWID  CTL_CODE(FILE_DEVICE_EAC, 0x801, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_SPOOF_TPM     CTL_CODE(FILE_DEVICE_EAC, 0x802, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_RESTORE_TPM   CTL_CODE(FILE_DEVICE_EAC, 0x803, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_GET_STATUS    CTL_CODE(FILE_DEVICE_EAC, 0x804, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_LOAD_PROFILE  CTL_CODE(FILE_DEVICE_EAC, 0x805, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_SAVE_PROFILE  CTL_CODE(FILE_DEVICE_EAC, 0x806, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_BYPASS_DETECTION CTL_CODE(FILE_DEVICE_EAC, 0x807, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_INJECT_PROCESS CTL_CODE(FILE_DEVICE_EAC, 0x808, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_EAC_HOOK_REGISTRY  CTL_CODE(FILE_DEVICE_EAC, 0x809, METHOD_BUFFERED, FILE_ANY_ACCESS)

// HWID Spoof Input
typedef struct _EAC_HWID_SPOOF_INPUT {
    WCHAR MachineGuid[64];
    WCHAR ProductId[64];
    WCHAR ComputerName[64];
    WCHAR BoardSerial[64];
    WCHAR BiosSerial[64];
    WCHAR Uuid[64];
    WCHAR CpuId[64];
    WCHAR DiskSerial[64];
    WCHAR VolumeSerial[32];
    WCHAR MacAddress[32];
    ULONG IsStealthMode;
    ULONG IsEnterprise;
} EAC_HWID_SPOOF_INPUT, *PEAC_HWID_SPOOF_INPUT;

// TPM Spoof Input
typedef struct _EAC_TPM_SPOOF_INPUT {
    ULONG ManufacturerId;
    ULONG FirmwareVersion;
    ULONG SpecVersion;
    ULONG InterfaceType;
    ULONG InterfaceVersion;
    ULONG IsEnabled;
    ULONG IsActivated;
    ULONG IsOwned;
    WCHAR ManufacturerString[64];
    WCHAR FirmwareString[64];
} EAC_TPM_SPOOF_INPUT, *PEAC_TPM_SPOOF_INPUT;

// Bypass Status
typedef struct _EAC_BYPASS_STATUS {
    ULONG HwidBypassActive;
    ULONG TpmBypassActive;
    ULONG DriverLoaded;
    ULONG ServicesRunning;
    ULONG DetectionMethods;
    WCHAR LastError[256];
    ULONGLONG Timestamp;
} EAC_BYPASS_STATUS, *PEAC_BYPASS_STATUS;

// Profile Info
typedef struct _EAC_PROFILE_INFO {
    WCHAR Name[64];
    WCHAR Path[260];
    ULONG Type;
} EAC_PROFILE_INFO, *PEAC_PROFILE_INFO;

// Driver entry points
DRIVER_INITIALIZE DriverEntry;
DRIVER_UNLOAD DriverUnload;

// Dispatch routines
DRIVER_DISPATCH DispatchCreate;
DRIVER_DISPATCH DispatchCleanup;
DRIVER_DISPATCH DispatchClose;
DRIVER_DISPATCH DispatchIoctl;

// Helper functions
NTSTATUS EacInitializeContext(PEAC_DRIVER_CONTEXT Context);
NTSTATUS EacSpoofHwid(PEAC_DRIVER_CONTEXT Context, PEAC_HWID_SPOOF_INPUT Input);
NTSTATUS EacRestoreHwid(PEAC_DRIVER_CONTEXT Context);
NTSTATUS EacSpoofTpm(PEAC_DRIVER_CONTEXT Context, PEAC_TPM_SPOOF_INPUT Input);
NTSTATUS EacRestoreTpm(PEAC_DRIVER_CONTEXT Context);
NTSTATUS EacGetStatus(PEAC_DRIVER_CONTEXT Context, PEAC_BYPASS_STATUS Output);
NTSTATUS EacLoadProfile(PEAC_DRIVER_CONTEXT Context, PEAC_PROFILE_INFO Input);
NTSTATUS EacSaveProfile(PEAC_DRIVER_CONTEXT Context, PEAC_PROFILE_INFO Input);
NTSTATUS EacBypassDetection(PEAC_DRIVER_CONTEXT Context, ULONG DetectionMethod);
NTSTATUS EacInjectProcess(PEAC_DRIVER_CONTEXT Context, ULONG ProcessId);
NTSTATUS EacHookRegistry(PEAC_DRIVER_CONTEXT Context, ULONG HookFlags);

// Registry hooking
typedef struct _EAC_REGISTRY_HOOK {
    UNICODE_STRING KeyPath;
    UNICODE_STRING ValueName;
    PVOID HookFunction;
    PVOID OriginalFunction;
    BOOLEAN IsWriteHook;
    BOOLEAN IsReadHook;
} EAC_REGISTRY_HOOK, *PEAC_REGISTRY_HOOK;

// Process injection
typedef struct _EAC_PROCESS_INJECTION {
    ULONG ProcessId;
    ULONG InjectionFlags;
    UNICODE_STRING ModulePath;
} EAC_PROCESS_INJECTION, *PEAC_PROCESS_INJECTION;

// Detection methods
#define EAC_DETECTION_REGISTRY    0x00000001
#define EAC_DETECTION_WMI         0x00000002
#define EAC_DETECTION_TPM         0x00000004
#define EAC_DETECTION_DRIVER      0x00000008
#define EAC_DETECTION_FILE        0x00000010
#define EAC_DETECTION_PROCESS     0x00000020
#define EAC_DETECTION_SERVICE     0x00000040
#define EAC_DETECTION_SIGNATURE   0x00000080

// Driver context extern
extern EAC_DRIVER_CONTEXT g_EacDriverContext;

// Macros
#define EAC_TRACE(Level, Format, ...) \
    DbgPrintEx(DPFLTR_IHVDRIVER_ID, Level, "[EACHooker] " Format "\n", ##__VA_ARGS__)

#define EAC_ACQUIRE_LOCK(Context) ExAcquireSpinLock(&((Context)->SpinLock))
#define EAC_RELEASE_LOCK(Context) ExReleaseSpinLock(&((Context)->SpinLock))
