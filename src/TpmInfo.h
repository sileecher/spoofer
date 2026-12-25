#pragma once
#include <cstdint>
#include <string>

namespace inventory {
class ComSession;

struct TpmInfo {
    std::wstring status, version, manufacturer, firmware;
    std::wstring enabled, activated, owned, warning;
    bool cachedVendor = false;
};

std::wstring manufacturerCode(std::uint32_t id);
TpmInfo readTpmInfo(const ComSession& session);
}
