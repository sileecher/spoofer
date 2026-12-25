#include "eac_driver.h"
#include <iostream>
#include <stdexcept>

namespace eac::driver {

// DriverHandle implementation - header'da inline olduğu için burada özel fonksiyonlar eklenebilir

// Driver yükleme
bool loadDriverService(std::wstring_view serviceName, std::wstring_view driverPath) {
    SC_HANDLE hSCM = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_ALL_ACCESS);
    if (!hSCM) {
        std::wcerr << L"Failed to open SCM: " << GetLastError() << std::endl;
        return false;
    }
    
    SC_HANDLE hService = CreateServiceW(hSCM,
        serviceName.data(),
        serviceName.data(),
        SERVICE_ALL_ACCESS,
        SERVICE_KERNEL_DRIVER,
        SERVICE_DEMAND_START,
        SERVICE_ERROR_IGNORE,
        driverPath.data(),
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr);
    
    if (!hService) {
        if (GetLastError() == ERROR_SERVICE_EXISTS) {
            hService = OpenServiceW(hSCM, serviceName.data(), SERVICE_ALL_ACCESS);
        }
    }
    
    if (hService) {
        if (StartServiceW(hService, 0, nullptr) || GetLastError() == ERROR_SERVICE_ALREADY_RUNNING) {
            CloseServiceHandle(hService);
            CloseServiceHandle(hSCM);
            return true;
        }
        CloseServiceHandle(hService);
    }
    
    CloseServiceHandle(hSCM);
    return false;
}

// Driver yükleme (handle ile)
bool loadDriverWithHandle(DriverHandle& driver, std::wstring_view deviceName) {
    return driver.open(deviceName);
}

// Driver yükleme (otomatik)
std::unique_ptr<DriverHandle> loadDriver() {
    auto driver = std::make_unique<DriverHandle>();
    if (driver->open()) {
        return driver;
    }
    return nullptr;
}

// Driver bilgisi
DriverInfo getDriverInfo(HANDLE driverHandle) {
    DriverInfo info{};
    
    // Basit sürümler için placeholder
    info.versionMajor = 1;
    info.versionMinor = 0;
    info.versionBuild = 0;
    info.deviceName = L"\\\\.\\EacHooker";
    
    return info;
}

// BypassStatus helper'ları
bool isHwidBypassActive(const BypassStatus& status) {
    return status.HwidBypassActive != 0;
}

bool isTpmBypassActive(const BypassStatus& status) {
    return status.TpmBypassActive != 0;
}

bool isDriverLoaded(const BypassStatus& status) {
    return status.DriverLoaded != 0;
}

bool areServicesRunning(const BypassStatus& status) {
    return status.ServicesRunning != 0;
}

} // namespace eac::driver
