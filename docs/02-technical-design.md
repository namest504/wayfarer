# 02 · Technical Design — UE5 / C++ / Networked Co-op

> The "설계". How the game in `docs/01` is built in Unreal Engine 5.5 with C++,
> with **online co-op as a first-class constraint from day one**.

---

## 1. Tech choices & rationale

| Decision | Choice | Why |
|---|---|---|
| Engine | **Unreal Engine 5.5** | User choice; best-in-class for 3D + built-in networking |
| Language | **C++ for systems, Blueprint for content** | UE best practice. Pure-C++-only is an anti-pattern; BP for composition/iteration, C++ for logic, movement, networking |
| Networking | **Server-authoritative client-server**, dedicated + listen | Cheat-resistant, standard UE model; dedicated server → k8s |
| Sessions | **EOS (Epic Online Services)** | Free, no Steam dependency, cross-platform |
| Input | **Enhanced Input** | The modern UE input system (already wired in scaffold) |
| Large world | **World Partition** + Level Instances + Data Layers | Streams a big open world without manual sublevels |
| UI | **UMG + MVVM (ModelViewViewModel)** | Clean separation for the data-heavy Atlas UI |
| Abilities | **Gameplay Tags + custom component (v1)**; GAS later | GAS is powerful but heavy; start simple, migrate if needed |
| Source control | **Git + Git LFS** | Already configured; LFS mandatory for binary assets |

---

## 2. Networking model (read this first)

**Golden rule: the server is the authority.** Clients send *intent* (input, interaction
requests); the server validates, mutates state, and replicates results.

```
        ┌─────────────────────────── Server (host or dedicated) ───────────────────────────┐
        │  AWayfarerGameMode (spawn/rules, server-only)                                      │
        │  AWayfarerGameState (replicated: time-of-day, region states, shared discoveries)   │
        │  per player: AWayfarerPlayerState (name, charted%, abilities)                      │
        │  authoritative Pawns, Discoverable actors                                          │
        └───────────────▲───────────────────────────────────────────────┬──────────────────┘
                        │  RPC: ServerRequestInteract(), etc.            │  replicated state +
                        │                                                ▼  multicast events
        ┌───────────────┴──────────┐                      ┌──────────────────────────────────┐
        │ Client A (owning pawn:    │   ... up to 4 ...    │ Client B                          │
        │ predicted movement)       │                      │                                   │
        └──────────────────────────┘                      └───────────────────────────────────┘
```

### Replication responsibilities
| Class | Exists on | Replicates |
|---|---|---|
| `AWayfarerGameMode` | **Server only** | n/a (never on clients) |
| `AWayfarerGameState` | Server + all clients | **World seed + generated world manifest**, time of day, weather, **session-shared discovered nodes**, charted % |
| `AWayfarerPlayerState` | Server + all clients | Player name, unlocked abilities, personal charted % |
| `AWayfarerCharacter` | Server + all clients | Movement (engine-handled), traversal state, stamina (to owner + sim proxies as needed) |
| `ADiscoverableActor` | Server + all clients | `bDiscovered` + who/when; drives multicast reveal |

### Discovery flow (example: activating a Beacon)
1. Client traces an interactable → calls `ServerRequestInteract(Beacon)` (a `Server` RPC).
2. Server validates distance/state → sets `Beacon.bDiscovered = true` (replicated).
3. Server updates `GameState` shared discovery set → replicates to all.
4. `OnRep_Discovered` on each client plays the reveal VFX + updates each player's Atlas UI.

> **Why server-authoritative even for a PvE game?** It makes co-op state consistent (no
> "I see it discovered, you don't" splits) and is the path of least resistance in UE —
> the engine's whole replication system assumes it.

### ⚠️ The hard part — networked custom movement
Climb/glide as **custom movement modes** require client-prediction support, the single
trickiest area of UE networking. Plan:
- **v1 (slice):** implement climb/glide via `UCharacterMovementComponent` subclass using the
  **Saved Move / prediction** pattern (`FSavedMove_Character` + `FNetworkPredictionData_Client`),
  keeping inputs to compressed flags. Start with **glide** (simpler: modified gravity/air
  control) before **climb** (surface-relative).
- **Fallback if prediction proves too costly for the slice:** gate climb/glide behind
  `bAllowClientSideMovement` style replicated state with light server correction, accepting
  minor rubber-banding, and revisit prediction post-slice.
- Keep traversal **deterministic from input** so prediction stays tractable.

---

## 3. C++ class architecture

Scaffolded now (✅) vs. planned (⬜):

