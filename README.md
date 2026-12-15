# City of the Eye

**Mythic-Tech Action-Adventure / Optical-Algebraic Narrative Exploration**  
Black Swan Game Studios · My World 🌎 platform

Built on:
- [ljrseals-dev/Fight-Game](https://github.com/ljrseals-dev/Fight-Game) (modular C++20 zero-telemetry engine)
- [ljrseals-dev/game-engine-docs](https://github.com/ljrseals-dev/game-engine-docs)
- [ljrseals-dev/ParallaxForge-V2](https://github.com/ljrseals-dev/ParallaxForge-V2) (7-layer parallax contracts)
- Narrative content generated under Chapter 16 of [The Genre Prompt Guide](https://github.com/ljrseals-dev/The-Genre-Prompt-Guide)

## Core Fantasy

You are the Calibrator — already damaged — inserted into the left eye of Horus realized as a living hierarchical System-on-Chip city.  
Every calibration rewrites both the host and yourself.  
Healing is reciprocal and never symmetrical.  
The graphics engine is cold. Warmth exists only in Solomon’s Porch and in the living biblical codex.

## Quick Start

```bash
# 1. Clone this package
# 2. Add the engine as submodule
git submodule add https://github.com/ljrseals-dev/Fight-Game.git engine
git submodule add https://github.com/ljrseals-dev/ParallaxForge-V2.git parallax-engine

# 3. Build engine first (see engine/README.md)
cd engine && mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
ctest --output-on-failure
```

## Calibrator character rig — structural foundation

A renderer-independent C++20 skeleton contract is available at
`game/character/CharacterRig.hpp`. It defines stable body-part identifiers,
the parent/bind-pose hierarchy, joint metadata, validated transforms, and
deterministic world-pose composition. The fractured left-eye lens implant and
the established Calibrator visual signature are represented as rig/profile
metadata.

This is not yet a skinned or rendered character. Meshes, vertex weights,
animation clips, inverse kinematics, engine ECS bindings, and actual
asymmetrical movement-lag behavior remain separate implementation work.
See [the rig contract](game/character/README.md).

## Project Layout

```
City-of-the-Eye/
├── narrative/                 # Chapter 16 Narrative Engine source of truth
│   ├── WORLD_BIBLE.md
│   ├── roles/
│   ├── plots/
│   ├── enemies/
│   └── reports/
├── parallax/                  # 7-Layer / 6-Module Endless World definition
│   ├── LAYERS.md
│   ├── MODULES.md
│   └── SEQUENCING.md
├── game/
│   ├── systems/               # ReciprocalDamage, AlgebraicEmbedding, ScripturalResonance, SphinxMusic
│   ├── content/
│   └── modules/               # The six endless world tiles
├── art-reference/             # Concept art inventory + usage notes
├── engine-notes/
│   └── INTEGRATION.md
└── docs/
```

## Tone Contract (locked)

cold · clinical · oddly vibrant  
**Forbidden:** sentimental warmth · pure nostalgia · heroic triumph without cost

## Status

- Narrative first-pass complete (Roles / Plot / Enemies / WORLD_BIBLE)
- 7-Layer / 6-Module world architecture defined and ParallaxForge-aligned
- Concept art locked for Calibrator, Calibration Lance, Living Biblical Codex, City environments
- C++ system stubs and module scaffolding ready for implementation on the Fight-Game ECS

## License

Engine code follows the upstream Fight-Game / game-engine-docs license.  
Narrative and original content: Black Swan Game Studios / project owner.
