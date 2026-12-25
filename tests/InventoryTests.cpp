#include "Report.h"
#include <iostream>
#include <stdexcept>
#include <string_view>

using namespace inventory;

namespace {
void expect(bool ok, const char* name) {
    if (!ok) throw std::runtime_error(name);
}

void checkReport() {
    Report r;
    r.windows.computerName = L"Test";
    expect(r.computerLabel() == L"Test", "missing pending name");
    r.windows.pendingName = L"TEST";
    expect(r.computerLabel() == L"Test", "case-only name change");
    r.windows.pendingName = L"Yeni";
    expect(r.computerLabel() == L"Test (yeniden başlatılınca Yeni)", "pending rename");
    r.hardware.volumes = {{L"A:", L""}, {L"C:", L"01"}, {L"D:", L"02"}};
    expect(r.volumeIndex(L"Z:") == 1, "default volume");
    expect(r.volumeIndex(L"d:") == 2, "volume selection");
    r.hardware.adapters = {{L"x", L"12", L"Wi-Fi", L""}, {L"y", L"34", L"NIC", L"Ev"}};
    expect(r.adapterIndex(L"missing") == 0, "missing adapter");
    expect(r.adapterIndex(L"Y") == 1, "adapter selection");
    expect(r.hardware.adapters[0].label() == L"Wi-Fi", "adapter name fallback");
    expect(r.hardware.adapters[1].label() == L"Ev", "connection label");
    expect(manufacturerCode(0x49465800) == L"IFX", "zero padded TPM manufacturer");
    expect(manufacturerCode(0x414d4420) == L"AMD", "space padded TPM manufacturer");
    expect(manufacturerCode(0).empty(), "unknown TPM manufacturer");
    r.tpm.warning = L"TPM";
    expect(r.statusLine() == L"TPM", "TPM warning");
    r.hardware.warning = L"WMI";
    expect(r.statusLine() == L"WMI  TPM", "multiple warnings");
    r.tpm.cachedVendor = true;
    expect(r.statusLine().find(L"önbellekten") != std::wstring::npos, "cached vendor indicator");
}

void checkLocal() {
    // Test çıktısında cihaza ait kimlikler yer almaz.
    const auto r = readReport();
    const auto& h = r.hardware;
    const auto& w = r.windows;
    std::cout << "Windows fields " << !w.machineGuid.empty() + !w.productId.empty()
        + !w.computerName.empty() << "/3, hardware fields "
        << !h.board.empty() + !h.bios.empty() + !h.uuid.empty() + !h.cpu.empty()
        + !h.disk.empty() << "/5, volumes " << h.volumes.size()
        << ", adapters " << h.adapters.size() << ", TPM version available "
        << !r.tpm.version.empty() << ", TPM vendor available " << !r.tpm.manufacturer.empty()
        << ", TPM firmware available " << !r.tpm.firmware.empty()
        << ", cached vendor " << r.tpm.cachedVendor << ", TPM flags available " << !r.tpm.enabled.empty()
        << ", WMI warning " << !h.warning.empty() << '\n';
    expect(!r.tpm.status.empty(), "TPM result missing");
    expect(!w.computerName.empty(), "computer name missing");
    for (const auto& a : h.adapters)
        expect(!a.guid.empty() && !a.mac.empty(), "incomplete adapter");
    if (!h.volumes.empty())
        expect(r.volumeIndex(L"C:") < h.volumes.size(), "invalid volume selection");
}
}

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--local") checkLocal();
        else checkReport();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
