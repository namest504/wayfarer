// Procedurally generated floating-island world. Engine-agnostic data; rendering lives
// elsewhere so this can be generated & tested headless.
#pragma once
#include "raylib.h"
#include <vector>
#include <cstdint>

struct Island
{
    Vector3 pos;     // center
    float radius;    // full width/depth (X and Z extent)
    float height;    // full vertical extent (Y)
    Color color;
};

class World
{
public:
    // Build `count` islands deterministically from `seed`.
    void Generate(uint64_t seed, int count);

    const std::vector<Island>& Islands() const { return islands; }
    uint64_t Seed() const { return seed; }

    // Resolve an axis-aligned-box collider (half-extents `half`, centered at `pos`)
    // against every island treated as a box. Mutates pos/vel; sets grounded when the
    // collider is resting on top of an island.
    void ResolveCollision(Vector3& pos, Vector3& vel, bool& grounded, Vector3 half) const;

private:
    uint64_t seed = 0;
    std::vector<Island> islands;
};
