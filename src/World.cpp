#include "World.h"
#include "Rng.h"
#include <cmath>

void World::Generate(uint64_t s, int count)
{
    seed = s;
    islands.clear();
    islands.reserve(count);

    Rng rng(s);
    for (int i = 0; i < count; ++i)
    {
        Island isl;
        isl.pos = Vector3{ rng.range(-220.f, 220.f), rng.range(-25.f, 45.f), rng.range(-220.f, 220.f) };
        isl.radius = rng.range(8.f, 26.f);
        isl.height = rng.range(3.f, 11.f);
        isl.color = Color{
            static_cast<unsigned char>(rng.rangeInt(60, 110)),
            static_cast<unsigned char>(rng.rangeInt(130, 200)),
            static_cast<unsigned char>(rng.rangeInt(70, 120)),
            255
        };
        islands.push_back(isl);
    }
}

void World::ResolveCollision(Vector3& pos, Vector3& vel, bool& grounded, Vector3 half) const
{
    grounded = false;

    for (int iter = 0; iter < 2; ++iter)
    {
        for (const Island& isl : islands)
        {
            const Vector3 ic = isl.pos;
            const Vector3 ih{ isl.radius * 0.5f, isl.height * 0.5f, isl.radius * 0.5f };

            const float ox = (half.x + ih.x) - fabsf(pos.x - ic.x);
            const float oy = (half.y + ih.y) - fabsf(pos.y - ic.y);
            const float oz = (half.z + ih.z) - fabsf(pos.z - ic.z);

            if (ox <= 0.f || oy <= 0.f || oz <= 0.f)
            {
                continue;
            }

            if (ox <= oy && ox <= oz)
            {
                pos.x += (pos.x < ic.x) ? -ox : ox;
                vel.x = 0.f;
            }
            else if (oz <= ox && oz <= oy)
            {
                pos.z += (pos.z < ic.z) ? -oz : oz;
                vel.z = 0.f;
            }
            else
            {
                if (pos.y >= ic.y)
                {
                    pos.y += oy;
                    if (vel.y < 0.f) vel.y = 0.f;
                    grounded = true;
                }
                else
                {
                    pos.y -= oy;
                    if (vel.y > 0.f) vel.y = 0.f;
                }
            }
        }
    }
}

bool World::WallContact(Vector3 pos, Vector3 half, Vector3& outNormal, float& outTopY) const
{
    const float margin = 0.35f;
    for (const Island& isl : islands)
    {
        const Vector3 ic = isl.pos;
        const Vector3 ih{ isl.radius * 0.5f, isl.height * 0.5f, isl.radius * 0.5f };

        if (pos.y > ic.y + ih.y - 0.1f) continue;        // at/above top → that's a floor, not a wall
        if (pos.y < ic.y - ih.y - half.y) continue;       // below the island entirely

        const float dx = fabsf(pos.x - ic.x) - ih.x;      // gap from the X face (>=0 outside)
        const float dz = fabsf(pos.z - ic.z) - ih.z;

        if (dx >= -0.05f && dx <= half.x + margin && fabsf(pos.z - ic.z) < ih.z)
        {
            outNormal = Vector3{ (pos.x < ic.x) ? -1.f : 1.f, 0.f, 0.f };
            outTopY = ic.y + ih.y;
            return true;
        }
        if (dz >= -0.05f && dz <= half.z + margin && fabsf(pos.x - ic.x) < ih.x)
        {
            outNormal = Vector3{ 0.f, 0.f, (pos.z < ic.z) ? -1.f : 1.f };
            outTopY = ic.y + ih.y;
            return true;
        }
    }
    return false;
}
