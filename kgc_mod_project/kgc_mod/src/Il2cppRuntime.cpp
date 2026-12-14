#include "Il2cppRuntime.hpp"

#include <array>
#include <climits>
#include <cstring>

#include "KgcBuild176_0_02.hpp"
#include "Memory.hpp"

namespace kgc {
namespace cfg = build176_0_02;

static_assert(cfg::Rva_GameManager_Get.IsSet() && cfg::Rva_AwesomeInt_Get.IsSet() &&
              cfg::Rva_AwesomeInt_Set.IsSet() && cfg::FieldOff_GameManager_data.IsSet() &&
              cfg::FieldOff_PlayerData_gold.IsSet() && cfg::FieldOff_PlayerData_cash.IsSet() &&
              cfg::FieldOff_PlayerData_heart.IsSet(),
              "a required build value is unset");

namespace {

bool HasElfAarch64Header(std::uintptr_t base) {
    std::array<std::uint8_t, 20> h{};
    if (!mem::ReadMemory(base, h.data(), h.size())) return false;
    static constexpr std::array<std::uint8_t, 4> magic{0x7F, 'E', 'L', 'F'};
    if (std::memcmp(h.data(), magic.data(), magic.size()) != 0) return false;
    const std::uint16_t machine = static_cast<std::uint16_t>(h[18] | (h[19] << 8));
    return h[4] == 2 /*ELFCLASS64*/ && machine == 0xB7 /*EM_AARCH64*/;
}

bool FingerprintsMatch(std::uintptr_t base, std::string* why) {
    for (const auto& fp : cfg::kFingerprints) {
        std::array<std::uint8_t, 16> got{};
        if (!mem::ReadMemory(base + fp.rva, got.data(), got.size())) {
            if (why) *why = std::string("cannot read fingerprint ") + fp.name;
            return false;
        }
        if (got != fp.bytes) {
            if (why) *why = std::string("fingerprint mismatch at ") + fp.name;
            return false;
        }
    }
    return true;
}

bool EndsWith(const std::string& s, const char* suffix) {
    const std::size_t n = std::strlen(suffix);
    return s.size() >= n && s.compare(s.size() - n, n, suffix) == 0;
}

}  // namespace

std::optional<std::uintptr_t> FindValidatedBase(std::string* why) {
    const auto maps = mem::ReadMaps();
    std::string lastReason = "no candidate image found in /proc/self/maps";

    // Pass 1: a mapping named libil2cpp.so at file offset 0.
    for (const auto& m : maps) {
        if (m.offset == 0 && EndsWith(m.path, "/libil2cpp.so") && HasElfAarch64Header(m.start) &&
            FingerprintsMatch(m.start, &lastReason)) {
            return m.start;
        }
    }
    // Pass 2: this game ships libil2cpp inside a packed container, so the decrypted image may be
    // anonymous or carry another name. Accept any readable region that starts with an AArch64 ELF
    // header and passes every fingerprint.
    for (const auto& m : maps) {
        if (!m.readable || m.offset != 0 || (m.end - m.start) < 0x1000) continue;
        if (EndsWith(m.path, "/libil2cpp.so")) continue;
        if (HasElfAarch64Header(m.start) && FingerprintsMatch(m.start, &lastReason)) return m.start;
    }
    if (why) *why = lastReason;
    return std::nullopt;
}

Il2cppApi Bind(std::uintptr_t base) {
    Il2cppApi a;
    a.base = base;
    a.getGameManager = reinterpret_cast<Il2cppApi::GetGameManagerFn>(base + cfg::Rva_GameManager_Get.v);
    a.awesomeGet = reinterpret_cast<Il2cppApi::AwesomeGetFn>(base + cfg::Rva_AwesomeInt_Get.v);
    a.awesomeSet = reinterpret_cast<Il2cppApi::AwesomeSetFn>(base + cfg::Rva_AwesomeInt_Set.v);
    return a;
}

std::optional<Wallet> LocateWallet(const Il2cppApi& api, std::string* why) {
    auto fail = [&](const char* m) -> std::optional<Wallet> {
        if (why) *why = m;
        return std::nullopt;
    };

    const auto gm = reinterpret_cast<std::uintptr_t>(api.getGameManager(nullptr));
    if (!mem::IsPlausiblePointer(gm)) return fail("GameManager.Get() returned an implausible pointer");

    std::uint64_t data = 0;
    if (!mem::ReadMemory(gm + cfg::FieldOff_GameManager_data.v, &data, sizeof data))
        return fail("cannot read GameManager.data");
    if (!mem::IsPlausiblePointer(data)) return fail("GameManager.data is null or implausible (not logged in yet?)");

    Wallet w;
    w.heart = static_cast<std::uintptr_t>(data + cfg::FieldOff_PlayerData_heart.v);
    w.gold = static_cast<std::uintptr_t>(data + cfg::FieldOff_PlayerData_gold.v);
    w.cash = static_cast<std::uintptr_t>(data + cfg::FieldOff_PlayerData_cash.v);

    std::array<std::uint8_t, 16> probe{};  // sizeof(AwesomeInt) in the dump is 0xD; read 16 to stay in-object
    for (const std::uintptr_t f : {w.heart, w.gold, w.cash}) {
        if (!mem::ReadMemory(f, probe.data(), probe.size())) return fail("an AwesomeInt field is not readable");
    }
    return w;
}

std::optional<std::int32_t> ReadAwesome(const Il2cppApi& api, std::uintptr_t field) {
    std::array<std::uint8_t, 16> probe{};
    if (!mem::ReadMemory(field, probe.data(), probe.size())) return std::nullopt;
    const std::int32_t v = api.awesomeGet(reinterpret_cast<void*>(field), nullptr);
    if (v < 0) return std::nullopt;  // a negative currency is not plausible
    return v;
}

bool WriteAwesome(const Il2cppApi& api, std::uintptr_t field, std::int32_t value) {
    if (value < 0) return false;
    std::array<std::uint8_t, 16> probe{};
    if (!mem::ReadMemory(field, probe.data(), probe.size())) return false;
    api.awesomeSet(reinterpret_cast<void*>(field), value, nullptr);
    return true;
}

}  // namespace kgc
