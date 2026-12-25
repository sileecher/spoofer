#include "TpmInfo.h"
#include "Registry.h"
#include "Wmi.h"
#include <tbs.h>
#include <cwchar>

#if defined(__MINGW32__) && !defined(TPM_VERSION_UNKNOWN)
// Qt'nin MinGW paketi bu Windows API'sini libtbs içinde sağlıyor fakat başlıkta tanımlamıyor.
extern "C" TBS_RESULT WINAPI Tbsi_GetDeviceInfo(UINT32 size, PVOID info);
struct TPM_DEVICE_INFO {
    UINT32 structVersion, tpmVersion, tpmInterfaceType, tpmImpRevision;
};
constexpr UINT32 TPM_VERSION_12 = 1;
constexpr UINT32 TPM_VERSION_20 = 2;
#endif

namespace inventory {
std::wstring manufacturerCode(std::uint32_t id) {
    if (!id) return {};
    std::wstring text;
    for (int shift = 24; shift >= 0; shift -= 8) {
        const auto ch = (id >> shift) & 0xff;
        if (!ch || ch == ' ') continue;
        if (ch < 32 || ch > 126) return std::to_wstring(id);
        text += static_cast<wchar_t>(ch);
    }
    return text;
}

namespace {
void readCachedVendor(TpmInfo& info) {
    // Bu kayıtlar her Windows sürümünde bulunmayabilir ve güncel olmayabilir.
    constexpr auto path = L"SYSTEM\\CurrentControlSet\\Services\\TPM\\WMI";
    info.manufacturer = manufacturerCode(registry::readNumber(path, L"TaskManufacturerId").value_or(0));
    info.firmware = registry::readText(path, L"TaskFirmwareVersion");
    info.cachedVendor = !info.manufacturer.empty() || !info.firmware.empty();
}

std::wstring yesNo(const std::wstring& value) {
    if (value == L"1") return L"Evet";
    if (value == L"0") return L"Hayır";
    return {};
}
}

TpmInfo readTpmInfo(const ComSession& session) {
    TpmInfo info;
    TPM_DEVICE_INFO device{};
    const auto code = Tbsi_GetDeviceInfo(sizeof device, &device);
    if (code == 0) {
        info.status = L"Algılandı";
        if (device.tpmVersion == TPM_VERSION_20) info.version = L"2.0";
        if (device.tpmVersion == TPM_VERSION_12) info.version = L"1.2";
    } else if (code == static_cast<TBS_RESULT>(TBS_E_TPM_NOT_FOUND)) {
        info.status = L"Windows uyumlu bir TPM bulamadı";
        return info;
    } else {
        info.status = L"Durum okunamadı";
    }

    const Wmi tpm(session, L"ROOT\\CIMV2\\Security\\MicrosoftTpm");
    const auto result = tpm.select(L"Win32_Tpm", {
        L"SpecVersion", L"ManufacturerId", L"ManufacturerVersion",
        L"IsEnabled_InitialValue", L"IsActivated_InitialValue", L"IsOwned_InitialValue"});
    if (result.rows.empty()) {
        info.warning = result.status == E_ACCESSDENIED || result.status == HRESULT(WBEM_E_ACCESS_DENIED)
            ? L"TPM ayrıntılarına erişim reddedildi."
            : L"TPM ayrıntıları alınamadı.";
        if (code == 0) readCachedVendor(info);
        return info;
    }

    info.status = L"Algılandı";
    if (info.version.empty()) {
        const auto spec = result.first(L"SpecVersion");
        info.version = spec.substr(0, spec.find(L','));
    }
    const auto id = result.first(L"ManufacturerId");
    info.manufacturer = manufacturerCode(std::wcstoul(id.c_str(), nullptr, 10));
    info.firmware = result.first(L"ManufacturerVersion");
    if (info.manufacturer.empty() && info.firmware.empty()) readCachedVendor(info);
    info.enabled = yesNo(result.first(L"IsEnabled_InitialValue"));
    info.activated = yesNo(result.first(L"IsActivated_InitialValue"));
    info.owned = yesNo(result.first(L"IsOwned_InitialValue"));
    return info;
}
}
