# 03 · Production Roadmap

> Vertical-slice-first. Each phase has a concrete **exit criterion** — don't move on until
> it's met. Networking and procedural generation are baked in from the start, not bolted on.

**Legend:** ✅ done · 🔜 next (blocked on UE5 install) · ⬜ later

---

## Phase 0 — Bootstrap  ✅ (done now, pre-engine)
- Project scaffold: `.uproject`, modules, Game/Editor/**Server** targets, C++ character + game mode. ✅
- Config (`Default*.ini`), `.gitignore`, Git LFS (`.gitattributes`). ✅
- Docs: GDD, technical design, this roadmap. ✅
- **Exit:** `UnrealEditor Wayfarer.uproject` compiles the `Wayfarer` module and opens.
  → **Requires you to install UE5 first** (`docs/00`). Everything below starts after that.

---

## Phase 1 — Networked character & traversal  🔜
Movement is the verb; get it feeling great in multiplayer before there's a world.
- `WayfarerPlayerController`, Enhanced Input assets (Move/Look/Jump/Climb/Glide/Interact).
- 1st/3rd person camera toggle.
- `StaminaComponent` (replicated) — sprint/climb/glide drain & regen.
- `WayfarerMovementComponent : UCharacterMovementComponent`:
  - **Glide** first (modified gravity/air-control) with Saved-Move network prediction.
  - **Climb** second (surface-relative movement mode).
- Test on a simple placeholder platform level with **2–4 PIE players** (listen server).
- **Exit:** 4 networked players can run/jump/climb/glide smoothly with stamina, no visible
  desync on other clients' screens.

---

## Phase 2 — Procedural world generation  ⬜  *(the spine)*
A real world to explore — random, deterministic across co-op, always solvable.
- `WorldGenerator` (server-only) + `FWorldManifest` (replicated result).
- Pipeline: macro layout (Poisson) → traversal graph (Delaunay/MST) → **lock-and-key solver**
  → biome stamping → content placement → realization (modular island prefabs + PCG dressing).
- `FRandomStream`-only randomness; server seed → manifest → clients build identical world.
- A handful of greybox island-chunk prefabs + one biome param set (Verdant) + a safe starter.
- **Automation tests:** N-seed solvability + connectivity; server↔client determinism.
- **Exit:** host generates a world from a seed; all clients see the identical archipelago;
  automated test confirms 100% of sampled seeds are connected & completable.

---

## Phase 3 — The Atlas, discoverables & save  ⬜
The hook + the progression, wired to the generated world.
- `IInteractable` / `InteractionComponent` (client trace → server-validated RPC).
- `DiscoverableActor` base → `Beacon`, `Vista` (placed by the generator in Phase 2).
- `AtlasSubsystem` + Atlas UMG/MVVM UI: blank map, Vista reveal, Beacon fast-travel, charted %.
- **Co-op shared discovery** (server → multicast → every client's map updates).
- `WayfarerSaveGame`: persist **seed** + discoveries + abilities; autosave on Beacon/region.
- **Exit:** in 2-player co-op, one player activating a Beacon reveals it on both maps and
  enables fast travel; quit & reload regenerates the same world with progress intact.

---

## Phase 4 — Content depth & gating  ⬜
- `AbilityShrine` (grants Glide/Climb/Grapple via the lock-and-key placement).
- `LoreEcho` (modular environmental story fragments) + hidden caches.
- Tune generator: biome variety, density, vista/beacon coverage, gate spacing.
- Light environmental puzzles to open shrines/shortcuts.
- **Exit:** a full play-through of one generated biome — starter → climb/glide shrine → gated
  area → ~8 lore echoes — is completable and fun solo and in co-op.

---

## Phase 5 — Atmosphere, audio & dedicated-server deploy  ⬜
- Day/night cycle + weather (replicated via GameState); stylized lighting pass.
- Ambient + adaptive audio; discovery stingers.
- **Dedicated server → container → k8s:** `BuildCookRun -server`, containerize, deploy to
  your cluster; clients connect via EOS (or direct IP for now). Reuses your k8s experience.
- **Exit (🎯 Vertical Slice complete):** 2–4 players join a **dedicated server running on
  k8s**, explore a procedurally generated, atmospheric biome together with full traversal,
  shared Atlas, and persistence. This is the showcase milestone.

---

## Post-slice — toward the full game  ⬜
Add biomes (Stormcrags, Sunken, Frostwind) + their gate abilities; grapple traversal; EOS
matchmaking/lobby polish; cosmetics; the Observatory endgame & full lore arc; perf pass on
discrete-GPU hardware; consider GAS migration if ability complexity grows.

---

## Sequencing rationale
- **Movement before world** (P1→P2): traversal feel is the make-or-break; prove it on a
  placeholder so the generator isn't a blocker for tuning feel.
- **World before Atlas/content** (P2→P3): the Atlas reveals, beacons, and shrines are all
  *placed by the generator* — there's nothing to discover until the world exists.
- **Networking & determinism every phase:** test with multiple PIE players continuously;
  never let a single-player assumption sneak in and require a costly retrofit.
