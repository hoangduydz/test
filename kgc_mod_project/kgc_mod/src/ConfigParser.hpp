#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace kgc {

// Control file format, one "key=value" per line, '#' starts a comment:
//   gold=123456        target value, 0..2147483647
//   cash=500
//   heart=30
//   freeze_gold=1      keep the value pinned every tick (0 or 1)
//   freeze_cash=0
//   freeze_heart=0
//   rev=7              change this number to apply gold/cash/heart once (without freeze)
struct ModConfig {
    std::optional<std::int32_t> gold;
    std::optional<std::int32_t> cash;
    std::optional<std::int32_t> heart;
    bool freezeGold = false;
    bool freezeCash = false;
    bool freezeHeart = false;
    std::optional<std::int64_t> rev;
};

struct ParseResult {
    ModConfig config;
    std::vector<std::string> errors;  // one message per rejected line; rejected lines change nothing
};

ParseResult ParseConfig(std::string_view text);

}  // namespace kgc
