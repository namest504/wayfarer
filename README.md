# The Wayfarer's Atlas (working title · 방랑자의 지도)

A co-op, first/third-person **exploration** game. You and up to three friends awaken
on a vast abandoned sky-archipelago left behind by a vanished Cartographers' Guild.
Your only tool is a **living, blank Atlas** — exploring is how you fill it in, and
filling it in is how you progress.

**Every world is procedurally generated from a seed** — no two playthroughs share a map,
and your whole party explores the same generated world together.

> **Genre:** Co-op exploration · **Engine:** Unreal Engine 5.7 (C++) · **Players:** 1–4 online co-op · **Scope:** Full game, built vertical-slice-first

---

## Pillars

1. **Traversal is the verb.** Movement feels great — run, climb, glide, grapple. The
   world rewards reading terrain, not fighting it.
2. **Discovery over combat.** No combat in v1. Tension comes from navigation, the
   environment, and mystery — which keeps scope sane and the mood serene.
3. **The world remembers — together.** Your Atlas persists and visibly fills. In co-op,
   a discovery by one player reveals it for everyone in the session.

## The unique hook — the Living Atlas

The map starts blank. Reaching a **Vista** paints in the surrounding terrain; finding a
**Beacon** unlocks fast travel; an **Ability Shrine** grants new traversal powers that
gate the next region. **Exploration *is* the progression system** — there is no XP bar,
only the map you draw.

Because the world is **procedurally generated** (deterministic & shared across the co-op
session, always lock-and-key solvable), the blank map is genuinely unknown every time —
you're charting territory no one, not even you, has seen before.

---

## Repo layout

```
wayfarer/
├─ docs/
│  ├─ 00-setup-and-environment.md   # ← START HERE: install UE5, hardware notes, build
│  ├─ 01-game-design-document.md    # 기획 — the full GDD
│  ├─ 02-technical-design.md        # 설계 — UE5/C++ architecture incl. networking
│  └─ 03-production-roadmap.md      # milestones, phases, exit criteria
├─ Source/Wayfarer/                 # C++ game module (scaffolded, builds once UE5 is installed)
├─ Config/                          # project .ini settings
├─ Content/                         # UE assets (added in-editor; tracked via Git LFS)
└─ Wayfarer.uproject
```

## Status

| Phase | State |
|---|---|
| 기획 (Game Design Document) | ✅ Done — `docs/01` |
| 설계 (Technical Design + Roadmap) | ✅ Done — `docs/02`, `docs/03` |
| Project scaffold (text files) | ✅ Done — builds the moment UE5 is installed |
| 개발 (Development) | ⏳ **Blocked on one user action: install UE5** (needs your Epic account — see `docs/00`) |

## Next step (you)

Development can't compile until Unreal Engine 5 is installed, which requires an Epic
Games account + EULA acceptance — that's the one thing I can't do for you. Follow
**`docs/00-setup-and-environment.md`**; once `UnrealEditor` exists, everything here builds.
