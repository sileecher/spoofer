#include "EacContext.h"
#include <filesystem>
#include <fstream>
#include <cwchar>

namespace eac {

// ==================== EacContextManager ====================

EacContextManager::EacContextManager() : context_{} {
}

EacContextManager::~EacContextManager() {
    shutdown();
}

void EacContextManager::initialize() {
    if (context_.initialized)
        return;
    
    // Bypass manager'ı başlat
    bypassManager_ = std::make_unique<EacBypassManager>();
    
    // Driver yükle
    loadDriver();
    
    // Profilleri yükle
    loadAvailableProfiles();
    
    // Default profile'ı uygula
    if (context_.availableProfiles.empty()) {
        context_.hwidProfile = profiles::createStealthProfile();
        context_.tpmProfile = TpmProfile{};
    } else {
        loadProfile(context_.availableProfiles.front());
    }
    
    context_.initialized = true;
    context_.notifyStatus(bypassManager_->getStatus());
}

void EacContextManager::shutdown() {
    if (!context_.initialized)
        return;
    
    // Driver'ı kapat
    if (bypassManager_)
        bypassManager_->unloadDriver();
    
    context_.initialized = false;
}

bool EacContextManager::loadProfile(std::wstring_view name) {
    // Profil yükleme - JSON veya hardcoded
    if (name == L"stealth") {
        context_.hwidProfile = profiles::createStealthProfile();
        context_.tpmProfile = TpmProfile{};
        context_.activeProfile = L"stealth";
    } else if (name == L"gaming") {
        context_.hwidProfile = profiles::createGamingProfile();
        context_.tpmProfile = TpmProfile{};
        context_.activeProfile = L"gaming";
    } else if (name == L"enterprise") {
        context_.hwidProfile = profiles::createEnterpriseProfile();
        context_.tpmProfile = TpmProfile{};
        context_.activeProfile = L"enterprise";
    } else if (name == L"random") {
        context_.hwidProfile = profiles::createRandomProfile();
        context_.tpmProfile = TpmProfile{};
        context_.activeProfile = L"random";
    } else {
        // Custom profil - JSON'dan yükle
        std::wstring path = L"profiles/" + std::wstring(name) + L".json";
        if (std::filesystem::exists(path)) {
            context_.hwidProfile = profiles::createRandomProfile(); // Placeholder
            context_.activeProfile = std::wstring(name);
        }
    }
    
    // Profile uygula
    return applyCurrentHwidProfile();
}

bool EacContextManager::saveProfile(std::wstring_view name) {
    // Profili JSON'a kaydet
    std::wstring path = L"profiles/" + std::wstring(name) + L".json";
    
    // Basit JSON formatı
    std::wstring content = L R"({
    "name": ")" + std::wstring(name) + L R"(",
    "hwid": {
        "machineGuid": ")" + context_.hwidProfile.machineGuid + L R"(",
        "productId": ")" + context_.hwidProfile.productId + L R"(",
        "computerName": ")" + context_.hwidProfile.computerName + L R"(",
        "boardSerial": ")" + context_.hwidProfile.boardSerial + L R"(",
        "biosSerial": ")" + context_.hwidProfile.biosSerial + L R"(",
        "uuid": ")" + context_.hwidProfile.uuid + L R"(",
        "cpuId": ")" + context_.hwidProfile.cpuId + L R"(",
        "diskSerial": ")" + context_.hwidProfile.diskSerial + L R"("
    },
    "tpm": {
        "manufacturerId": )" + std::to_wstring(context_.tpmProfile.manufacturerId) + L R"(,
        "firmwareVersion": )" + std::to_wstring(context_.tpmProfile.firmwareVersion) + L R"(,
        "specVersion": )" + std::to_wstring(context_.tpmProfile.specVersion) + L R"(
    }
})";
    
    // Dosyaya yaz
    std::wofstream file(path);
    if (file) {
        file << content;
        file.close();
    }
    
    // Listeye ekle
    if (std::find(context_.availableProfiles.begin(), context_.availableProfiles.end(), name)
        == context_.availableProfiles.end()) {
        context_.availableProfiles.push_back(std::wstring(name));
    }
    
    return true;
}

