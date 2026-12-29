#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

struct CacheLine {
    bool valid = false;
    std::uint64_t tag = 0;
    std::uint64_t lastUsed = 0;
};

struct CacheStats {
    std::uint64_t accesses = 0;
    std::uint64_t hits = 0;
    std::uint64_t misses = 0;
    std::uint64_t evictions = 0;
};

class Cache {
public:
    Cache(std::size_t numSets,
          std::size_t numWays,
          std::size_t lineSize);

    bool access(std::uint64_t address);

    const CacheStats& getStats() const;

    double getHitRate() const;

    void reset();

private:
    std::size_t numSets;
    std::size_t numWays;
    std::size_t lineSize;

    std::uint64_t clock = 0;

    std::vector<std::vector<CacheLine>> sets;

    CacheStats stats;
};
