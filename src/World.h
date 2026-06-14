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
    // against every island treated as a box. Mutates pos/vel; sets grounded when resting
    // on top of an island.
    void ResolveCollision(Vector3& pos, Vector3& vel, bool& grounded, Vector3 half) const;

    // True if the collider is pressed against an island side (not its top). Outputs the
    // outward wall normal (horizontal) and the contacted island's top Y (for mantling).
    bool WallContact(Vector3 pos, Vector3 half, Vector3& outNormal, float& outTopY) const;

private:
    uint64_t seed = 0;
    std::vector<Island> islands;
};
