#pragma once
#include <string>
#include <vector>

namespace inventory {
class ComSession;

struct Volume {
    std::wstring drive, serial;
};

struct Adapter {
    std::wstring guid, mac, name, connection;
    const std::wstring& label() const { return connection.empty() ? name : connection; }
};

struct HardwareInfo {
    std::wstring board, bios, uuid, cpu, disk;
    std::vector<Volume> volumes;
    std::vector<Adapter> adapters;
    std::wstring warning;
};

HardwareInfo readHardwareInfo(const ComSession& session);
}
