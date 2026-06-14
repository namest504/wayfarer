# 00 · Setup & Environment

This is the **only blocker** between "everything planned & scaffolded" and "code that
compiles." It needs your Epic account, so it's yours to run.

---

## 0. Hardware reality (this machine)

| Component | This machine | UE5 wants | Verdict |
|---|---|---|---|
| CPU | 8-core Ryzen | 6+ cores | ✅ fine |
| RAM | 15 GB | 32 GB recommended (16 GB min) | ⚠️ editor will be sluggish; close other apps |
| GPU | AMD Radeon Vega 6 (**integrated**) | Discrete GPU (RTX/RX) | ⚠️ editor runs; **Lumen/Nanite off for dev** |
| Disk | 334 GB free | ~100 GB for engine + project | ✅ fine |

**What this means in practice:**
- Develop with **Scalability = Low/Medium**, software/no global illumination, Nanite off
  (already pre-set in `Config/DefaultEngine.ini`). Use a **stylized** art direction — it
  looks intentional, ages well, and is far kinder to an iGPU than photoreal.
- The **dedicated server is headless** (no rendering) → it runs fine here and on your
  **k8s cluster**. So multiplayer's heavy lifting sidesteps the GPU entirely.
- For final lighting bakes, packaged-build perf testing, and any showcase capture, plan
  to use a machine with a discrete GPU. Not needed to *develop*.

---

## 0.5 Machine topology (decided)

Gameplay runs on a **Windows machine**, so the constraints above mostly don't bite:

| Machine | Role | UE5 needed? |
|---|---|---|
| **Windows PC** (discrete GPU) | **Primary: develop + play.** Lumen/Nanite are back on the table here. | ✅ Yes — install via Epic Launcher (easiest) or source |
| **This Linux box** (Vega 6 iGPU) | Code/repo (Claude edits here) + later the **dedicated server** | Optional — only to compile-verify locally |

**Workflow:** code is edited here on Linux in git → `git pull` on Windows → build & play in
the Windows editor. The Linux **dedicated server** for k8s can be **cross-compiled from the
Windows UE5 install** (Linux cross-compile toolchain) — so a heavy Linux engine build is
**not required**.

**Why I (Claude) can't just download UE5 here:**
- Epic's CDN (`cdn.unrealengine.com`) returns **403** from this sandbox — network egress is
  allowlisted to GitHub only, so the binary can't be fetched here.
- The source repo `EpicGames/UnrealEngine` is **private**; this machine's GitHub account has
  **no access (404)** until you link GitHub↔Epic.
- **The single unlock = link GitHub to Epic** (§1.0). After that I *can* clone the source
  here for compile-verification + the dedicated-server build.

---

## 1.0 One-time: link GitHub ↔ Epic (account step, not CLI-able)

**Only needed for the source build (§1.1/§1.2 source) or for Claude to pull the engine on
Linux.** If you just install the Windows launcher binary (§1.1, recommended), you can SKIP
this — the launcher only needs an Epic login.

1. **Epic account ready** — log in at https://www.epicgames.com, email verified.
2. **Connect GitHub on Epic:** https://www.epicgames.com/account/connections → **Accounts**
   tab → find **GitHub** → **Connect** → log in as `namest504` → **Authorize Epic Games**.
   The GitHub row should now read **Connected**.
3. **Accept the org invite (the easily-missed step):** connecting auto-sends a GitHub
   invitation to the **@EpicGames** org — you must accept it. Any of:
   - Email "EpicGames has invited you to join…" → **Join EpicGames**, or
   - https://github.com/EpicGames → yellow banner → **View invitation → Join**, or
   - GitHub notifications.
4. **Verify** (may take a few minutes to propagate):
   ```bash
   gh api repos/EpicGames/UnrealEngine --jq .full_name   # prints "EpicGames/UnrealEngine" on success
   ```

**Gotchas:** GitHub **2FA must be enabled** to join the EpicGames org
(https://github.com/settings/security); the GitHub email must be verified or no invite
arrives; if still 404 after accepting, wait 5–10 min and re-run the verify command.

## 1.1 Install on Windows — primary (where you play)

Fastest path to actually playing — engine via the launcher:
```powershell
winget install --id EpicGames.EpicGamesLauncher
# launch it → sign in → "Unreal Engine" tab → Install 5.5
```

Full-CLI alternative (source build; after §1.0, needs Visual Studio 2022 + ~100 GB):
```powershell
git clone -b 5.5 git@github.com:EpicGames/UnrealEngine.git
cd UnrealEngine; .\Setup.bat; .\GenerateProjectFiles.bat
msbuild UE5.sln /p:Configuration="Development Editor" /p:Platform=Win64
```

## 1.2 Install on Linux — optional (compile-verify / dedicated server)

The binary CDN is blocked from this box, so Linux is **source-only** (after §1.0). The
15 GB RAM **will OOM during linking** — add swap first:
```bash
sudo fallocate -l 32G /swapfile && sudo chmod 600 /swapfile && sudo mkswap /swapfile && sudo swapon /swapfile
git clone -b 5.5 git@github.com:EpicGames/UnrealEngine.git ~/UnrealEngine
cd ~/UnrealEngine && ./Setup.sh && ./GenerateProjectFiles.sh && make   # ~100 GB, several hours
```
> Skip this entirely if you only want to play: build the Linux **dedicated server** later by
> cross-compiling from the Windows engine install instead.

---

## 2. Wire this project to the engine

From the project root (`/home/lim/code/wayfarer`):

```bash
# Point the project at your engine install and generate makefiles/IDE files
~/UnrealEngine/Engine/Build/BatchFiles/Linux/GenerateProjectFiles.sh \
    -project="$PWD/Wayfarer.uproject" -game -engine

# Build the editor target
~/UnrealEngine/Engine/Build/BatchFiles/Linux/Build.sh \
    WayfarerEditor Linux Development -project="$PWD/Wayfarer.uproject"

# Launch the editor with this project
~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor "$PWD/Wayfarer.uproject"
```

> If `EngineAssociation` prompts on open, point it at `~/UnrealEngine`. On Linux you can
> also just always launch via the explicit `UnrealEditor <uproject>` path above.

### Enable Git LFS before adding any art

```bash
sudo apt-get install -y git-lfs   # if missing
cd /home/lim/code/wayfarer && git lfs install
# .gitattributes already routes *.uasset/*.umap/art/audio through LFS
```

---

## 3. Test multiplayer locally

UE has built-in PIE (Play In Editor) multiplayer — no servers needed to start:

- In the editor toolbar ▸ **Play** dropdown ▸ set **Number of Players = 2**, **Net Mode = Play As Listen Server**.
- Hit Play → two windows, one hosting. This is the fastest co-op iteration loop.

For dedicated-server testing (closer to production / k8s):
```bash
# Build the dedicated server target
~/UnrealEngine/Engine/Build/BatchFiles/Linux/Build.sh \
    WayfarerServer Linux Development -project="$PWD/Wayfarer.uproject"
# Run server headless on a map, then connect a client with `open <ip>` in the console.
```

> ⚠️ Running a server + 2 clients on 15 GB RAM is tight. Prefer **PIE listen server** for
> daily work; use the dedicated server when validating networking/deploy specifically.

---

## 4. Definition of "unblocked"

You're ready for Phase 1 development when:
```bash
test -x ~/UnrealEngine/Engine/Binaries/Linux/UnrealEditor && echo "engine OK"
# and the editor opens Wayfarer.uproject with the Wayfarer C++ module compiled.
```
Ping me here and I'll start implementing Phase 1 (networked character + traversal).
