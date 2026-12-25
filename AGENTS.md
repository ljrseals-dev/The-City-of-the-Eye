# Agent instructions — City of the Eye

## Ground truth
- Treat GitHub `main` as the baseline and preserve its history.
- Work only on the supplied feature branch and checkout.
- Do not rewrite history, force-push, or modify unrelated repositories.
- Preserve the locked narrative tone and the source-of-truth role of `narrative/WORLD_BIBLE.md` and the narrative cards.

## Objective
Finish a real playable game, not just its build scaffolding. Start with Module 1 — Outer Circuit Gate as a complete playable vertical slice, then continue all phases in `docs/BUILD_PLAN.md`.

## First vertical-slice acceptance
- Real player input and a visible playable presentation.
- Fixed-step, deterministic marble simulation.
- Collision response using the authored scene geometry.
- Reachable goal trigger and explicit loss condition.
- Restart restores a clean initial state.
- Deterministic replay from explicit seed and input log.
- Automated tests must drive the real runtime through win, loss, restart, and replay.
- Offline-first; no telemetry.

## Constraints
- Do not call the current 2D scene a finished 3D level.
- Do not treat the existing smoke executable as a playable game.
- Do not pass acceptance by deleting, skipping, weakening, or replacing gates with source-presence checks.
- Do not claim tests ran unless the exact commands ran and passed.
- Keep dependencies pinned and document their licenses. Avoid introducing an unreviewed engine or large dependency tree as a shortcut.
- Every gameplay system needs meaningful tests; preserve deterministic behavior and the existing tone contract.
