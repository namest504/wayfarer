# 05 · Phase 1 — Editor setup to actually play

The C++ is in. These steps create the **editor assets** the code references (Enhanced Input
+ a test level + a pawn Blueprint). Do them once in the editor on Windows, then press Play.
Estimated 15–20 min. Folder paths are suggestions.

> Why this is needed: Input Mapping Contexts, Input Actions, levels, and Blueprints are
> binary `.uasset`/`.umap` files authored in the editor — they can't be written from outside.
> The C++ exposes slots; you fill them here.

---

## 1. Input Actions  → `Content/Input/Actions/`
Right-click ▸ **Input ▸ Input Action**. Create these (set **Value Type** as noted):

| Asset | Value Type |
|---|---|
| `IA_Move` | Axis2D (Vector2D) |
| `IA_Look` | Axis2D (Vector2D) |
| `IA_Jump` | Digital (bool) |
| `IA_Sprint` | Digital (bool) |
| `IA_Crouch` | Digital (bool) |
| `IA_ToggleCamera` | Digital (bool) |

## 2. Input Mapping Context  → `Content/Input/IMC_Default`
Right-click ▸ **Input ▸ Input Mapping Context**. Add mappings:

| Action | Key | Modifiers |
|---|---|---|
| `IA_Move` | **W** | *Swizzle Input Axis Values* (YXZ) |
| `IA_Move` | **S** | *Swizzle* (YXZ) + *Negate* |
| `IA_Move` | **D** | *(none)* |
| `IA_Move` | **A** | *Negate* |
| `IA_Look` | **Mouse XY 2D-Axis** | *(add Negate on Y if look feels inverted)* |
| `IA_Jump` | **Space Bar** | — |
| `IA_Sprint` | **Left Shift** | — |
| `IA_Crouch` | **Left Ctrl** | — |
| `IA_ToggleCamera` | **V** | — |

> Move uses Swizzle so W/S drive the **Y** axis (forward) and A/D the **X** axis (right),
> matching the C++ (`Axis.Y` = forward, `Axis.X` = right).

## 3. Pawn Blueprint  → `Content/Blueprints/BP_WayfarerCharacter`
1. Right-click ▸ **Blueprint Class** ▸ expand **All Classes** ▸ pick **WayfarerCharacter** ▸ create.
2. Open it ▸ **Class Defaults** (or the component details) ▸ **Input** category ▸ assign:
   - Default Mapping Context = `IMC_Default`
   - Move/Look/Jump/Sprint/Crouch/ToggleCamera Action = the matching `IA_*`
3. (Optional) Mesh: drop a skeletal mesh on the Mesh component, or leave the capsule for greybox.
4. Compile + Save.

## 4. GameMode Blueprint  → `Content/Blueprints/BP_WayfarerGameMode`
1. Blueprint Class ▸ parent **WayfarerGameMode** ▸ create.
2. Class Defaults ▸ **Default Pawn Class = `BP_WayfarerCharacter`** (important — the C++ pawn
   has no input assets assigned, so the BP pawn must be the one that spawns).
3. Compile + Save.

## 5. Test level  → `Content/Maps/L_Hub`
1. **File ▸ New Level ▸ Basic** (has a floor + light).
2. Drag a **Player Start** into the level, a bit above the floor.
3. **World Settings ▸ GameMode Override = `BP_WayfarerGameMode`**.
4. **Save As ▸ `Content/Maps/L_Hub`** (this name matches `Config/DefaultEngine.ini`).

## 6. Play
- Toolbar **▶ Play**. You should walk (WASD), look (mouse), jump (Space), **sprint (Shift)**,
  **crouch (Ctrl)**, **toggle 1st/3rd person (V)**. Hold Shift while moving → speed up until
  stamina runs out, then it regens.
- **Multiplayer:** Play dropdown ▸ **Net Mode = Play As Listen Server**, **Number of Players = 2**
  ▸ Play. Two windows; verify the other player's character runs/sprints/crouches correctly
  on your screen (replication check).

---

## What's implemented in C++ (Phase 1, part 1)
- Networked locomotion (engine), camera boom + follow camera, Enhanced Input wiring.
- **Sprint** — replicated flag, speed change, predicted on owner + applied on proxies.
- **Stamina** — `UStaminaComponent`, server-authoritative, replicated, gates sprint.
- **Crouch** (engine-replicated) and **1st/3rd-person camera toggle** (local).

## Next (Phase 1, part 2) — after this compiles & runs
Custom **climb** + **glide** movement modes with network prediction (`UWayfarerMovementComponent`).
Held back deliberately until we can compile-iterate together — it's the most error-prone UE
networking code, and writing it blind would just generate fix-up churn.
