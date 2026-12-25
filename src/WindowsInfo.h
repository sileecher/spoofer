#pragma once
#include <string>

namespace inventory {
struct WindowsInfo {
    std::wstring machineGuid, productId, computerName, pendingName;
};

WindowsInfo readWindowsInfo();
}
