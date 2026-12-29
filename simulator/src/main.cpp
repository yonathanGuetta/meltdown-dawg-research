#include "Cache.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    constexpr std::size_t sets = 4;
    constexpr std::size_t ways = 2;
    constexpr std::size_t lineSize = 64;

    Cache cache(sets, ways, lineSize);

    const std::vector<std::uint64_t> addresses = {
        0x0000,
        0x0040,
        0x0000,
        0x0040,
        0x0100,
        0x0000,
        0x0200,
        0x0100
    };

    std::cout
        << "================================\n"
        << " BASELINE CACHE SIMULATOR\n"
        << "================================\n"
        << "Policy: LRU\n"
        << "Sets: " << sets << '\n'
        << "Ways: " << ways << '\n'
        << "Line size: " << lineSize << " bytes\n"
        << "Capacity: "
        << sets * ways * lineSize
        << " bytes\n\n";

    for (const auto address : addresses) {
        const bool hit = cache.access(address);

        std::cout
            << "Access 0x"
            << std::hex << std::setw(4)
            << std::setfill('0') << address
            << std::dec << std::setfill(' ')
            << " -> "
            << (hit ? "HIT" : "MISS")
            << '\n';
    }

    const auto& stats = cache.getStats();

    std::cout
        << "\n========== RESULTS ==========\n"
        << "Accesses:  " << stats.accesses << '\n'
        << "Hits:      " << stats.hits << '\n'
        << "Misses:    " << stats.misses << '\n'
        << "Evictions: " << stats.evictions << '\n'
        << "Hit rate:  "
        << std::fixed << std::setprecision(2)
        << cache.getHitRate() << "%\n"
        << "=============================\n";

    return 0;
}
