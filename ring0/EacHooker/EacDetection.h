#pragma once
#include <ntddk.h>
#include <ntdef.h>
#include <wdf.h>
#include "EacDriver.h"

// EAC Detection Evasion Module

// EAC Detection Methods
typedef enum _EAC_DETECTION_TYPE {
    EacDetectionRegistry,
    EacDetectionWmi,
    EacDetectionTpm,
    EacDetectionDriver,
    EacDetectionFile,
    EacDetectionProcess,
    EacDetectionService,
    EacDetectionSignature,
    EacDetectionMax
} EAC_DETECTION_TYPE, *PEAC_DETECTION_TYPE;

// EAC Detection Results
typedef struct _EAC_DETECTION_RESULT {
    EAC_DETECTION_TYPE DetectionType;
    BOOLEAN IsDetected;
    BOOLEAN IsBypassed;
    ULONG DetectionScore;
    WCHAR DetectionName[64];
    WCHAR DetectionDetails[256];
    ULONGLONG Timestamp;
} EAC_DETECTION_RESULT, *PEAC_DETECTION_RESULT;

// EAC Detection Configuration
typedef struct _EAC_DETECTION_CONFIG {
    BOOLEAN EnableRegistryDetection;
    BOOLEAN EnableWmiDetection;
    BOOLEAN EnableTpmDetection;
    BOOLEAN EnableDriverDetection;
    BOOLEAN EnableFileDetection;
    BOOLEAN EnableProcessDetection;
    BOOLEAN EnableServiceDetection;
    BOOLEAN EnableSignatureDetection;
    ULONG DetectionThreshold;
    ULONG BypassDelayMs;
} EAC_DETECTION_CONFIG, *PEAC_DETECTION_CONFIG;

// Detection bypass flags
#define EAC_DETECTION_BYPASS_REGISTRY       0x00000001
#define EAC_DETECTION_BYPASS_WMI            0x00000002
#define EAC_DETECTION_BYPASS_TPM            0x00000004
#define EAC_DETECTION_BYPASS_DRIVER         0x00000008
#define EAC_DETECTION_BYPASS_FILE           0x00000010
#define EAC_DETECTION_BYPASS_PROCESS        0x00000020
#define EAC_DETECTION_BYPASS_SERVICE        0x00000040
#define EAC_DETECTION_BYPASS_SIGNATURE      0x00000080
#define EAC_DETECTION_BYPASS_ALL            0x000000FF

// Detection evasion techniques
typedef struct _EAC_DETECTION_EVASION {
    EAC_DETECTION_TYPE DetectionType;
    ULONG EvasionTechnique;
    PVOID HookFunction;
    PVOID OriginalFunction;
    BOOLEAN IsEnabled;
} EAC_DETECTION_EVASION, *PEAC_DETECTION_EVASION;

// Function prototypes
NTSTATUS EacDetectionInitialize(VOID);
NTSTATUS EacDetectionEnable(EAC_DETECTION_TYPE DetectionType);
NTSTATUS EacDetectionDisable(EAC_DETECTION_TYPE DetectionType);
NTSTATUS EacDetectionBypass(EAC_DETECTION_TYPE DetectionType);
NTSTATUS EacDetectionGetResults(PEAC_DETECTION_RESULT Results, PULONG ResultCount);
NTSTATUS EacDetectionConfigure(PEAC_DETECTION_CONFIG Config);
NTSTATUS EacDetectionRegisterEvasion(PEAC_DETECTION_EVASION Evasion);
NTSTATUS EacDetectionUnregisterEvasion(PEAC_DETECTION_EVASION Evasion);

// Registry detection evasion
NTSTATUS EacDetectionEvasionRegistryCreateKey(PUNICODE_STRING KeyName, ACCESS_MASK DesiredAccess, PHANDLE Handle);
NTSTATUS EacDetectionEvasionRegistrySetValue(PHANDLE Handle, PUNICODE_STRING ValueName, PUNICODE_STRING ValueData);
NTSTATUS EacDetectionEvasionRegistryQueryKey(PHANDLE Handle, KEY_INFORMATION_CLASS Class, PVOID Buffer, PULONG BufferSize);

