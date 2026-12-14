#include "ConfigParser.hpp"

#include <charconv>
#include <climits>
#include <string_view>
#include <system_error>

namespace kgc {
namespace {

std::string_view Trim(std::string_view s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.remove_suffix(1);
    return s;
}

bool ParseInt64(std::string_view s, std::int64_t& out) {
    if (s.empty()) return false;
    const char* first = s.data();
    const char* last = s.data() + s.size();
    std::int64_t v = 0;
    auto [ptr, ec] = std::from_chars(first, last, v);
    if (ec != std::errc{} || ptr != last) return false;
    out = v;
    return true;
}

bool ParseCurrency(std::string_view s, std::int32_t& out) {
    std::int64_t v = 0;
    if (!ParseInt64(s, v) || v < 0 || v > INT32_MAX) return false;
    out = static_cast<std::int32_t>(v);
    return true;
}

bool ParseFlag(std::string_view s, bool& out) {
    if (s == "0") { out = false; return true; }
    if (s == "1") { out = true; return true; }
    return false;
}

}  // namespace

ParseResult ParseConfig(std::string_view text) {
    ParseResult r;
    std::size_t lineNo = 0;
    while (!text.empty()) {
        ++lineNo;
        const std::size_t nl = text.find('\n');
        std::string_view line = Trim(text.substr(0, nl));
        text = (nl == std::string_view::npos) ? std::string_view{} : text.substr(nl + 1);
        if (line.empty() || line.front() == '#') continue;

        const std::size_t eq = line.find('=');
        if (eq == std::string_view::npos) {
            r.errors.push_back("line " + std::to_string(lineNo) + ": missing '='");
            continue;
        }
        const std::string_view key = Trim(line.substr(0, eq));
        const std::string_view val = Trim(line.substr(eq + 1));

        bool ok = false;
        std::int32_t i32 = 0;
        std::int64_t i64 = 0;
        bool flag = false;
        if (key == "gold")              { ok = ParseCurrency(val, i32); if (ok) r.config.gold = i32; }
        else if (key == "cash")         { ok = ParseCurrency(val, i32); if (ok) r.config.cash = i32; }
        else if (key == "heart")        { ok = ParseCurrency(val, i32); if (ok) r.config.heart = i32; }
        else if (key == "freeze_gold")  { ok = ParseFlag(val, flag); if (ok) r.config.freezeGold = flag; }
        else if (key == "freeze_cash")  { ok = ParseFlag(val, flag); if (ok) r.config.freezeCash = flag; }
        else if (key == "freeze_heart") { ok = ParseFlag(val, flag); if (ok) r.config.freezeHeart = flag; }
        else if (key == "rev")          { ok = ParseInt64(val, i64); if (ok) r.config.rev = i64; }
        else {
            r.errors.push_back("line " + std::to_string(lineNo) + ": unknown key '" + std::string(key) + "'");
            continue;
        }
        if (!ok) r.errors.push_back("line " + std::to_string(lineNo) + ": bad value for '" + std::string(key) + "'");
    }
    return r;
}

}  // namespace kgc
