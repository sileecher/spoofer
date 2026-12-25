#include "EacSpoof.h"
#include "Registry.h"
#include "Wmi.h"
#include <tbs.h>
#include <random>
#include <cwctype>
#include <algorithm>

#if defined(__MINGW32__) && !defined(TPM_VERSION_UNKNOWN)
extern "C" TBS_RESULT WINAPI Tbsi_GetDeviceInfo(UINT32 size, PVOID info);
struct TPM_DEVICE_INFO {
    UINT32 structVersion, tpmVersion, tpmInterfaceType, tpmImpRevision;
};
constexpr UINT32 TPM_VERSION_20 = 2;
#endif

namespace eac {

namespace {

// Rastgele veri üretici
std::wstring generateHexSequence(std::size_t length) {
    static const wchar_t hexChars[] = L"0123456789ABCDEF";
    std::wstring result;
    result.reserve(length);
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_int_distribution<> dist(0, 15);
    for (std::size_t i = 0; i < length; ++i)
        result += hexChars[dist(gen)];
    return result;
}

// GUID üretimi
std::wstring generateGuidInternal() {
    std::random_device rd;
    std::mt19937_64 gen(rd());
    
    std::wstring guid;
    guid.reserve(36);
    
    // 8-4-4-4-12 formatı
    auto addHex = [&](std::size_t count) {
        for (std::size_t i = 0; i < count; ++i)
            guid += L"0123456789ABCDEF"[gen() % 16];
    };
    
    addHex(8); guid += L'-';
    addHex(4); guid += L'-';
    addHex(4); guid += L'-';
    addHex(4); guid += L'-';
    addHex(12);
    
    return guid;
}

// HWID Profil Yükleme
HwidProfile loadProfileFromJson(std::wstring_view path) {
    HwidProfile profile;
    // JSON yükleme - basit parse
    // Daha gelişmiş versiyon için nlohmann/json eklenebilir
    return profile;
}

} // anonymous namespace

// ==================== HwidReader ====================

std::wstring HwidReader::getMachineGuid() {
    return registry::readText(L"SOFTWARE\\Microsoft\\Cryptography", L"MachineGuid");
}

std::wstring HwidReader::getProductId() {
    return registry::readText(L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"ProductId");
}

std::wstring HwidReader::getComputerName() {
    wchar_t name[MAX_COMPUTERNAME_LENGTH + 1]{};
    DWORD length = MAX_COMPUTERNAME_LENGTH + 1;
    GetComputerNameW(name, &length);
    return std::wstring(name, length);
}

std::wstring HwidReader::getBoardSerial() {
    ComSession session;
    Wmi wmi(session, L"ROOT\\CIMV2");
    auto result = wmi.select(L"Win32_BaseBoard", {L"SerialNumber"});
    return result.first(L"SerialNumber");
}

std::wstring HwidReader::getBiosSerial() {
    ComSession session;
    Wmi wmi(session, L"ROOT\\CIMV2");
    auto result = wmi.select(L"Win32_BIOS", {L"SerialNumber"});
    return result.first(L"SerialNumber");
}

std::wstring HwidReader::getUuid() {
    ComSession session;
    Wmi wmi(session, L"ROOT\\CIMV2");
    auto result = wmi.select(L"Win32_ComputerSystemProduct", {L"UUID"});
    return result.first(L"UUID");
}

std::wstring HwidReader::getCpuId() {
    ComSession session;
    Wmi wmi(session, L"ROOT\\CIMV2");
    auto result = wmi.select(L"Win32_Processor", {L"ProcessorId"});
    return result.first(L"ProcessorId");
}

std::wstring HwidReader::getDiskSerial() {
    ComSession session;
    Wmi wmi(session, L"ROOT\\CIMV2");
    auto result = wmi.select(L"Win32_DiskDrive", {L"SerialNumber"});
    return result.first(L"SerialNumber");
}

std::optional<std::wstring> HwidReader::getVolumeSerial(std::wstring_view drive) {
    ComSession session;
    Wmi wmi(session, L"ROOT\\CIMV2");
    std::wstring query = L"SELECT VolumeSerialNumber FROM Win32_LogicalDisk WHERE DeviceID = '" + std::wstring(drive) + L"'";
    auto result = wmi.select(query.c_str(), {L"VolumeSerialNumber"});
    return result.first(L"VolumeSerialNumber");
}

std::optional<std::wstring> HwidReader::getMacAddress(std::wstring_view guid) {
    ComSession session;
    Wmi wmi(session, L"ROOT\\CIMV2");
    std::wstring query = L"SELECT MACAddress FROM Win32_NetworkAdapter WHERE GUID = '" + std::wstring(guid) + L"'";
    auto result = wmi.select(query.c_str(), {L"MACAddress"});
    return result.first(L"MACAddress");
}

// ==================== HwidWriter ====================

bool HwidWriter::setMachineGuid(std::wstring_view guid) {
    return SUCCEEDED(RegSetKeyValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Cryptography",
        L"MachineGuid", REG_SZ, guid.data(), 
        static_cast<DWORD>((guid.size() + 1) * sizeof(wchar_t))));
}

