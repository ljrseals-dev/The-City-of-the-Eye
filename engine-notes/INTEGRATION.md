# Integration Notes — City of the Eye on Fight-Game Engine

## Engine Modules to Leverage

| Fight-Game Module     | City of the Eye Use                                      |
|-----------------------|----------------------------------------------------------|
| engine-core           | Fixed-timestep clock, job system, SIMD math, allocators  |
| engine-ecs            | Entities for Calibrator, Interers, Circuit personalities, embeddings as components |
| engine-rhi (Phase 3+) | Cold graphics pipeline (ice-cyan, desaturation control)  |
| engine-renderer       | Optical effects, focal-plane splitting, matrix visualization |
| engine-physics        | Algebraic lattice as spatial structures, reciprocal damage pulses |
| engine-assets         | Living codex pages, Sphinx-music data, Porch Circuit sprites |

## Recommended First Systems (priority order)

1. **ReciprocalDamageSystem**  
   Two integrity pools (Player / Host). Linked events. Asymmetric modifiers.

2. **AlgebraicEmbeddingComponent + RewriteSystem**  
   Matrix / equation data attached to entities or spatial volumes. Operations: invert, factor, metabolize.

3. **ScripturalResonanceSystem**  
   Verse inventory with charge / freeze-on-overuse. Warmth injection into cold palette.

4. **SphinxMusicSystem**  
   Interval / mode / polyrhythm state. Affects enemy behaviour and environmental geometry.

5. **PorchCircuitVitality**  
   Collective entity or component set whose count and “quiet” state gates information and endings.

## Determinism Requirements (from engine lineage)

- Fixed-step simulation  
- CRC / checksum every frame (or every N frames) for replay  
- No telemetry  
- Offline-capable content loading  

## Next Engineering Steps

1. Add City-of-the-Eye as a sample or top-level target in a fork / submodule of Fight-Game.
2. Implement the five systems above as ECS systems.
3. Author the first setpiece (Outer Circuit Gate + first reciprocal damage pulse) as a deterministic test level.
4. Wire WORLD_BIBLE.md and the card files as data-driven content sources where practical.
