#include "Controller.hpp"

#include <atomic>
#include <chrono>
#include <fstream>
#include <iterator>
#include <optional>
#include <sstream>
#include <string>
#include <thread>

#include "ConfigParser.hpp"
#include "Il2cppRuntime.hpp"
#include "KgcBuild176_0_02.hpp"
#include "Log.hpp"

namespace kgc {
namespace {

std::string ControlFilePath() {
    return std::string("/data/data/") + build176_0_02::kPackage + "/files/kgc_mod.cfg";
}

std::optional<std::string> ReadWholeFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return std::nullopt;
    std::string s((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if (s.size() > 4096) return std::nullopt;  // bound the input
    return s;
}

void ApplyOne(const Il2cppApi& api, const char* name, std::uintptr_t field, std::int32_t target) {
    const auto cur = ReadAwesome(api, field);
    if (!cur) {
        Logf("%s: read failed, skipped", name);
        return;
    }
    if (*cur == target) return;
    if (WriteAwesome(api, field, target)) Logf("%s: %d -> %d", name, *cur, target);
    else Logf("%s: write refused", name);
}

void WorkerMain() {
    using namespace std::chrono_literals;
    Logf("worker started for %s %s (code %d)", build176_0_02::kPackage, build176_0_02::kVersionName,
         build176_0_02::kVersionCode);

    std::optional<std::uintptr_t> base;
    std::string why;
    std::string lastWhy;
    for (int i = 0; i < 360 && !base; ++i) {  // up to ~3 minutes, 500 ms steps
        base = FindValidatedBase(&why);
        if (!base) {
            if (why != lastWhy) { Logf("waiting for libil2cpp: %s", why.c_str()); lastWhy = why; }
            std::this_thread::sleep_for(500ms);
        }
    }
    if (!base) {
        Logf("gave up: libil2cpp not found or not the pinned build (%s)", why.c_str());
        return;
    }
    Logf("libil2cpp validated at %p", reinterpret_cast<void*>(*base));
    const Il2cppApi api = Bind(*base);

    std::optional<std::int64_t> lastRev;
    std::string lastLocateWhy;
    bool located = false;
    std::optional<Wallet> wallet;

    for (;;) {
        std::this_thread::sleep_for(250ms);

        const auto text = ReadWholeFile(ControlFilePath());
        if (!text) continue;
        const ParseResult pr = ParseConfig(*text);
        for (const auto& e : pr.errors) Logf("config: %s", e.c_str());
        const ModConfig& c = pr.config;

        std::string lw;
        wallet = LocateWallet(api, &lw);
        if (!wallet) {
            if (lw != lastLocateWhy) { Logf("wallet unavailable: %s", lw.c_str()); lastLocateWhy = lw; }
            located = false;
            continue;
        }
        if (!located) { Logf("wallet located"); located = true; lastLocateWhy.clear(); }

        const bool newRev = c.rev && (!lastRev || *lastRev != *c.rev);
        if (c.gold && (c.freezeGold || newRev)) ApplyOne(api, "gold", wallet->gold, *c.gold);
        if (c.cash && (c.freezeCash || newRev)) ApplyOne(api, "cash", wallet->cash, *c.cash);
        if (c.heart && (c.freezeHeart || newRev)) ApplyOne(api, "heart", wallet->heart, *c.heart);
        if (newRev) lastRev = c.rev;
    }
}

}  // namespace

void StartWorker() {
    static std::atomic<bool> started{false};
    if (started.exchange(true)) return;
    std::thread(WorkerMain).detach();
}

}  // namespace kgc
