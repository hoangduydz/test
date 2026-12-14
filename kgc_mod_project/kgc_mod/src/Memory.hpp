#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace kgc::mem {

struct MapEntry {
    std::uintptr_t start = 0;
    std::uintptr_t end = 0;
    bool readable = false;
    std::uint64_t offset = 0;
    std::string path;
};

std::vector<MapEntry> ReadMaps();

// Copies exactly len bytes from this process. A partial read or an unmapped address returns false.
bool ReadMemory(std::uintptr_t addr, void* out, std::size_t len);

// User-space, 8-byte aligned, above the zero page.
bool IsPlausiblePointer(std::uint64_t p);

}  // namespace kgc::mem
