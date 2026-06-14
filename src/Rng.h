// Deterministic PRNG (SplitMix64). Same seed → same sequence on every machine,
// which is what makes procedural worlds reproducible and co-op-shareable later.
#pragma once
#include <cstdint>

struct Rng
{
    uint64_t state;

    explicit Rng(uint64_t seed) : state(seed ? seed : 0x9E3779B97F4A7C15ULL) {}

    uint64_t next()
    {
        uint64_t z = (state += 0x9E3779B97F4A7C15ULL);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }

    // [0, 1)
    float nextFloat() { return static_cast<float>(next() >> 40) * (1.0f / 16777216.0f); }

    float range(float lo, float hi) { return lo + nextFloat() * (hi - lo); }

    int rangeInt(int lo, int hi) { return lo + static_cast<int>(next() % static_cast<uint64_t>(hi - lo + 1)); }
};
