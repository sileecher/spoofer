#pragma once
#include "HardwareInfo.h"
#include "TpmInfo.h"
#include "WindowsInfo.h"
#include <cstddef>

namespace inventory {
struct Report {
    WindowsInfo windows;
    HardwareInfo hardware;
    TpmInfo tpm;

    std::wstring computerLabel() const;
    std::size_t volumeIndex(const std::wstring& drive) const;
    std::size_t adapterIndex(const std::wstring& guid) const;
    std::wstring statusLine() const;
};

Report readReport();
}
