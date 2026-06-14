# 02 · Technical Design — C++ / raylib

How the game in `docs/01` is built **engine-free**: C++17 + raylib for windowing, rendering,
input, and audio; everything else (world gen, gameplay, eventually netcode) is ours.

> Replaces the earlier Unreal Engine design. We dropped UE5 because it couldn't be
> built/iterated on the Linux dev box. raylib lets Claude compile + headless-test here, keeps
> the binary tiny, and makes CI→Release trivial.

---

## 1. Stack & rationale

| Concern | Choice | Why |
|---|---|---|
| Language | **C++17** | User's choice; fast, portable |
| Window/render/input/audio | **raylib 5.5** (fetched via CMake) | Tiny, no install, great 3D basics, MIT/zlib |
| Math | raylib `raymath.h` | Vector/matrix helpers included |
| Build | **CMake + FetchContent** | Reproducible; pulls raylib; works in CI |
| RNG | **SplitMix64** (`src/Rng.h`) | Deterministic → reproducible worlds + co-op sync |
| Netcode (later) | **ENet** (UDP) or raw sockets | Lightweight reliable-UDP for co-op |
| Platforms | Linux (dev) + Windows (play) | Same source; CI builds both |

## 2. Core principle: simulation / rendering split

Game logic must run **without a window** so it can be built and tested on a headless box and
in CI. `Player` and `World` are pure simulation; `main.cpp` owns the raylib window and only
*reads* sim state to draw it.

```
main.cpp ──drives──► World (procgen)  ──state──► render (raylib)
            │        Player (movement)  ──state──► render
            └── WAYFARER_HEADLESS=1 → run sim only, print/verify, exit 0
```

This is why `--headless` works today and why future automated tests are easy.

## 3. Current modules (`src/`)

| File | Responsibility | Status |
|---|---|---|
| `main.cpp` | Window, game loop, camera, draw; headless mode | ✅ |
| `Player.{h,cpp}` | Explorer: pos/vel/yaw, walk/sprint/jump, camera-relative move | ✅ |
| `World.{h,cpp}` | Procedural floating islands from a seed | ✅ (basic) |
| `Rng.h` | Deterministic PRNG | ✅ |

## 4. Planned modules

- `Camera/` — 1st/3rd-person modes, collision-aware follow.
- `World/` — real generation pipeline: macro layout (Poisson) → traversal graph →
  **lock-and-key solver** (guarantees ability-gated path is solvable) → biome params →
  content placement. Islands become meshes/heightfields, not just cubes.
- `Physics/` — capsule-vs-island collision, ground/slope, climb surfaces, gliding.
- `Traversal/` — stamina, climb, glide, grapple (gates between regions).
- `Atlas/` — the map system: discovered nodes, vistas reveal, beacons/fast-travel, charted %.
- `Net/` — co-op: authoritative host + clients, state replication, shared seed (see §6).
- `Save/` — persist seed + discoveries + abilities (seed keeps saves tiny).
- `Assets/` — model/texture/audio loading (raylib `LoadModel`, `LoadTexture`, `LoadSound`).

## 5. Determinism (foundation for co-op)

All randomness goes through `Rng` (SplitMix64) seeded explicitly — never `rand()`. Same seed
⇒ identical world on every machine. Verified: two headless runs of seed `1337` produce the
same player path and island set. This is what makes a shared-world co-op feasible without
streaming geometry.

## 6. Networking plan (co-op, later)

Authoritative **host** (one player or a dedicated process) + clients over **ENet (UDP)**:
- Host picks the **seed**, sends it to clients → each generates the *same* world locally
  (cheap: send the seed, not the geometry — safe because generation is deterministic).
- Host is authority for shared state (discoveries, world events); clients send input/intent.
- Player movement: client-side prediction + host reconciliation (we control the sim, so this
  is far simpler than fighting an engine's movement system).
- A headless host build (no window) can run on the **k8s cluster** — reuses prior ops
  experience; the tiny binary containerizes trivially.

## 7. Testing

- **Headless smoke** (`WAYFARER_HEADLESS=1`) runs in CI on every push — catches build/logic breaks.
- **Determinism check** — generate N seeds, assert reproducible + (later) solvable worlds.
- Unit tests for pure logic (generation, traversal graph, save round-trip) as systems land.

## 8. Conventions
- C++17, headers paired with `.cpp`, one class/struct per concern.
- Sim code stays free of raylib *windowing* calls (math types from raymath are fine).
- Keep functions small; prefer plain data + free functions where it reads cleaner.
