# 01 · Game Design Document — The Wayfarer's Atlas

> Working title. Co-op first/third-person exploration. Built in C++ / raylib (engine-free).
> This is the "기획" — design is engine-agnostic; see `docs/02` for the tech.

---

## 1. Vision statement

> *You are the first to set foot here in a thousand years. Chart the unknown — together.*

A serene, awe-driven co-op exploration game. Up to four **Wayfarers** explore a vast
abandoned sky-archipelago, the remnants of a vanished **Cartographers' Guild**. There is
no combat. The thrill is **traversal and discovery**: cresting a ridge to a new vista,
gliding across a chasm to an island no one has charted, watching your blank Atlas fill
with the places you — and your friends — have found.

**Every world is procedurally generated from a seed — no two playthroughs share a map.**
This makes the "fill in the blank Atlas" fantasy literally true and gives the game real
replayability. Your party shares one seed, so you all explore the *same* unknown world.

**Fantasy:** the joy of being the first to map a beautiful, lost world.

---

## 2. Pillars (every feature must serve one)

1. **Traversal is the verb.** Movement is the core skill expression: run, mantle, climb
   (stamina-gated), glide, later grapple. Terrain is a puzzle you read with your body.
2. **Discovery over combat.** No enemies to fight in v1. Tension = navigation, heights,
   weather, hidden routes, and the mystery of what happened here. Keeps the tone calm and
   the scope shippable (no AI combat, balancing, or damage systems).
3. **The world remembers — together.** The Atlas is persistent and diegetic. Charting is
   the only progression. In co-op, discoveries are **shared within the session** — finding
   a Beacon lights it up on every teammate's map.

---

## 3. Core loop

```
        ┌──────────────────────────────────────────────────────┐
        │                                                        │
        ▼                                                        │
  OBSERVE a vista ──► CHOOSE a point of interest ──► TRAVERSE to it
        ▲                                                  │
        │                                                  ▼
   new vistas/routes ◄── ATLAS UPDATES ◄────────── DISCOVER
   become reachable      (reveals area,            (Vista / Beacon /
   (often gated by       unlocks fast travel,       Lore Echo / Shrine)
    a new ability)        shares to teammates)
```

**Macro loop:** fully chart a region → its Ability Shrine grants the traversal power that
unlocks the path to the *next* region (metroidvania-lite gating). Charted % is the
completion meta-goal; Lore Echoes assemble the story of the Guild's disappearance.

**Session length:** designed for 30–90 min co-op sessions; the world persists between them.

---

## 4. Mechanics

### 4.1 Movement & traversal
| Verb | Detail | Gated by |
|---|---|---|
| Walk / run / sprint | Camera-relative; sprint drains stamina | — |
| Jump / mantle | Auto-mantle low ledges | — |
| **Climb** | Grip designated climbable surfaces; drains stamina; fall if empty | Region 1 shrine |
| **Glide** | Deploy a cloak/glider; descend slowly, ride updrafts | Region 1 shrine |
| **Grapple** | Pull to anchor points; swing | Region 2 shrine |
| Updrafts / wind | Environmental traversal aids and hazards | — |

**Stamina** is the central tension resource: it gates climb/glide duration and sprint.
It regenerates when grounded/resting. No health bar in v1 beyond fall damage.

### 4.2 The Atlas (the hook)
- Opens as a full-screen diegetic map; **blank** at start.
- **Vistas:** reach a high vantage → paints in the surrounding region geometry on the map.
- **Beacons:** activate → permanent **fast-travel** anchor + reveals nearby nodes.
- **Charted %:** per-region completion meter; 100% unlocks a region reward.
- **Markers:** players can drop personal/shared pings to coordinate in co-op.
- **Co-op:** discoveries replicate to all session members in real time.

### 4.3 Discoverables
| Type | Reward | Purpose |
|---|---|---|
| **Vista** | Reveals map area | Orientation; "Ubisoft tower" but diegetic & climbed, not auto |
| **Beacon** | Fast travel + reveal | Convenience; rewards reaching far places |
| **Lore Echo** | Story fragment | Environmental narrative; collection meta-goal |
| **Ability Shrine** | New traversal power | The gates that structure the world |
| **Hidden cache** | Cosmetic (cloak dyes, etc.) | Optional reward for thorough exploration |

### 4.4 Environment systems
- **Day/night cycle** + **weather** (fog, wind, storms) — primarily atmosphere; some routes
  open only with the right wind/time (light gating, optional).
- **Hazards:** fall damage, gust zones (can throw a glider), cold zones (need shelter/movement).

