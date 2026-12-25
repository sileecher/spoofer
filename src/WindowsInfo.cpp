#include "WindowsInfo.h"
#include "Registry.h"
#include <windows.h>

namespace inventory {
WindowsInfo readWindowsInfo() {
    WindowsInfo info;
    info.machineGuid = registry::readText(L"SOFTWARE\\Microsoft\\Cryptography", L"MachineGuid");
    info.productId = registry::readText(L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", L"ProductId");
    wchar_t name[MAX_COMPUTERNAME_LENGTH + 1]{};
    DWORD length = MAX_COMPUTERNAME_LENGTH + 1;
    if (GetComputerNameW(name, &length))
        info.computerName.assign(name, length);
    info.pendingName = registry::readText(
        L"SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ComputerName", L"ComputerName");
    return info;
}
}
