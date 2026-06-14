# 03 · Production Roadmap (raylib stack)

Vertical-slice-first. Each phase has an **exit criterion**. Because we control the whole
codebase now, every phase is buildable + headless-testable on the Linux dev box.

**Legend:** ✅ done · 🔜 next · ⬜ later

---

## Phase 0 — Bootstrap ✅
- CMake + raylib (FetchContent), Linux build verified, headless smoke test passing.
- Sim/render split; deterministic RNG.
- 3rd-person camera, WASD/sprint/jump, 40 procedural islands from a seed.
- **Exit:** `cmake --build` produces a binary; `WAYFARER_HEADLESS=1` exits 0. ✅

## Phase 1 — Traversal & collision 🔜
- Capsule-vs-island collision; stand/walk on island tops; fall off edges.
- Stamina; **climb** designated surfaces; **glide** with descent + air control.
- 1st/3rd-person camera toggle; collision-aware follow camera.
- **Exit:** you can land on islands, climb one, and glide between two — solo, feels good.

## Phase 2 — Real procedural generation
- Macro layout (Poisson-disk) → traversal graph (connectivity) → **lock-and-key solver**
  (ability-gated path provably completable) → biome params → content placement.
- Islands become shaped meshes/heightfields with simple biome materials.
- **Exit:** N random seeds all generate connected, completable worlds (automated test).

## Phase 3 — The Atlas, discoverables & save
- Interaction; Beacons (fast travel), Vistas (reveal map), the Atlas map UI (raylib 2D over 3D).
- Charted %; save/load (persist **seed** + discoveries + abilities).
- **Exit:** explore → reveal map → fast-travel → quit/reload restores the same world + progress.

## Phase 4 — Online co-op
- ENet host/client; host sends seed → clients build identical world.
- Replicated player transforms + shared discoveries; client prediction for movement.
- **Exit:** 2–4 players explore the same generated world together; discoveries shared live.

## Phase 5 — Content, atmosphere & ship
- Ability shrines/gates, lore echoes, more biomes; lighting/skybox/audio polish.
- Headless **dedicated host** build → container → k8s; CI ships client binaries to Releases.
- **Exit (🎯 vertical slice):** co-op, procedural, atmospheric biome with full traversal,
  Atlas, persistence — downloadable from GitHub Releases.

## Post-slice
More biomes + abilities (grapple), matchmaking/lobby, cosmetics, the endgame & lore arc,
perf pass, art upgrade (better island meshes, foliage, shaders).

---

## Sequencing rationale
- **Collision before world** (P1→P2): traversal must feel right on simple islands before the
  generator complicates layouts.
- **World before Atlas** (P2→P3): the Atlas reveals/beacons are placed by the generator.
- **Determinism from day one** so co-op (P4) only needs to share a seed, not geometry.
- Every phase stays **headless-testable** so CI catches regressions automatically.