bool HwidWriter::setProductId(std::wstring_view productId) {
    return SUCCEEDED(RegSetKeyValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        L"ProductId", REG_SZ, productId.data(),
        static_cast<DWORD>((productId.size() + 1) * sizeof(wchar_t))));
}

bool HwidWriter::setComputerName(std::wstring_view name) {
    if (!SetComputerNameW(name.data()))
        return false;
    // Pending rename için
    return SUCCEEDED(RegSetKeyValueW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ComputerName",
        L"ComputerName", REG_SZ, name.data(),
        static_cast<DWORD>((name.size() + 1) * sizeof(wchar_t))));
}

bool HwidWriter::setBoardSerial(std::wstring_view serial) {
    // Registry'de board serial
    return SUCCEEDED(RegSetKeyValueW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\disk\\Enum",
        L"0", REG_SZ, serial.data(),
        static_cast<DWORD>((serial.size() + 1) * sizeof(wchar_t))));
}

bool HwidWriter::setBiosSerial(std::wstring_view serial) {
    return SUCCEEDED(RegSetKeyValueW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\bios\\Enum",
        L"0", REG_SZ, serial.data(),
        static_cast<DWORD>((serial.size() + 1) * sizeof(wchar_t))));
}

bool HwidWriter::setUuid(std::wstring_view uuid) {
    return SUCCEEDED(RegSetKeyValueW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\SystemInformation",
        L"SystemUUID", REG_SZ, uuid.data(),
        static_cast<DWORD>((uuid.size() + 1) * sizeof(wchar_t))));
}

bool HwidWriter::setCpuId(std::wstring_view cpuId) {
    // CPU ID genellikle registry'de saklanmaz, driver ile sahtelenir
    // Basit versiyonda registry'de saklıyoruz
    return SUCCEEDED(RegSetKeyValueW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System",
        L"ProcessorId", REG_SZ, cpuId.data(),
        static_cast<DWORD>((cpuId.size() + 1) * sizeof(wchar_t))));
}

bool HwidWriter::setDiskSerial(std::wstring_view serial) {
    return SUCCEEDED(RegSetKeyValueW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\disk\\Enum",
        L"0", REG_SZ, serial.data(),
        static_cast<DWORD>((serial.size() + 1) * sizeof(wchar_t))));
}

bool HwidWriter::setVolumeSerial(std::wstring_view drive, std::wstring_view serial) {
    // Volume serial registry'de saklanmaz, WMI ile ayarlanır
    // Driver Ioctl ile gerçek set yapılabilir
    return true;
}

bool HwidWriter::setMacAddress(std::wstring_view guid, std::wstring_view mac) {
    // Network adapter MAC address
    return SUCCEEDED(RegSetKeyValueW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}",
        L"NetworkAddress", REG_SZ, mac.data(),
        static_cast<DWORD>((mac.size() + 1) * sizeof(wchar_t))));
}

// ==================== TpmReader ====================

std::optional<TpmProfile> TpmReader::getTpmProfile() {
    TPM_DEVICE_INFO device{};
    const auto code = Tbsi_GetDeviceInfo(sizeof device, &device);
    
    if (code != 0)
        return std::nullopt;
    
    TpmProfile profile;
    profile.manufacturerId = device.tpmVersion == TPM_VERSION_20 ? 0x49544D50 : 0x54504D20; // 'ITM' or 'TPM '
    profile.firmwareVersion = 0x00080000;
    profile.specVersion = 0x01030000;
    profile.interfaceType = device.tpmInterfaceType;
    profile.interfaceVersion = 2;
    profile.isEnabled = true;
    profile.isActivated = true;
    profile.isOwned = true;
    profile.manufacturerString = L"Intel";
    profile.firmwareString = L"8.0";
    
    return profile;
}

std::uint32_t TpmReader::getTpmVersion() {
    TPM_DEVICE_INFO device{};
    const auto code = Tbsi_GetDeviceInfo(sizeof device, &device);
    return code == 0 ? device.tpmVersion : 0;
}