bool EacContextManager::createProfile(std::wstring_view name, const HwidProfile& profile) {
    context_.savedProfiles[std::wstring(name)] = profile;
    return saveProfile(name);
}

bool EacContextManager::deleteProfile(std::wstring_view name) {
    auto it = context_.savedProfiles.find(std::wstring(name));
    if (it != context_.savedProfiles.end()) {
        context_.savedProfiles.erase(it);
    }
    
    // JSON dosyasını sil
    std::wstring path = L"profiles/" + std::wstring(name) + L".json";
    std::filesystem::remove(path);
    
    // Listeden sil
    auto it2 = std::find(context_.availableProfiles.begin(), context_.availableProfiles.end(), name);
    if (it2 != context_.availableProfiles.end())
        context_.availableProfiles.erase(it2);
    
    return true;
}

bool EacContextManager::enableBypass(DetectionMethod method) {
    context_.setBypass(method, true);
    if (bypassManager_)
        return bypassManager_->bypassDetection(method);
    return true;
}

bool EacContextManager::disableBypass(DetectionMethod method) {
    context_.setBypass(method, false);
    return true;
}

bool EacContextManager::enableAllBypasses() {
    for (int i = 0; i < static_cast<int>(DetectionMethod::Signature); ++i) {
        enableBypass(static_cast<DetectionMethod>(i));
    }
    return true;
}

bool EacContextManager::disableAllBypasses() {
    for (int i = 0; i < static_cast<int>(DetectionMethod::Signature); ++i) {
        disableBypass(static_cast<DetectionMethod>(i));
    }
    return true;
}

bool EacContextManager::applyCurrentHwidProfile() {
    if (!bypassManager_)
        return false;
    
    return bypassManager_->spoofHwid(context_.hwidProfile);
}

bool EacContextManager::restoreOriginalHwid() {
    if (!bypassManager_)
        return false;
    
    return bypassManager_->restoreOriginalHwid();
}

bool EacContextManager::generateNewHwidProfile(std::wstring_view name) {
    HwidProfile profile = profiles::createRandomProfile();
    if (!name.empty())
        profile.computerName = std::wstring(name);
    
    context_.hwidProfile = profile;
    return saveProfile(name.empty() ? L"random" : name);
}

bool EacContextManager::applyCurrentTpmProfile() {
    if (!bypassManager_)
        return false;
    
    return bypassManager_->spoofTpm(context_.tpmProfile);
}

bool EacContextManager::restoreOriginalTpm() {
    if (!bypassManager_)
        return false;
    
    return bypassManager_->restoreOriginalTpm();
}

bool EacContextManager::generateNewTpmProfile(std::wstring_view name) {
    TpmProfile profile;
    profile.manufacturerId = 0x49544D50; // Intel
    profile.firmwareVersion = 0x00080000;
    profile.specVersion = 0x01030000;
    profile.interfaceType = 2; // MMIO
    profile.interfaceVersion = 2;
    profile.isEnabled = true;
    profile.isActivated = true;
    profile.isOwned = true;
    profile.manufacturerString = L"Intel";
    profile.firmwareString = L"8.0";
    
    context_.tpmProfile = profile;
    return true;
}

bool EacContextManager::loadDriver() {
    if (!bypassManager_)
        return false;
    
    return bypassManager_->loadDriver();
}

bool EacContextManager::unloadDriver() {
    if (!bypassManager_)
        return false;
    
    return bypassManager_->unloadDriver();
}

BypassStatus EacContextManager::getStatus() const {
    if (bypassManager_)
        return bypassManager_->getStatus();
    return {};
}

void EacContextManager::loadAvailableProfiles() {
    context_.availableProfiles = {L"stealth", L"gaming", L"enterprise", L"random"};
}

} // namespace eac
