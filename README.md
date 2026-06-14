# The Wayfarer's Atlas (working title · 방랑자의 지도)

A co-op, first/third-person **exploration** game. You and up to three friends explore a vast,
**procedurally generated** sky-archipelago left behind by a vanished Cartographers' Guild.
Your only tool is a **living, blank Atlas** — exploring is how you fill it in, and filling it
in is how you progress.

> **Genre:** Co-op exploration · **Stack:** C++17 + [raylib](https://www.raylib.com/) · **Players:** 1–4 online co-op (planned) · **Procedural** world from a seed

Built **engine-free** (no Unreal/Unity): lightweight, compiles in seconds, a ~2 MB binary,
runs on Linux and Windows. The game *design* is unchanged from the original plan — only the
tech is leaner.

---

## Build & run

Needs a C++17 compiler + CMake. raylib is fetched automatically.

```bash
# Linux deps (once):
sudo apt-get install -y cmake libgl1-mesa-dev libx11-dev libxrandr-dev \
  libxinerama-dev libxcursor-dev libxi-dev libasound2-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

./build/wayfarer                       # play (needs a display)
WAYFARER_HEADLESS=1 ./build/wayfarer   # logic-only smoke test (no display)
```
Windows: `cmake -S . -B build` then `cmake --build build --config Release` → `build\Release\wayfarer.exe`.
CI builds both and attaches binaries to a GitHub Release on each `v*` tag (see `.github/workflows/build.yml`).

**Controls:** WASD move · mouse look · Shift sprint · Space jump · ESC quit.

---

## Current state (prototype)

✅ 3D window, third-person trailing camera
✅ Player movement (walk/sprint/jump), camera-relative
✅ Procedural floating-island world from a deterministic seed (40 islands)
✅ Sim/render split → headless-testable; same seed → identical world (co-op-ready foundation)

## Layout
```
wayfarer/
├─ src/                 # game code
│  ├─ main.cpp          # window + game loop (+ --headless mode)
│  ├─ Player.{h,cpp}    # explorer movement (pure sim)
│  ├─ World.{h,cpp}     # procedural island generation
│  └─ Rng.h             # deterministic PRNG (SplitMix64)
├─ assets/              # art/audio (Git LFS)
├─ docs/                # design + technical docs
└─ CMakeLists.txt       # fetches raylib, builds `wayfarer`
```

## Docs
- `docs/00-build-and-run.md` — build, run, troubleshooting
- `docs/01-game-design-document.md` — the GDD (engine-agnostic)
- `docs/02-technical-design.md` — architecture on the raylib stack
- `docs/03-production-roadmap.md` — milestones
- `docs/04-build-and-release.md` — CI / releases
