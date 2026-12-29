#include "Cache.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

void check(bool condition,
           const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void testColdMiss() {
    Cache cache(4, 2, 64);

    check(!cache.access(0),
          "First access must miss");
}

void testRepeatedHit() {
    Cache cache(4, 2, 64);

    cache.access(0);

    check(cache.access(0),
          "Repeated access must hit");
}

void testSameCacheLine() {
    Cache cache(4, 2, 64);

    cache.access(0);

    check(cache.access(63),
          "Same cache line must hit");

    check(!cache.access(64),
          "Next cache line must miss");
}

void testIndependentSets() {
    Cache cache(4, 1, 64);

    cache.access(0);
    cache.access(64);

    check(cache.access(0),
          "Different sets must not conflict");

    check(cache.access(64),
          "Second set must retain its line");
}

void testLRU() {
    Cache cache(1, 2, 64);

    cache.access(0);
    cache.access(64);
    cache.access(0);
    cache.access(128);

    check(cache.access(0),
          "Recently used line must remain");

    check(!cache.access(64),
          "Least recently used line must be evicted");
}

void testStatistics() {
    Cache cache(1, 2, 64);

    cache.access(0);
    cache.access(0);
    cache.access(64);
    cache.access(128);

    const auto& stats = cache.getStats();

    check(stats.accesses == 4,
          "Incorrect access count");

    check(stats.hits == 1,
          "Incorrect hit count");

    check(stats.misses == 3,
          "Incorrect miss count");

    check(stats.evictions == 1,
          "Incorrect eviction count");

    check(std::abs(cache.getHitRate() - 25.0)
              < 0.0001,
          "Incorrect hit rate");
}

void testReset() {
    Cache cache(4, 2, 64);

    cache.access(0);
    cache.access(0);
    cache.reset();

    check(cache.getStats().accesses == 0,
          "Reset must clear statistics");

    check(cache.getHitRate() == 0.0,
          "Empty cache hit rate must be zero");

    check(!cache.access(0),
          "Reset must invalidate cache lines");
}

void testInvalidConfiguration() {
    bool rejected = false;

    try {
        Cache cache(0, 2, 64);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }

    check(rejected,
          "Invalid configuration must be rejected");
}

int main() {
    try {
        testColdMiss();
        std::cout << "[PASS] Cold miss\n";

        testRepeatedHit();
        std::cout << "[PASS] Repeated hit\n";

        testSameCacheLine();
        std::cout << "[PASS] Cache line boundaries\n";

        testIndependentSets();
        std::cout << "[PASS] Independent sets\n";

        testLRU();
        std::cout << "[PASS] LRU replacement\n";

        testStatistics();
        std::cout << "[PASS] Statistics\n";

        testReset();
        std::cout << "[PASS] Reset\n";

        testInvalidConfiguration();
        std::cout << "[PASS] Invalid configuration\n";

        std::cout << "\nAll 8 tests passed.\n";

        return 0;
    } catch (const std::exception& error) {
        std::cerr
            << "[FAIL] " << error.what() << '\n';

        return 1;
    }
}