// WMI detection evasion
NTSTATUS EacDetectionEvasionWmiQuery(PUNICODE_STRING ObjectPath, PUNICODE_STRING Query, PULONG ResultCount);
NTSTATUS EacDetectionEvasionWmiExec(PUNICODE_STRING ObjectPath, PUNICODE_STRING Query, PULONG ResultCount);

// TPM detection evasion
NTSTATUS EacDetectionEvasionTpmRead(PULONG Offset, PULONG Value);
NTSTATUS EacDetectionEvasionTpmWrite(ULONG Offset, ULONG Value);
NTSTATUS EacDetectionEvasionTpmCommand(PVOID Command, ULONG CommandSize, PVOID Response, PULONG ResponseSize);

// Driver detection evasion
NTSTATUS EacDetectionEvasionDriverIoctl(HANDLE Handle, ULONG IoctlCode, PVOID Input, ULONG InputSize, PVOID Output, ULONG OutputSize);

// File detection evasion
NTSTATUS EacDetectionEvasionFileCreate(PUNICODE_STRING FileName, ACCESS_MASK DesiredAccess, PHANDLE Handle);
NTSTATUS EacDetectionEvasionFileQuery(PHANDLE Handle, FSINFOCLASS InfoClass, PVOID Buffer, PULONG BufferSize);
NTSTATUS EacDetectionEvasionFileDelete(PUNICODE_STRING FileName);

// Process detection evasion
NTSTATUS EacDetectionEvasionProcessQuery(HANDLE ProcessHandle, PROCESSINFOCLASS InfoClass, PVOID Buffer, PULONG BufferSize);
NTSTATUS EacDetectionEvasionProcessIntegrity(HANDLE ProcessHandle, PSID* IntegritySid);
NTSTATUS EacDetectionEvasionProcessSignature(HANDLE ProcessHandle, PVOID* SignatureInfo);

// Service detection evasion
NTSTATUS EacDetectionEvasionServiceQuery(SC_HANDLE ServiceHandle, SERVICE_INFO_CLASS InfoClass, PVOID Buffer, PULONG BufferSize);
NTSTATUS EacDetectionEvasionServiceControl(SC_HANDLE ServiceHandle, DWORD Control, LPSERVICE_STATUS ServiceStatus);

// Signature detection evasion
NTSTATUS EacDetectionEvasionSignatureVerify(PVOID ImageBase, ULONG ImageSize, PVOID SignatureInfo);
NTSTATUS EacDetectionEvasionSignatureAuth(PVOID ImageBase, ULONG ImageSize, PVOID AuthInfo);

// Detection result helpers
BOOLEAN EacDetectionIsBypassed(EAC_DETECTION_TYPE DetectionType);
VOID EacDetectionMarkBypassed(EAC_DETECTION_TYPE DetectionType);
VOID EacDetectionMarkDetected(EAC_DETECTION_TYPE DetectionType);

// Detection configuration extern
extern EAC_DETECTION_CONFIG g_EacDetectionConfig;

// Detection results extern
extern EAC_DETECTION_RESULT g_EacDetectionResults[EacDetectionMax];

// Detection evasions extern
extern EAC_DETECTION_EVASION g_EacDetectionEvasions[];

// Detection context
typedef struct _EAC_DETECTION_CONTEXT {
    EAC_DETECTION_CONFIG Config;
    EAC_DETECTION_RESULT Results[EacDetectionMax];
    EAC_DETECTION_EVASION Evasions[EacDetectionMax];
    ULONG EvationCount;
    EX_SPIN_LOCK Lock;
    BOOLEAN IsInitialized;
} EAC_DETECTION_CONTEXT, *PEAC_DETECTION_CONTEXT;

// Detection context extern
extern EAC_DETECTION_CONTEXT g_EacDetectionContext;
