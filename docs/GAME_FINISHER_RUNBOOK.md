# Game Finisher — City of the Eye

## Purpose

Use `ljrseals-dev/game-finisher` as the iterative acceptance controller for this game. The completion profile lives in that separate repository so the agent modifying this game cannot edit the gates.

Profile: https://github.com/ljrseals-dev/game-finisher/tree/profiles/city-of-the-eye

## Run in a disposable checkout

```bash
python /path/to/game-finisher/finisher.py /path/to/The-City-of-the-Eye /path/to/game-finisher/profiles/city-of-the-eye/gates.json --agent "YOUR_CODING_AGENT_COMMAND" --patience 12
```

The agent command must read its task from stdin and edit the game checkout. Use a container, a clean working copy, least privilege, and no ambient credentials. Do not point the runner at a valuable working tree.

## Required first milestone: Outer Circuit Gate

The game is not complete when CMake or scene-data tests pass. The first milestone must be an actual playable vertical slice:

- Player-controlled marble with fixed-step simulation and collision response against the authored scene.
- A visible, navigable level and responsive controls.
- A goal trigger that completes the level.
- A real failure/loss path.
- Restart that resets all gameplay state.
- Deterministic replay for the same seed and input sequence.
- Tests that drive the actual runtime through win, loss, restart, and replay.
- No telemetry; offline operation by default.

The profile intentionally has failing gameplay gates until `tools/acceptance/playthrough.py` and the runtime exist. Never delete, skip, or weaken those gates just to get a green result.

## Full-game milestones

After the first vertical slice is accepted, implement the remaining modules and systems in `docs/BUILD_PLAN.md`: Solomon's Porch, Embedded Kernel Fields, Optical Canal, Interer Architect District, and Fracture Zone; then the Interer Prime encounter and three distinct endings. Keep the narrative cards and `narrative/WORLD_BIBLE.md` authoritative.

## Evidence rules

For each iteration record the base SHA, head SHA, branch, exact command, exit code, and relevant output. Distinguish build success from gameplay acceptance. Never report a milestone complete without its corresponding passing gate and reproducible evidence.
