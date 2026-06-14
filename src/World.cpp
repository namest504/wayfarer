#include "World.h"
#include "Rng.h"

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
        isl.radius = rng.range(6.f, 24.f);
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
