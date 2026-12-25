#include "HardwareInfo.h"
#include "Wmi.h"
#include <algorithm>

namespace inventory {
HardwareInfo readHardwareInfo(const ComSession& session) {
    HardwareInfo info;
    const Wmi system(session, L"ROOT\\CIMV2");
    auto query = [&](const wchar_t* source, std::initializer_list<const wchar_t*> fields) {
        auto result = system.select(source, fields);
        if (FAILED(result.status) && info.warning.empty()) {
            info.warning = result.status == E_ACCESSDENIED || result.status == HRESULT(WBEM_E_ACCESS_DENIED)
                ? L"WMI erişimi reddedildi."
                : L"Bazı WMI sorguları tamamlanamadı.";
        }
        return result;
    };

    // C# sürümünde de fiziksel disk ve işlemci için ilk WMI kaydı gösterilir.
    info.board = query(L"Win32_BaseBoard", {L"SerialNumber"}).first(L"SerialNumber");
    info.bios = query(L"Win32_BIOS", {L"SerialNumber"}).first(L"SerialNumber");
    info.uuid = query(L"Win32_ComputerSystemProduct", {L"UUID"}).first(L"UUID");
    info.cpu = query(L"Win32_Processor", {L"ProcessorId"}).first(L"ProcessorId");
    info.disk = query(L"Win32_DiskDrive", {L"SerialNumber"}).first(L"SerialNumber");

    auto volumes = query(L"Win32_LogicalDisk", {L"DeviceID", L"VolumeSerialNumber"});
    for (const auto& row : volumes.rows) {
        if (!row.at(L"DeviceID").empty())
            info.volumes.push_back({row.at(L"DeviceID"), row.at(L"VolumeSerialNumber")});
    }
    std::sort(info.volumes.begin(), info.volumes.end(),
        [](const Volume& a, const Volume& b) { return a.drive < b.drive; });

    auto adapters = query(L"Win32_NetworkAdapter WHERE PhysicalAdapter = TRUE",
        {L"GUID", L"MACAddress", L"Name", L"NetConnectionID"});
    for (const auto& row : adapters.rows) {
        if (row.at(L"GUID").empty() || row.at(L"MACAddress").empty()) continue;
        info.adapters.push_back({row.at(L"GUID"), row.at(L"MACAddress"),
                                 row.at(L"Name"), row.at(L"NetConnectionID")});
    }
    return info;
}
}
