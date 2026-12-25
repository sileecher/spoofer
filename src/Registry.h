#pragma once
#include <cstdint>
#include <optional>
#include <string>

namespace inventory::registry {
std::wstring readText(const wchar_t* path, const wchar_t* name);
std::optional<std::uint32_t> readNumber(const wchar_t* path, const wchar_t* name);
}
