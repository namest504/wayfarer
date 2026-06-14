# 00 · Build & Run

No engine, no account, no multi-GB download. Just a C++ compiler + CMake; raylib is fetched
automatically at configure time.

## Linux (dev machine)
```bash
# one-time deps
sudo apt-get install -y cmake pkg-config libgl1-mesa-dev libx11-dev \
  libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libasound2-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

./build/wayfarer                       # windowed (needs X11/Wayland display)
WAYFARER_HEADLESS=1 ./build/wayfarer   # logic-only: prints sim/procgen result, exits
```

## Windows (play machine)
1. Install **CMake** (`winget install Kitware.CMake`) and a compiler — **Visual Studio 2022**
   (Desktop C++) or MinGW.
2. ```powershell
   git pull
   cmake -S . -B build
   cmake --build build --config Release
   .\build\Release\wayfarer.exe
   ```

That's the whole setup. First configure takes ~30–60 s (it shallow-clones + builds raylib once);
later builds are seconds.

## Controls
WASD move · mouse look · **Shift** sprint · **Space** jump · **ESC** quit.

## Troubleshooting
- **`cmake` not found** → install it; reopen the terminal so PATH refreshes.
- **Headless run on a server** → use `WAYFARER_HEADLESS=1`; the windowed path needs a display.
- **Wayland build issues on Linux** → we force the X11 backend (`GLFW_BUILD_WAYLAND=OFF`); make
  sure the `libx*-dev` packages above are installed.
- **First configure is slow / offline** → it fetches raylib from GitHub once; needs network
  that first time, then it's cached under `build/_deps`.

## Why this stack (vs Unreal)
We moved off UE5 because the engine couldn't be built/iterated on the Linux dev box (no
binary CDN access, 100 GB source build, Windows-only editor, VS2022). raylib closes the loop:
Claude develops + compiles + headless-tests here, you build + play on Windows, and CI ships a
tiny binary to Releases on free runners. The game design is unchanged — see `docs/01`.
