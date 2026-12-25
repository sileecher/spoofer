#include "Registry.h"
#include <windows.h>
#include <vector>

namespace inventory::registry {
std::wstring readText(const wchar_t* path, const wchar_t* name) {
    constexpr DWORD flags = RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY;
    DWORD size = 0;
    if (RegGetValueW(HKEY_LOCAL_MACHINE, path, name, flags, nullptr, nullptr, &size)
            != ERROR_SUCCESS || size < sizeof(wchar_t))
        return {};

    std::vector<wchar_t> data(size / sizeof(wchar_t) + 1);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, path, name, flags, nullptr, data.data(), &size)
            != ERROR_SUCCESS)
        return {};
    return data.data();
}

std::optional<std::uint32_t> readNumber(const wchar_t* path, const wchar_t* name) {
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, path, name, RRF_RT_REG_DWORD | RRF_SUBKEY_WOW6464KEY,
            nullptr, &value, &size) != ERROR_SUCCESS)
        return std::nullopt;
    return value;
}
}