### 4.5 Co-op specifics
- 1–4 players. Drop-in/drop-out friendly.
- Shared session discoveries; **personal** ability progression is mirrored so latecomers
  can be caught up (or scaled). Decision logged in tech design.
- Light cooperative traversal: two-player updraft boosts, shared grapple anchors, reviving
  a downed teammate after a bad fall (no combat death — just "winded").

---

## 5. Progression & content structure — procedurally generated

**The world is procedurally generated, not handcrafted.** Every session builds a fresh
archipelago from a **seed**. Nothing is pre-made — even the starter area is generated (with
constrained "safe start" parameters). This makes the blank-Atlas hook genuinely meaningful
(no memorizing a fixed map) and gives a "본격 게임" real long-term replayability.

**Procedural ≠ unstructured — it's still ability-gated (lock-and-key).** The generator runs
a **lock-and-key solver** over the world's traversal graph so the critical path always
requires abilities in a sane order and is **provably completable**: random layout, guaranteed
solvable. (Determinism for co-op + the solver are detailed in `docs/02 §4`.)

**Biomes are generator *inputs*, not fixed regions.** Themes become parameter sets the
generator stamps onto clusters of islands:

| Biome (generator input) | Look & feel | Typical gate ability |
|---|---|---|
| **Starter** | Constrained, gentle; tutorial cluster | climb basics, first Beacon |
| **Verdant** | Overgrown garden-islands | **Climb + Glide** |
| **Stormcrags** | Jagged windy peaks | **Grapple** / updraft mastery |
| **Sunken** | Half-submerged archive | heavy-glide; lore-dense |
| **Frostwind** | Cold heights | cold survival; endgame combo |

**No XP/levels.** Power = traversal abilities + map knowledge. Optional cosmetics reward
completionists. Story (Lore Echoes) is modular so it slots into generated nodes.

---

## 6. Art & audio direction

- **Visual:** stylized painterly / mid-poly, strong silhouettes, bold readable palettes per
  region, dramatic skies and volumetric fog. Beauty from **composition & light**, not
  polygon count. (Deliberately iGPU-friendly; see `docs/00`.)
- **UI:** the Atlas is the signature UI — hand-drawn cartographer aesthetic, ink filling in
  as you explore.
- **Audio:** ambient and adaptive; wind and environment are diegetic; music swells on
  discovery. Minimal/no voiceover — story is environmental.

---

## 7. Scope & MVP — the vertical slice

Ship the **co-op vertical slice first**, then expand region by region. The slice proves the
entire core loop end-to-end in multiplayer:

**Vertical slice contents:**
- Networked third-person character + full camera (1st/3rd toggle).
- Traversal: walk/run/jump/**climb**/**glide** + stamina, all replicated.
- The Atlas system: Vistas reveal, Beacons fast-travel, charted %, **co-op shared discovery**, save/load.
- **Procedural generator**: builds a starter cluster + one biome (**Verdant**) from a seed,
  **identical across all co-op clients** (server-replicated manifest), with the lock-and-key
  solver guaranteeing the Glide shrine is reachable and gates the rest. Modular island
  prefabs + PCG dressing; reject-and-re-roll on unsolvable layouts.
- ~1 Ability Shrine (grants Glide), ~5 Beacons, Vistas, ~8 Lore Echoes — **placed by the
  generator** at valid graph nodes, not by hand.
- Day/night + ambient audio.
- 2–4 player co-op via PIE listen server **and** a dedicated server build.

**Explicitly NOT in the slice:** combat (ever), grapple (Region 2), full region set,
character customization beyond a placeholder, matchmaking/lobby polish (direct/LAN first).

---

## 8. Risks (game-design level; technical risks in `docs/02`)

| Risk | Mitigation |
|---|---|
| Exploration feels aimless | Strong vistas/silhouettes as natural "come here" beacons; charted % as a goal |
| No combat = not enough tension | Stamina + heights + weather + traversal challenge carry it; lean into awe, not threat |
| Co-op desync ruins the magic | Server-authoritative; discoveries replicated; see tech plan |
| Generator makes unsolvable / ugly worlds | Lock-and-key solver + reachability check + reject-and-re-roll; quality metrics; modular prefabs over raw mesh gen |
| Procgen diverges across co-op clients | Server generates once; replicate the **result manifest**, not just a seed (`docs/02 §4`) |
| Scope creep ("본격 게임") | Vertical-slice-first; one biome proves the generator, then add biomes incrementally |

---

## 9. Comparables (for tone & systems reference)

*Journey* (co-op awe, no combat) · *The Witness* (diegetic discovery) ·
*Breath of the Wild* (stamina-gated climb/glide, vistas) · *Sable* (stylized exploration) ·
*Outer Wilds* (knowledge-as-progression).
