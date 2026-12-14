#include "Memory.hpp"

#include <sys/types.h>
#include <sys/uio.h>
#include <unistd.h>

#include <cinttypes>
#include <cstdio>

namespace kgc::mem {

std::vector<MapEntry> ReadMaps() {
    std::vector<MapEntry> out;
    FILE* f = std::fopen("/proc/self/maps", "re");
    if (!f) return out;
    char line[1024];
    while (std::fgets(line, sizeof line, f)) {
        unsigned long long s = 0, e = 0, off = 0;
        char perms[8] = {};
        int pathPos = 0;
        if (std::sscanf(line, "%llx-%llx %7s %llx %*s %*s %n", &s, &e, perms, &off, &pathPos) < 4) continue;
        MapEntry m;
        m.start = static_cast<std::uintptr_t>(s);
        m.end = static_cast<std::uintptr_t>(e);
        m.readable = perms[0] == 'r';
        m.offset = off;
        if (pathPos > 0) {
            m.path = line + pathPos;
            while (!m.path.empty() && (m.path.back() == '\n' || m.path.back() == ' ')) m.path.pop_back();
        }
        out.push_back(std::move(m));
    }
    std::fclose(f);
    return out;
}

bool ReadMemory(std::uintptr_t addr, void* out, std::size_t len) {
    if (len == 0) return true;
    iovec local{out, len};
    iovec remote{reinterpret_cast<void*>(addr), len};
    const ssize_t n = process_vm_readv(getpid(), &local, 1, &remote, 1, 0);
    return n == static_cast<ssize_t>(len);
}

bool IsPlausiblePointer(std::uint64_t p) {
    return p >= 0x10000ull && p < 0x0000800000000000ull && (p & 7u) == 0;
}

}  // namespace kgc::mem