```
Source/Wayfarer/
├─ Wayfarer.Build.cs / *.Target.cs (Game/Editor/Server)   ✅
├─ Wayfarer.h/.cpp                  (module)               ✅
│
├─ Core/
│  ├─ WayfarerGameMode.h/.cpp       (server spawn/rules)   ✅
│  ├─ WayfarerGameState.h/.cpp      (replicated world)     ⬜ Phase 2
│  ├─ WayfarerPlayerState.h/.cpp    (per-player repl.)     ⬜ Phase 2
│  └─ WayfarerPlayerController.h/.cpp (input ctx, UI)      ⬜ Phase 1
│
├─ Character/
│  ├─ WayfarerCharacter.h/.cpp      (pawn, camera, input)  ✅
│  ├─ WayfarerMovementComponent.h/.cpp (climb/glide CMC)   ⬜ Phase 1
│  └─ StaminaComponent.h/.cpp       (replicated resource)  ⬜ Phase 1
│
├─ Generation/                                            ⬜ Phase 2
│  ├─ WorldGenerator.h/.cpp         (AActor, server-only orchestrator)
│  ├─ WorldManifest.h               (FWorldManifest — replicated result data)
│  ├─ MacroLayout.h/.cpp            (Poisson-disk placement + traversal graph)
│  ├─ LockAndKeySolver.h/.cpp       (gate placement + solvability check)
│  ├─ ContentPlacer.h/.cpp          (beacons/vistas/lore distribution)
│  ├─ IslandChunkDataAsset.h        (UPrimaryDataAsset: prefab variants)
│  └─ RegionBiomeDataAsset.h        (biome parameter sets)
│
├─ Atlas/
│  ├─ AtlasSubsystem.h/.cpp         (UWorldSubsystem)      ⬜ Phase 3
│  ├─ AtlasComponent.h/.cpp         (per-player interface) ⬜ Phase 3
│  └─ RegionDataAsset.h             (UPrimaryDataAsset)    ⬜ Phase 3
│
├─ Discoverables/
│  ├─ DiscoverableActor.h/.cpp      (base + IDiscoverable) ⬜ Phase 3
│  ├─ Beacon.h/.cpp                                        ⬜ Phase 3
│  ├─ Vista.h/.cpp                                         ⬜ Phase 3
│  ├─ LoreEcho.h/.cpp                                      ⬜ Phase 4
│  └─ AbilityShrine.h/.cpp          (grants traversal)     ⬜ Phase 4
│
├─ Interaction/
│  ├─ InteractionComponent.h/.cpp   (trace + ServerRPC)    ⬜ Phase 3
│  └─ IInteractable.h               (interface)            ⬜ Phase 3
│
└─ Save/
   └─ WayfarerSaveGame.h/.cpp       (USaveGame)            ⬜ Phase 3
```

### Key design notes
- **Subsystems for global state:** `UWorldSubsystem` for per-world Atlas state;
  `UGameInstanceSubsystem` for session/save plumbing that survives level loads. Avoids
  singletons and is replication-friendly via the GameState.
- **Components over inheritance:** stamina, interaction, atlas are `UActorComponent`s so
  they compose onto character/actors cleanly.
- **Interfaces:** `IInteractable`, `IDiscoverable` decouple systems from concrete classes.
- **Data-driven content:** regions, beacons, lore live in `UPrimaryDataAsset` / `UDataTable`
  so designers add content without code. `Gameplay Tags` identify abilities/states/regions.
- **Abilities (v1):** a `UAbilityComponent` holding a `FGameplayTagContainer` of unlocked
  traversal powers (`Ability.Traversal.Glide`, `.Climb`, `.Grapple`). Movement component
  checks tags before allowing a mode. Migrate to **GAS** only if ability complexity grows.

---

## 4. Procedural world generation

The world is **generated at runtime from a seed**, never authored by hand. This is the spine
of the project — it must be **deterministic and server-authoritative** from day one.

### 4.1 Determinism model for co-op (the critical decision)
**Server generates → replicate a compact world manifest → every client builds it identically.**

1. The **server** picks a `Seed` (int32) — stored in `GameState` (replicated) and in the save.
2. The server runs the generator → produces `FWorldManifest`: a compact list of islands
   (transform + chunk-type + biome), the traversal-graph edges, and discoverable placements.
   This is **kilobytes of data, not geometry**.
3. The manifest replicates to all clients; each client instantiates the **same modular
   prefabs** from it → a byte-identical world, with **no dependence on cross-machine float
   determinism**.
4. The seed is retained for reproducibility/debug and so a save regenerates the same world.

> **Why manifest, not seed-only?** Replicating just the seed and re-running the generator on
> every client requires bit-exact float results across machines/compilers — notoriously
> fragile. Replicating the *result* (explicit placements) is robust and cheap. Regardless,
> use UE's **`FRandomStream`** (seedable, deterministic) for ALL randomness — never `rand()`.

### 4.2 Generation pipeline (stages)
1. **Macro layout** — place floating-island nodes in the sky volume via Poisson-disk /
   jittered-grid sampling (even spacing, no overlap). `FRandomStream`-driven.
2. **Traversal graph** — connect nodes (Delaunay → MST for guaranteed connectivity, plus a
   few extra edges for loops/shortcuts). Tag each edge with the ability it needs
   (gap → glide, wall → climb, far → grapple).
