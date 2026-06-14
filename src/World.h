// Procedurally generated floating-island world. Engine-agnostic data; rendering lives
// elsewhere so this can be generated & tested headless.
#pragma once
#include "raylib.h"
#include <vector>
#include <cstdint>

struct Island
{
    Vector3 pos;
    float radius;
    float height;
    Color color;
};

class World
{
public:
    // Build `count` islands deterministically from `seed`.
    void Generate(uint64_t seed, int count);

    const std::vector<Island>& Islands() const { return islands; }
    uint64_t Seed() const { return seed; }

private:
    uint64_t seed = 0;
    std::vector<Island> islands;
};
