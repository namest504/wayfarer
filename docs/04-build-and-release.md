# 04 · Build, CI & Release

How we turn the project into something people can download and run — and why it's heavier
than a typical web app.

---

## The catch: the builder needs the engine

Packaging a UE5 game requires a machine with **Unreal Engine (~100 GB) installed**. This
breaks the usual "free cloud CI" assumption:

- **GitHub-hosted runners can't do it** — their disk is far too small for UE5, and there's
  no official Windows UE container to drop in.
- So a Windows playable build needs a **self-hosted runner** (a machine you own with UE5).
- The **Linux dedicated server** is the exception: Epic ships official **Linux** UE
  containers, so that build *can* run in cloud CI.

| Artifact | Where it builds | Notes |
|---|---|---|
| Windows client (`.exe` + `.pak`) | Self-hosted Windows runner w/ UE5 | Your Windows PC can be the runner |
| Linux dedicated server | GitHub Actions + Epic Linux container | Feeds the k8s deploy (see `docs/02 §6`) |

> A packaged UE game is **not a single exe** — it's an executable plus a content folder,
> distributed as a zip/installer. "True auto-update" needs a small launcher/patcher; start
> with "download the latest Release zip."

---

## Dev loop vs. release builds

- **Daily development:** iterate in the **editor** (Play-In-Editor). Fast. Don't package per change.
- **Shareable milestones:** tag a version → CI packages → GitHub Release. Slow (tens of
  minutes), so reserve it for builds you actually hand to someone.

---

## Windows client release (set up, dormant until ready)

Workflow: `.github/workflows/release-windows.yml`. It triggers on a version tag and does
`BuildCookRun` → zip → GitHub Release. To activate:

1. **Register your Windows PC as a self-hosted runner** (one-time):
   repo ▸ **Settings ▸ Actions ▸ Runners ▸ New self-hosted runner ▸ Windows** → run the
   shown commands → add the label **`unreal`** when prompted.
2. Make sure UE5 is installed; set `UE_ROOT` in the workflow to your engine path.
3. Cut a release:
   ```bash
   git tag v0.1.0 && git push --tags
   ```
   → the runner packages the game and uploads `Wayfarer-v0.1.0-Win64.zip` to Releases.

> The workflow only runs on `v*` tags / manual dispatch, so it stays dormant (and free)
> until you have a runner and a build worth shipping.

---

## Linux dedicated server → k8s (later, Phase 5)

A separate workflow will build the server in Epic's Linux container, push a container image,
and deploy to your cluster — reusing your Reverie / Benefit-Radar k8s patterns. Deferred
until there's a networked build to host (`docs/03` Phase 5).

---

## Recommended path right now

1. Install UE5 on Windows once (fast editor dev loop).
2. Keep iterating via git (Claude pushes from Linux → you `git pull`, build, play).
3. When Phase 1 is playable, register the runner and tag `v0.1.0` for the first shareable build.
