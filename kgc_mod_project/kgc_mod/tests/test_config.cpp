#include <cassert>
#include <climits>
#include <cstdio>

#include "ConfigParser.hpp"

int main() {
    {
        auto r = kgc::ParseConfig("# c\ngold=123\ncash = 5\nheart=30\nfreeze_gold=1\nrev=7\n");
        assert(r.errors.empty());
        assert(r.config.gold == 123 && r.config.cash == 5 && r.config.heart == 30);
        assert(r.config.freezeGold && !r.config.freezeCash && !r.config.freezeHeart);
        assert(r.config.rev == 7);
    }
    {
        auto r = kgc::ParseConfig("gold=-1\ncash=2147483648\nheart=abc\nfreeze_cash=2\nbogus=1\nnoequals\n");
        assert(r.errors.size() == 6);
        assert(!r.config.gold && !r.config.cash && !r.config.heart && !r.config.freezeCash);
    }
    {
        auto r = kgc::ParseConfig("gold=2147483647\r\nrev=-3");
        assert(r.errors.empty());
        assert(r.config.gold == INT32_MAX && r.config.rev == -3);
    }
    {
        auto r = kgc::ParseConfig("");
        assert(r.errors.empty() && !r.config.gold && !r.config.rev);
    }
    std::puts("config tests passed");
    return 0;
}