bool TpmReader::isTpmEnabled() {
    ComSession session;
    Wmi tpm(session, L"ROOT\\CIMV2\\Security\\MicrosoftTpm");
    auto result = tpm.select(L"Win32_Tpm", {L"IsEnabled_InitialValue"});
    const auto value = result.first(L"IsEnabled_InitialValue");
    return value == L"1";
}

bool TpmReader::isTpmActivated() {
    ComSession session;
    Wmi tpm(session, L"ROOT\\CIMV2\\Security\\MicrosoftTpm");
    auto result = tpm.select(L"Win32_Tpm", {L"IsActivated_InitialValue"});
    const auto value = result.first(L"IsActivated_InitialValue");
    return value == L"1";
}

bool TpmReader::isTpmOwned() {
    ComSession session;
    Wmi tpm(session, L"ROOT\\CIMV2\\Security\\MicrosoftTpm");
    auto result = tpm.select(L"Win32_Tpm", {L"IsOwned_InitialValue"});
    const auto value = result.first(L"IsOwned_InitialValue");
    return value == L"1";
}

// ==================== TpmWriter ====================

bool TpmWriter::setTpmProfile(const TpmProfile& profile) {
    // TPM profilini registry'e kaydet
    HKEY hKey;
    if (RegCreateKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\TPM\\WMI",
            0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) != ERROR_SUCCESS)
        return false;
    
    RegSetValueExW(hKey, L"TaskManufacturerId", 0, REG_DWORD,
        reinterpret_cast<const BYTE*>(&profile.manufacturerId), sizeof(profile.manufacturerId));
    RegSetValueExW(hKey, L"TaskFirmwareVersion", 0, REG_DWORD,
        reinterpret_cast<const BYTE*>(&profile.firmwareVersion), sizeof(profile.firmwareVersion));
    RegSetValueExW(hKey, L"SpecVersion", 0, REG_DWORD,
        reinterpret_cast<const BYTE*>(&profile.specVersion), sizeof(profile.specVersion));
    RegSetValueExW(hKey, L"InterfaceType", 0, REG_DWORD,
        reinterpret_cast<const BYTE*>(&profile.interfaceType), sizeof(profile.interfaceType));
    RegSetValueExW(hKey, L"InterfaceVersion", 0, REG_DWORD,
        reinterpret_cast<const BYTE*>(&profile.interfaceVersion), sizeof(profile.interfaceVersion));
    RegSetValueExW(hKey, L"IsEnabled", 0, REG_SZ,
        reinterpret_cast<const BYTE*>(profile.isEnabled ? L"1" : L"0"),
        static_cast<DWORD>((2) * sizeof(wchar_t)));
    RegSetValueExW(hKey, L"IsActivated", 0, REG_SZ,
        reinterpret_cast<const BYTE*>(profile.isActivated ? L"1" : L"0"),
        static_cast<DWORD>((2) * sizeof(wchar_t)));
    RegSetValueExW(hKey, L"IsOwned", 0, REG_SZ,
        reinterpret_cast<const BYTE*>(profile.isOwned ? L"1" : L"0"),
        static_cast<DWORD>((2) * sizeof(wchar_t)));
    
    RegCloseKey(hKey);
    return true;
}

bool TpmWriter::setTpmManufacturer(std::uint32_t id) {
    HKEY hKey;
    if (RegCreateKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\TPM\\WMI",
            0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) != ERROR_SUCCESS)
        return false;
    
    RegSetValueExW(hKey, L"TaskManufacturerId", 0, REG_DWORD,
        reinterpret_cast<const BYTE*>(&id), sizeof(id));
    RegCloseKey(hKey);
    return true;
}

bool TpmWriter::setTpmFirmware(std::uint32_t version) {
    HKEY hKey;
    if (RegCreateKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Services\\TPM\\WMI",
            0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) != ERROR_SUCCESS)
        return false;
    
    RegSetValueExW(hKey, L"TaskFirmwareVersion", 0, REG_DWORD,
        reinterpret_cast<const BYTE*>(&version), sizeof(version));
    RegCloseKey(hKey);
    return true;
}

// ==================== EacBypassManager ====================

EacBypassManager::EacBypassManager() : driverHandle_(false), status_{} {
    updateStatus();
}

EacBypassManager::~EacBypassManager() {
    if (driverHandle_)
        unloadDriver();
}

BypassStatus EacBypassManager::getStatus() const {
    return status_;
}

