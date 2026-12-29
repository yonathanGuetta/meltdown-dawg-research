#include "Cache.hpp"

#include <algorithm>
#include <stdexcept>

Cache::Cache(std::size_t numSets,
             std::size_t numWays,
             std::size_t lineSize)
    : numSets(numSets),
      numWays(numWays),
      lineSize(lineSize) {

    if (numSets == 0 ||
        numWays == 0 ||
        lineSize == 0) {
        throw std::invalid_argument(
            "Cache dimensions must be positive");
    }

    sets.resize(
        numSets,
        std::vector<CacheLine>(numWays)
    );
}

bool Cache::access(std::uint64_t address) {
    ++stats.accesses;
    ++clock;

    const auto block = address / lineSize;
    const auto setIndex = block % numSets;
    const auto tag = block / numSets;

    auto& set = sets[setIndex];

    // Search for a cache hit.
    for (auto& line : set) {
        if (line.valid && line.tag == tag) {
            ++stats.hits;
            line.lastUsed = clock;
            return true;
        }
    }

    ++stats.misses;

    // Use an empty cache line first.
    for (auto& line : set) {
        if (!line.valid) {
            line.valid = true;
            line.tag = tag;
            line.lastUsed = clock;
            return false;
        }
    }

    // The set is full: replace the LRU line.
    auto victim = std::min_element(
        set.begin(),
        set.end(),
        [](const CacheLine& a,
           const CacheLine& b) {
            return a.lastUsed < b.lastUsed;
        }
    );

    ++stats.evictions;

    victim->valid = true;
    victim->tag = tag;
    victim->lastUsed = clock;

    return false;
}

const CacheStats& Cache::getStats() const {
    return stats;
}

double Cache::getHitRate() const {
    if (stats.accesses == 0) {
        return 0.0;
    }

    return 100.0 *
        static_cast<double>(stats.hits) /
        static_cast<double>(stats.accesses);
}

void Cache::reset() {
    clock = 0;
    stats = CacheStats{};

    for (auto& set : sets) {
        for (auto& line : set) {
            line = CacheLine{};
        }
    }
}