3. **Lock-and-key solver** — assign ability gates so the critical path requires abilities in
   the intended order; place each **Ability Shrine *before*** the gate it opens; run a
   reachability check from spawn. **Reject & re-roll** any layout that fails solvability or
   quality metrics (dead-end ratio, spread, gate spacing).
4. **Biome stamping** — assign biome params (palette, prefab set, density, weather) to node
   clusters. The starter cluster uses constrained "safe start" params (fully generated, but
   guaranteed gentle — honoring "no pre-made maps").
5. **Content placement** — distribute Beacons (fast-travel coverage), Vistas (highest nodes),
   Lore Echoes, and caches at valid graph nodes per density rules.
6. **Realization** — instantiate modular **island-chunk prefabs** per node, then run seeded
   **UE PCG** graphs for foliage/rock/ruin scatter on each island.

> **Why modular prefabs + PCG, not runtime mesh terrain (marching cubes/voxels)?** Prefab
> assembly is far more shippable, art-directable, and reliable while still fully procedural.
> Voxel/marching-cubes terrain is a possible *later* upgrade — explicitly out of slice scope.

### 4.3 Streaming & persistence of generated content
- Generated islands are discrete actors → stream by distance with a per-player streaming
  source. (World Partition's runtime hash can manage runtime-spawned actors; validate early.)
- **Authoritative discovery lives in `GameState`**, keyed by stable node IDs from the
  manifest — so a discovered node stays discovered even when its cell isn't streamed for a
  given client, and survives save/load.
- `Config/DefaultEngine.ini`'s default map (`L_Hub`) is a thin **bootstrap level**: it spawns
  the `WorldGenerator`, which builds the world; it is not itself the content.

---

## 5. Save / persistence

- `UWayfarerSaveGame : USaveGame` holds: **the world seed** (so the same archipelago
  regenerates), discovered node IDs, charted %, unlocked abilities, last position, cosmetics,
  world time. Persisting the seed — not the geometry — keeps saves tiny.
- **Co-op ownership:** the **host/server** owns the *session/world* save (shared discoveries,
  world state). Each player additionally keeps a **personal** profile (abilities, personal
  charted %) so they carry progress across different hosts.
- Save via the GameInstance subsystem; async to avoid hitches. Autosave on Beacon activation
  + region transition.

---

## 6. Dedicated server & deployment (k8s synergy)

The dedicated server target (`WayfarerServer.Target.cs` ✅) builds a **headless** binary —
no GPU, modest RAM — which fits your existing self-hosted Kubernetes setup.

**Pipeline (Phase 5):**
1. `RunUAT BuildCookRun -server -noclient -platform=Linux` → cooked Linux server build.
2. Containerize: a slim base image + the cooked server + a startup script
   (`WayfarerServer L_Hub -log -port=7777`).
3. Deploy to k8s: a `Deployment`/`StatefulSet` per game session or a small fleet behind a
   simple matchmaker; expose UDP 7777 (NodePort/LB). Reuse your Reverie/Benefit-Radar
   `nip.io` ingress patterns where applicable (note: game traffic is UDP, not HTTP).
4. EOS handles session discovery; clients connect to the advertised server address.

> This is a strong portfolio differentiator: *"UE5 dedicated game server, containerized,
> orchestrated on self-hosted k8s."* Reuses skills you already have.

---

## 7. Performance plan (iGPU-aware)

- Dev scalability Low/Med; Lumen + Nanite **off** during dev (pre-set in `DefaultEngine.ini`).
- Stylized assets, aggressive LODs/culling, baked or simple dynamic lighting for dev.
- Target 1080p, 30+ fps in editor; real optimization pass on discrete-GPU hardware.
- Server tick capped at 30 Hz (`NetServerMaxTickRate`) for dev-machine sanity.
- Profile with `stat unit`, `stat game`, `stat net`; Unreal Insights for deeper dives.

---

## 8. Testing strategy

- **Automation/Functional tests** for pure systems (stamina math, charted-% calc, save
  round-trip, ability gating). UE Automation framework.
- **Generator solvability test (high priority):** generate the world across **N seeds** and
  assert every result is fully connected *and* completable under the lock-and-key gate order.
  This is the safety net that makes "random but always beatable" trustworthy.
- **Determinism test:** build the manifest on a server, replicate to a sim client, assert the
  instantiated worlds match node-for-node.
- **Networked play tests** every phase: PIE with 2–4 players, listen + dedicated.
- **Gauntlet** (later) for automated multiplayer smoke tests.
- Manual traversal feel passes — movement quality is judged by hand, not asserts.

---

## 9. Coding conventions

- Follow **Epic's C++ coding standard** (PascalCase types with `A`/`U`/`F`/`E`/`I` prefixes,
  `b` for bools, `TObjectPtr` for UPROPERTY object refs).
- Reflection-exposed members use `UPROPERTY`/`UFUNCTION` with explicit replication
  specifiers (`Replicated`, `ReplicatedUsing=OnRep_X`); implement `GetLifetimeReplicatedProps`.
- Server RPCs validated with `_Validate`; never trust client input.
- One class per file; folder = subsystem (see §3).
