# 04 · Build, CI & Release

The thing that was hard with Unreal is trivial here: a tiny binary, built on **free** GitHub
hosted runners, attached to a Release automatically.

## CI workflow
`.github/workflows/build.yml`:
- Triggers on push to `main`, PRs, and `v*` tags.
- Matrix builds **Linux** + **Windows** via CMake (raylib fetched per run, cached deps).
- Runs the **headless smoke test** on Linux (catches logic/build breaks).
- Uploads binaries as artifacts; on a `v*` tag, attaches them to a **GitHub Release**.

## Cut a release
```bash
git tag v0.1.0
git push --tags
```
→ CI builds both platforms and publishes `wayfarer` (Linux) + `wayfarer.exe` (Windows) to the
Release. Players download and run — no install, no engine.

> Unlike the Unreal path, this needs **no self-hosted runner** and **no engine** on the
> builder — hosted runners compile raylib + our code in a couple of minutes.

## Local release-style build
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j
# binary at build/wayfarer  (build/Release/wayfarer.exe on Windows)
```

## Dedicated host on k8s (Phase 4–5)
The co-op host can build **headless** (no window) and run as a container on the existing
Kubernetes cluster. The binary is ~2 MB, so the image is tiny and starts fast — a clean reuse
of prior k8s ops experience. Clients connect over UDP (ENet).

## Auto-update (later)
"Download the latest Release" covers it for now. A small in-app updater (check Releases API →
download → swap binary) can come later if wanted.
