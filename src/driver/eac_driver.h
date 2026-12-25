#pragma once
#include <windows.h>
#include <stdint.h>

// EAC Hooker Driver - Ring3 ile Ring0 arası iletişim

namespace eac::driver {

// Ioctl kodları
constexpr DWORD FILE_DEVICE_EAC = 0x8000;

constexpr DWORD IOCTL_EAC_SPOOF_HWID = CTL_CODE(FILE_DEVICE_EAC, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS);
constexpr DWORD IOCTL_EAC_RESTORE_HWID = CTL_CODE(FILE_DEVICE_EAC, 0x801, METHOD_BUFFERED, FILE_ANY_ACCESS);
constexpr DWORD IOCTL_EAC_SPOOF_TPM = CTL_CODE(FILE_DEVICE_EAC, 0x802, METHOD_BUFFERED, FILE_ANY_ACCESS);
constexpr DWORD IOCTL_EAC_RESTORE_TPM = CTL_CODE(FILE_DEVICE_EAC, 0x803, METHOD_BUFFERED, FILE_ANY_ACCESS);
constexpr DWORD IOCTL_EAC_GET_STATUS = CTL_CODE(FILE_DEVICE_EAC, 0x804, METHOD_BUFFERED, FILE_ANY_ACCESS);
constexpr DWORD IOCTL_EAC_LOAD_PROFILE = CTL_CODE(FILE_DEVICE_EAC, 0x805, METHOD_BUFFERED, FILE_ANY_ACCESS);
constexpr DWORD IOCTL_EAC_SAVE_PROFILE = CTL_CODE(FILE_DEVICE_EAC, 0x806, METHOD_BUFFERED, FILE_ANY_ACCESS);
constexpr DWORD IOCTL_EAC_BYPASS_DETECTION = CTL_CODE(FILE_DEVICE_EAC, 0x807, METHOD_BUFFERED, FILE_ANY_ACCESS);
constexpr DWORD IOCTL_EAC_INJECT_PROCESS = CTL_CODE(FILE_DEVICE_EAC, 0x808, METHOD_BUFFERED, FILE_ANY_ACCESS);
constexpr DWORD IOCTL_EAC_HOOK_REGISTRY = CTL_CODE(FILE_DEVICE_EAC, 0x809, METHOD_BUFFERED, FILE_ANY_ACCESS);

// HWID spoof verisi
struct HwidSpoofInput {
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
    DWORD IsStealthMode;
    DWORD IsEnterprise;
};

// TPM spoof verisi
struct TpmSpoofInput {
    DWORD ManufacturerId;
    DWORD FirmwareVersion;
    DWORD SpecVersion;
    DWORD InterfaceType;
    DWORD InterfaceVersion;
    DWORD IsEnabled;
    DWORD IsActivated;
    DWORD IsOwned;
    WCHAR ManufacturerString[64];
    WCHAR FirmwareString[64];
};

// Bypass durumu
struct BypassStatus {
    DWORD HwidBypassActive;
    DWORD TpmBypassActive;
    DWORD DriverLoaded;
    DWORD ServicesRunning;
    DWORD DetectionMethods; // Bitmask
    WCHAR LastError[256];
    ULONGLONG Timestamp;
};

// Profil bilgisi
struct ProfileInfo {
    WCHAR Name[64];
    WCHAR Path[260];
    DWORD Type; // 0=HWID, 1=TPM, 2=Combined
};

// Driver handle wrapper
class DriverHandle {
public:
    DriverHandle() : handle_(INVALID_HANDLE_VALUE) {}
    
    ~DriverHandle() {
        close();
    }
    
    bool open(std::wstring_view deviceName = L"\\\\.\\EacHooker") {
        close();
        handle_ = CreateFileW(deviceName.data(),
            GENERIC_READ | GENERIC_WRITE,
            0,
            nullptr,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            nullptr);
        return handle_ != INVALID_HANDLE_VALUE;
    }
    
    void close() {
        if (handle_ != INVALID_HANDLE_VALUE) {
            CloseHandle(handle_);
            handle_ = INVALID_HANDLE_VALUE;
        }
    }
    
    bool isValid() const {
        return handle_ != INVALID_HANDLE_VALUE;
    }
    
    operator HANDLE() const { return handle_; }
    
    // Ioctl gönderimi
    bool ioctl(DWORD ioctlCode, LPVOID input, DWORD inputSize,
               LPVOID output, DWORD outputSize, LPDWORD bytesReturned = nullptr) const {
        return DeviceIoControl(handle_, ioctlCode, input, inputSize,
            output, outputSize, bytesReturned, nullptr);
    }

private:
    HANDLE handle_;
};

// Helper fonksiyonlar
inline bool sendHwidSpoof(DriverHandle& driver, const HwidSpoofInput& input) {
    return driver.ioctl(IOCTL_EAC_SPOOF_HWID, const_cast<LPVOID>(&input), sizeof(input), nullptr, 0);
}

inline bool sendHwidRestore(DriverHandle& driver) {
    return driver.ioctl(IOCTL_EAC_RESTORE_HWID, nullptr, 0, nullptr, 0);
}

inline bool sendTpmSpoof(DriverHandle& driver, const TpmSpoofInput& input) {
    return driver.ioctl(IOCTL_EAC_SPOOF_TPM, const_cast<LPVOID>(&input), sizeof(input), nullptr, 0);
}

inline bool sendTpmRestore(DriverHandle& driver) {
    return driver.ioctl(IOCTL_EAC_RESTORE_TPM, nullptr, 0, nullptr, 0);
}

inline bool sendGetStatus(DriverHandle& driver, BypassStatus& status) {
    DWORD bytesReturned = 0;
    return driver.ioctl(IOCTL_EAC_GET_STATUS, nullptr, 0,
        &status, sizeof(status), &bytesReturned);
}

inline bool sendLoadProfile(DriverHandle& driver, const ProfileInfo& profile) {
    return driver.ioctl(IOCTL_EAC_LOAD_PROFILE, const_cast<LPVOID>(&profile), sizeof(profile), nullptr, 0);
}

inline bool sendSaveProfile(DriverHandle& driver, const ProfileInfo& profile) {
    return driver.ioctl(IOCTL_EAC_SAVE_PROFILE, const_cast<LPVOID>(&profile), sizeof(profile), nullptr, 0);
}

inline bool sendBypassDetection(DriverHandle& driver, DWORD detectionMethod) {
    return driver.ioctl(IOCTL_EAC_BYPASS_DETECTION, const_cast<LPVOID>(&detectionMethod), sizeof(detectionMethod), nullptr, 0);
}

inline bool sendInjectProcess(DriverHandle& driver, DWORD processId) {
    return driver.ioctl(IOCTL_EAC_INJECT_PROCESS, const_cast<LPVOID>(&processId), sizeof(processId), nullptr, 0);
}

inline bool sendHookRegistry(DriverHandle& driver, DWORD hookFlags) {
    return driver.ioctl(IOCTL_EAC_HOOK_REGISTRY, const_cast<LPVOID>(&hookFlags), sizeof(hookFlags), nullptr, 0);
}

} // namespace eac::driver
