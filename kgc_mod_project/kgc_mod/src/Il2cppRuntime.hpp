#pragma once
#include <cstdint>
#include <optional>
#include <string>

namespace kgc {

struct Il2cppApi {
    using GetGameManagerFn = void* (*)(const void* methodInfo);
    using AwesomeGetFn = std::int32_t (*)(void* self, const void* methodInfo);
    using AwesomeSetFn = void (*)(void* self, std::int32_t value, const void* methodInfo);

    std::uintptr_t base = 0;
    GetGameManagerFn getGameManager = nullptr;
    AwesomeGetFn awesomeGet = nullptr;
    AwesomeSetFn awesomeSet = nullptr;
};

struct Wallet {
    std::uintptr_t gold = 0;   // address of PlayerData.gold  (AwesomeInt)
    std::uintptr_t cash = 0;   // address of PlayerData.cash  (AwesomeInt)
    std::uintptr_t heart = 0;  // address of PlayerData.heart (AwesomeInt)
};

// Looks for the running libil2cpp image and accepts it only if every byte fingerprint of the
// pinned build matches. On failure returns nullopt and fills *why.
std::optional<std::uintptr_t> FindValidatedBase(std::string* why);

Il2cppApi Bind(std::uintptr_t base);

// GameManager.Get() -> data -> field addresses. Every pointer is checked and read back first.
std::optional<Wallet> LocateWallet(const Il2cppApi& api, std::string* why);

std::optional<std::int32_t> ReadAwesome(const Il2cppApi& api, std::uintptr_t field);
bool WriteAwesome(const Il2cppApi& api, std::uintptr_t field, std::int32_t value);

}  // namespace kgc
