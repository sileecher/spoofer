#pragma once
#include <windows.h>
#include <string>
#include <string_view>
#include <optional>
#include <functional>

namespace eac {

// EAC HWID sahteleme yapıları
struct HwidProfile {
    std::wstring machineGuid;
    std::wstring productId;
    std::wstring computerName;
    std::wstring boardSerial;
    std::wstring biosSerial;
    std::wstring uuid;
    std::wstring cpuId;
    std::wstring diskSerial;
    std::optional<std::wstring> volumeSerial;
    std::optional<std::wstring> macAddress;
    std::optional<std::wstring> tpmManufacturer;
    std::optional<std::wstring> tpmFirmware;
    bool isStealthMode = false;
    bool isEnterprise = false;
};

// TPM sahteleme yapıları
struct TpmProfile {
    std::uint32_t manufacturerId = 0x49544D50; // 'ITM' - Intel TPM
    std::uint32_t firmwareVersion = 0x00080000;
    std::uint32_t specVersion = 0x01030000;
    std::uint32_t interfaceType = 2; // MMIO
    std::uint32_t interfaceVersion = 2;
    bool isEnabled = true;
    bool isActivated = true;
    bool isOwned = true;
    std::wstring manufacturerString;
    std::wstring firmwareString;
};

// EAC tespit yöntemleri
enum class DetectionMethod {
    Registry,        // Registry HWID'leri
    Wmi,             // WMI sorguları
    Tpm,             // TPM bilgileri
    Driver,          // Driver Ioctl'leri
    File,            // Dosya imzaları
    Process,         // Process integrity
    Service,         // Service durumu
    Signature,       // Imza doğrulama
};

// EAC bypass durumu
struct BypassStatus {
    bool hwidBypassActive = false;
    bool tpmBypassActive = false;
    bool driverLoaded = false;
    bool servicesRunning = false;
    std::vector<DetectionMethod> activeMethods;
    std::wstring lastError;
    std::uint64_t timestamp = 0;
};

// HWID okuma fonksiyonları
struct HwidReader {
    static std::wstring getMachineGuid();
    static std::wstring getProductId();
    static std::wstring getComputerName();
    static std::wstring getBoardSerial();
    static std::wstring getBiosSerial();
    static std::wstring getUuid();
    static std::wstring getCpuId();
    static std::wstring getDiskSerial();
    static std::optional<std::wstring> getVolumeSerial(std::wstring_view drive);
    static std::optional<std::wstring> getMacAddress(std::wstring_view guid);
};

// HWID yazma fonksiyonları
struct HwidWriter {
    static bool setMachineGuid(std::wstring_view guid);
    static bool setProductId(std::wstring_view productId);
    static bool setComputerName(std::wstring_view name);
    static bool setBoardSerial(std::wstring_view serial);
    static bool setBiosSerial(std::wstring_view serial);
    static bool setUuid(std::wstring_view uuid);
    static bool setCpuId(std::wstring_view cpuId);
    static bool setDiskSerial(std::wstring_view serial);
    static bool setVolumeSerial(std::wstring_view drive, std::wstring_view serial);
    static bool setMacAddress(std::wstring_view guid, std::wstring_view mac);
};

// TPM okuma fonksiyonları
struct TpmReader {
    static std::optional<TpmProfile> getTpmProfile();
    static std::uint32_t getTpmVersion();
    static bool isTpmEnabled();
    static bool isTpmActivated();
    static bool isTpmOwned();
};

// TPM yazma fonksiyonları
struct TpmWriter {
    static bool setTpmProfile(const TpmProfile& profile);
    static bool setTpmManufacturer(std::uint32_t id);
    static bool setTpmFirmware(std::uint32_t version);
};

// EAC bypass yöneticisi
class EacBypassManager {
public:
    EacBypassManager();
    ~EacBypassManager();

    // Sistem durumunu oku
    BypassStatus getStatus() const;

    // HWID sahteleme
    bool spoofHwid(const HwidProfile& profile);
    bool restoreOriginalHwid();

    // TPM sahteleme
    bool spoofTpm(const TpmProfile& profile);
    bool restoreOriginalTpm();

    // EAC tespitini atla
    bool bypassDetection(DetectionMethod method);

    // Driver ile iletişim
    bool loadDriver();
    bool unloadDriver();
    bool sendIoctl(DWORD ioctlCode, LPVOID input, DWORD inputSize, LPVOID output, DWORD outputSize);

    // Profil yönetimi
    bool loadProfile(std::wstring_view path);
    bool saveProfile(std::wstring_view path) const;
    std::vector<std::wstring> listProfiles() const;

private:
    bool driverHandle_;
    HwidProfile originalHwid_;
    TpmProfile originalTpm_;
    BypassStatus status_;

    // Helper fonksiyonlar
    void updateStatus();
    bool applyRegistrySpoof(const HwidProfile& profile);
    bool applyTpmSpoof(const TpmProfile& profile);
};

// Helper fonksiyonlar
std::wstring generateRandomGuid();
std::wstring generateRandomSerial(std::size_t length = 16);
std::wstring generateRandomMac();
std::optional<std::uint32_t> parseManufacturerId(std::wstring_view id);

} // namespace eac
