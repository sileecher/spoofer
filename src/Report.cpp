#include "Report.h"
#include "Wmi.h"
#include <cwchar>

namespace inventory {
Report readReport() {
    ComSession session;
    return {readWindowsInfo(), readHardwareInfo(session), readTpmInfo(session)};
}

std::wstring Report::computerLabel() const {
    const auto& active = windows.computerName;
    const auto& pending = windows.pendingName;
    if (pending.empty() || _wcsicmp(active.c_str(), pending.c_str()) == 0) return active;
    return active + L" (yeniden başlatılınca " + pending + L")";
}

std::size_t Report::volumeIndex(const std::wstring& drive) const {
    std::size_t fallback = 0;
    for (std::size_t i = 0; i < hardware.volumes.size(); ++i) {
        const auto& current = hardware.volumes[i].drive;
        if (_wcsicmp(current.c_str(), drive.c_str()) == 0) return i;
        if (current == L"C:") fallback = i;
    }
    return fallback;
}

std::size_t Report::adapterIndex(const std::wstring& guid) const {
    for (std::size_t i = 0; i < hardware.adapters.size(); ++i)
        if (_wcsicmp(hardware.adapters[i].guid.c_str(), guid.c_str()) == 0) return i;
    return 0;
}

std::wstring Report::statusLine() const {
    auto message = hardware.warning;
    if (!tpm.warning.empty()) {
        if (!message.empty()) message += L"  ";
        message += tpm.warning;
    }
    if (tpm.cachedVendor) {
        if (!message.empty()) message += L"  ";
        message += L"TPM üretici bilgileri önbellekten.";
    }
    return message.empty() ? L"Okuma tamamlandı." : message;
}
}