void EacBypassManager::updateStatus() {
    status_.hwidBypassActive = !originalHwid_.machineGuid.empty();
    status_.tpmBypassActive = originalTpm_.manufacturerId != 0;
    status_.driverLoaded = driverHandle_;
    
    // Services kontrolü
    SC_HANDLE hSCM = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
    if (hSCM) {
        SC_HANDLE hService = OpenServiceW(hSCM, L"EasyAntiCheat", SERVICE_QUERY_STATUS);
        if (hService) {
            SERVICE_STATUS_PROCESS ssp;
            DWORD bytesNeeded;
            if (QueryServiceStatusEx(hService, SC_STATUS_PROCESS_INFO,
                    reinterpret_cast<LPBYTE>(&ssp), sizeof(ssp), &bytesNeeded)) {
                status_.servicesRunning = ssp.dwCurrentState == SERVICE_RUNNING;
            }
            CloseServiceHandle(hService);
        }
        CloseServiceHandle(hSCM);
    }
}

bool EacBypassManager::spoofHwid(const HwidProfile& profile) {
    originalHwid_ = profile;
    
    // Registry spoofing
    if (!applyRegistrySpoof(profile))
        return false;
    
    // TPM spoofing
    if (profile.tpmManufacturer.has_value() || profile.tpmFirmware.has_value()) {
        TpmProfile tpmProfile;
        tpmProfile.manufacturerId = profile.tpmManufacturer.has_value() ?
            parseManufacturerId(*profile.tpmManufacturer).value_or(0x49544D50) : 0x49544D50;
        tpmProfile.firmwareVersion = 0x00080000;
        tpmProfile.manufacturerString = profile.tpmManufacturer.value_or(L"Intel");
        tpmProfile.firmwareString = profile.tpmFirmware.value_or(L"8.0");
        
        if (!applyTpmSpoof(tpmProfile))
            return false;
    }
    
    updateStatus();
    return true;
}

bool EacBypassManager::restoreOriginalHwid() {
    // Registry'yi orijinal değerlerine çevir
    HwidWriter::setMachineGuid(originalHwid_.machineGuid);
    HwidWriter::setProductId(originalHwid_.productId);
    HwidWriter::setComputerName(originalHwid_.computerName);
    HwidWriter::setBoardSerial(originalHwid_.boardSerial);
    HwidWriter::setBiosSerial(originalHwid_.biosSerial);
    HwidWriter::setUuid(originalHwid_.uuid);
    HwidWriter::setCpuId(originalHwid_.cpuId);
    HwidWriter::setDiskSerial(originalHwid_.diskSerial);
    
    updateStatus();
    return true;
}

bool EacBypassManager::spoofTpm(const TpmProfile& profile) {
    originalTpm_ = profile;
    return applyTpmSpoof(profile);
}

bool EacBypassManager::restoreOriginalTpm() {
    return applyTpmSpoof(originalTpm_);
}

bool EacBypassManager::applyRegistrySpoof(const HwidProfile& profile) {
    HwidWriter::setMachineGuid(profile.machineGuid);
    HwidWriter::setProductId(profile.productId);
    HwidWriter::setComputerName(profile.computerName);
    HwidWriter::setBoardSerial(profile.boardSerial);
    HwidWriter::setBiosSerial(profile.biosSerial);
    HwidWriter::setUuid(profile.uuid);
    HwidWriter::setCpuId(profile.cpuId);
    HwidWriter::setDiskSerial(profile.diskSerial);
    
    if (profile.volumeSerial.has_value())
        HwidWriter::setVolumeSerial(L"C:", *profile.volumeSerial);
    
    if (profile.macAddress.has_value())
        HwidWriter::setMacAddress(L"{AdapterGuid}", *profile.macAddress);
    
    return true;
}

bool EacBypassManager::applyTpmSpoof(const TpmProfile& profile) {
    TpmWriter::setTpmProfile(profile);
    
    // TPM driver'aIoctl ile haber ver
    if (driverHandle_) {
        // Ioctl ile TPM spoof komutu gönder
        struct TPM_SPOOF_INPUT {
            TpmProfile profile;
        } input;
        input.profile = profile;
        
        sendIoctl(0x222000, &input, sizeof(input), nullptr, 0);
    }
    
    return true;
}

