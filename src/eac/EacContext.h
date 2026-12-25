#pragma once
#include "EacSpoof.h"
#include <memory>
#include <vector>
#include <map>

namespace eac {

// EAC Context - Uygulama genelinde EAC bypass durumu
struct EacContext {
    // Global durum
    bool initialized = false;
    bool driverLoaded = false;
    bool isStealthMode = false;
    
    // Profil bilgisi
    std::wstring activeProfile;
    HwidProfile hwidProfile;
    TpmProfile tpmProfile;
    
    // Bypass durumları
    std::map<DetectionMethod, bool> detectionBypass;
    
    // Event listener'lar
    using StatusCallback = std::function<void(const BypassStatus&)>;
    std::vector<StatusCallback> statusListeners;
    
    // Profil yönetimi
    std::vector<std::wstring> availableProfiles;
    std::map<std::wstring, HwidProfile> savedProfiles;
    
    // Helper fonksiyonlar
    void addStatusListener(StatusCallback callback) {
        statusListeners.push_back(std::move(callback));
    }
    
    void notifyStatus(const BypassStatus& status) {
        for (auto& listener : statusListeners)
            listener(status);
    }
    
    bool isBypassActive(DetectionMethod method) const {
        const auto it = detectionBypass.find(method);
        return it != detectionBypass.end() && it->second;
    }
    
    void setBypass(DetectionMethod method, bool enabled) {
        detectionBypass[method] = enabled;
    }
};

// EAC Context Manager - Merkezi context yönetimi
class EacContextManager {
public:
    EacContextManager();
    ~EacContextManager();

    // Context yönetimi
    void initialize();
    void shutdown();
    
    // Profil yönetimi
    bool loadProfile(std::wstring_view name);
    bool saveProfile(std::wstring_view name);
    bool createProfile(std::wstring_view name, const HwidProfile& profile);
    bool deleteProfile(std::wstring_view name);
    
    // Bypass yönetimi
    bool enableBypass(DetectionMethod method);
    bool disableBypass(DetectionMethod method);
    bool enableAllBypasses();
    bool disableAllBypasses();
    
    // HWID operations
    bool applyCurrentHwidProfile();
    bool restoreOriginalHwid();
    bool generateNewHwidProfile(std::wstring_view name = L"");
    
    // TPM operations
    bool applyCurrentTpmProfile();
    bool restoreOriginalTpm();
    bool generateNewTpmProfile(std::wstring_view name = L"");
    
    // Driver operations
    bool loadDriver();
    bool unloadDriver();
    
    // Status
    BypassStatus getStatus() const;
    const EacContext& getContext() const { return context_; }

private:
    EacContext context_;
    std::unique_ptr<EacBypassManager> bypassManager_;
    
    void loadAvailableProfiles();
};

// Profil profilleri
namespace profiles {

// Stealh profili - EAC tespitini minimumda tutar
inline HwidProfile createStealthProfile() {
    HwidProfile profile;
    profile.machineGuid = L"{8A6E63C4-7B4D-4A84-90A5-8C5D8C4A6E63}";
    profile.productId = L"00331-10000-00001-AA455";
    profile.computerName = L"DESKTOP-STEALTH";
    profile.boardSerial = L"CN123456789";
    profile.biosSerial = L"CN123456789";
    profile.uuid = L"8A6E63C4-7B4D-4A84-90A5-8C5D8C4A6E63";
    profile.cpuId = L"BFEBFBFF00080650";
    profile.diskSerial = L"WD-WCC123456789";
    profile.volumeSerial = L"12345678";
    profile.macAddress = L"00:1A:2B:3C:4D:5E";
    profile.tpmManufacturer = L"Intel";
    profile.tpmFirmware = L"8.0";
    profile.isStealthMode = true;
    return profile;
}

// Gaming profili - Performans odaklı
inline HwidProfile createGamingProfile() {
    HwidProfile profile;
    profile.machineGuid = L"{1A2B3C4D-5E6F-7890-ABCD-EF1234567890}";
    profile.productId = L"00331-20000-00001-AA455";
    profile.computerName = L"GAME-PC-RIG";
    profile.boardSerial = L"ASUS-123456789";
    profile.biosSerial = L"ASUS-123456789";
    profile.uuid = L"1A2B3C4D-5E6F-7890-ABCD-EF1234567890";
    profile.cpuId = L"BFEBFBFF00080650";
    profile.diskSerial = L"Samsung-SSD-980";
    profile.volumeSerial = L"87654321";
    profile.macAddress = L"00:1B:44:11:3A:B7";
    profile.tpmManufacturer = L"AMD";
    profile.tpmFirmware = L"1.0";
    profile.isEnterprise = false;
    return profile;
}

// Enterprise profili - Kurumsal odaklı
inline HwidProfile createEnterpriseProfile() {
    HwidProfile profile;
    profile.machineGuid = L"{Enterprise-GUID-001}";
    profile.productId = L"00388-80000-00001-AA455";
    profile.computerName = L"ENT-PC-001";
    profile.boardSerial = L"ENT-BOARD-001";
    profile.biosSerial = L"ENT-BIOS-001";
    profile.uuid = L"Enterprise-GUID-001";
    profile.cpuId = L"BFEBFBFF00080650";
    profile.diskSerial = L"ENT-DISK-001";
    profile.volumeSerial = L"00001234";
    profile.macAddress = L"00:15:5D:00:00:01";
    profile.tpmManufacturer = L"Intel";
    profile.tpmFirmware = L"8.0";
    profile.isEnterprise = true;
    return profile;
}

// Rastgele profiller
inline HwidProfile createRandomProfile() {
    HwidProfile profile;
    profile.machineGuid = generateRandomGuid();
    profile.productId = L"00331-" + std::to_wstring(rand()) + L"-00001-AA455";
    profile.computerName = L"PC-" + generateRandomSerial(8);
    profile.boardSerial = L"CN" + generateRandomSerial(12);
    profile.biosSerial = L"CN" + generateRandomSerial(12);
    profile.uuid = generateRandomGuid();
    profile.cpuId = L"BFEBFBFF" + generateRandomSerial(8);
    profile.diskSerial = L"DISK-" + generateRandomSerial(12);
    profile.volumeSerial = generateRandomSerial(8);
    profile.macAddress = generateRandomMac();
    profile.tpmManufacturer = L"Intel";
    profile.tpmFirmware = L"8.0";
    return profile;
}

} // namespace profiles

} // namespace eac