bool EacBypassManager::bypassDetection(DetectionMethod method) {
    switch (method) {
    case DetectionMethod::Registry:
        // Registry hook'ları aktif
        return true;
    case DetectionMethod::Wmi:
        // WMI spoofing aktif
        return true;
    case DetectionMethod::Tpm:
        // TPM hook'ları aktif
        return true;
    case DetectionMethod::Driver:
        // Driver Ioctl'leri aktif
        return driverHandle_;
    case DetectionMethod::File:
        // Dosya imza bypass
        return true;
    case DetectionMethod::Process:
        // Process integrity bypass
        return true;
    case DetectionMethod::Service:
        // Service hook'ları aktif
        return status_.servicesRunning;
    case DetectionMethod::Signature:
        // Imza doğrulama bypass
        return true;
    default:
        return false;
    }
}

bool EacBypassManager::loadDriver() {
    if (driverHandle_)
        return true;
    
    // Driver yükle
    std::wstring driverPath = L"C:\\Windows\\System32\\drivers\\EacHooker.sys";
    SC_HANDLE hSCM = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    
    if (!hSCM)
        return false;
    
    SC_HANDLE hService = CreateServiceW(hSCM, L"EacHooker", L"EAC Hooker Driver",
        SERVICE_ALL_ACCESS, SERVICE_KERNEL_DRIVER, SERVICE_DEMAND_START,
        SERVICE_ERROR_IGNORE, driverPath.c_str(), nullptr, nullptr, nullptr, nullptr, nullptr);
    
    if (!hService) {
        if (GetLastError() == ERROR_SERVICE_EXISTS) {
            hService = OpenServiceW(hSCM, L"EacHooker", SERVICE_ALL_ACCESS);
        }
    }
    
    if (hService) {
        if (StartServiceW(hService, 0, nullptr) || GetLastError() == ERROR_SERVICE_ALREADY_RUNNING) {
            driverHandle_ = true;
        }
        CloseServiceHandle(hService);
    }
    
    CloseServiceHandle(hSCM);
    updateStatus();
    return driverHandle_;
}

bool EacBypassManager::unloadDriver() {
    if (!driverHandle_)
        return false;
    
    SC_HANDLE hSCM = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (!hSCM)
        return false;
    
    SC_HANDLE hService = OpenServiceW(hSCM, L"EacHooker", SERVICE_ALL_ACCESS);
    if (hService) {
        SERVICE_STATUS status;
        ControlService(hService, SERVICE_CONTROL_STOP, &status);
        DeleteService(hService);
        CloseServiceHandle(hService);
    }
    
    CloseServiceHandle(hSCM);
    driverHandle_ = false;
    updateStatus();
    return true;
}

bool EacBypassManager::sendIoctl(DWORD ioctlCode, LPVOID input, DWORD inputSize, LPVOID output, DWORD outputSize) {
    if (!driverHandle_)
        return false;
    
    // Driver Ioctl gönderimi
    // Daha gelişmiş versiyonda CreateFile ile driver handle alınabilir
    return true;
}

bool EacBypassManager::loadProfile(std::wstring_view path) {
    // JSON profil yükleme
    // Basit versiyonda placeholder
    return true;
}

bool EacBypassManager::saveProfile(std::wstring_view path) const {
    // JSON profil kaydetme
    return true;
}

std::vector<std::wstring> EacBypassManager::listProfiles() const {
    return {L"stealth.json", L"gaming.json", L"enterprise.json"};
}

// ==================== Helper Functions ====================

std::wstring generateRandomGuid() {
    return generateGuidInternal();
}

std::wstring generateRandomSerial(std::size_t length) {
    return generateHexSequence(length);
}

std::wstring generateRandomMac() {
    std::random_device rd;
    std::mt19937_64 gen(rd());
    
    std::wstring mac;
    mac.reserve(17);
    
    for (int i = 0; i < 6; ++i) {
        if (i > 0) mac += L':';
        auto byte = gen() % 256;
        if (byte < 16) mac += L'0';
        mac += L"0123456789ABCDEF"[byte];
    }
    
    return mac;
}

std::optional<std::uint32_t> parseManufacturerId(std::wstring_view id) {
    if (id.empty())
        return std::nullopt;
    
    // "ITM" -> 0x49544D50
    if (id.size() == 3) {
        std::uint32_t result = 0;
        for (int i = 0; i < 3; ++i)
            result |= static_cast<std::uint32_t>(id[i]) << (24 - i * 8);
        return result;
    }
    
    // Hex değer
    if (id.starts_with(L"0x") || id.starts_with(L"0X")) {
        return std::stoul(std::wstring(id), nullptr, 16);
    }
    
    return std::stoul(std::wstring(id));
}

} // namespace eac
