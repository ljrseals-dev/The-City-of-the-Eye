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
git submodule add https://github.com/ljrseals-dev/Fight-Game.git engine
git submodule add https://github.com/ljrseals-dev/ParallaxForge-V2.git parallax-engine
cd engine && mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
ctest --output-on-failure
```

## Outer Circuit Gate — first playable-scene prototype

The first authored, deterministic ground-plane scene is at
`game/content/modules/outer_circuit_gate.scene.json`. It defines a 60 m × 36 m
world, explicit spawn and exit trigger, stable collider IDs, circular pillars,
axis-aligned wall footprints, and Human-Eye camera metadata. The scene is an
engineering prototype—not yet a canonical or complete 3D level.

Validate it with the Python standard library:

```bash
python tools/validate_scene.py
python -m unittest discover -s tests -v
```

CMake registers these scene checks as CTest tests when a Python 3 interpreter
is available. See [the scene implementation notes](docs/OUTER_CIRCUIT_GATE_SCENE.md)
for coordinate conventions, collision scope, and marble-physics integration.

## Calibrator character rig — structural foundation

A renderer-independent C++20 skeleton contract is available at
`game/character/CharacterRig.hpp`. It defines stable body-part identifiers,
the parent/bind-pose hierarchy, joint metadata, validated transforms, and
deterministic world-pose composition, and a validated four-influence skin-binding contract. The fractured left-eye lens implant and
the established Calibrator visual signature are represented as rig/profile
metadata.

This is not yet a skinned or rendered character. Mesh assets, authored mesh weights and skin deformation,
animation clips, inverse kinematics, engine ECS bindings, and actual
asymmetrical movement-lag behavior remain separate implementation work.
See [the rig contract](game/character/README.md).

## Project Layout

```
City-of-the-Eye/
├── narrative/                 # Chapter 16 Narrative Engine source of truth
├── parallax/                  # 7-Layer / 6-Module world definition
├── game/
│   ├── systems/               # ReciprocalDamage, AlgebraicEmbedding, etc.
│   ├── content/modules/       # Authored level-scene data
│   └── modules/               # Six world modules
├── art-reference/
├── engine-notes/
└── docs/
```

## Tone Contract (locked)

cold · clinical · oddly vibrant  
**Forbidden:** sentimental warmth · pure nostalgia · heroic triumph without cost

## Status

- Narrative first-pass complete (Roles / Plot / Enemies / WORLD_BIBLE)
- 7-Layer / 6-Module world architecture defined and ParallaxForge-aligned
- C++ system stubs and module scaffolding
- Outer Circuit Gate: deterministic 2D ground-plane scene prototype authored; engine rendering, full 3D collision, playtesting, and marble-model training remain outstanding

## License

Engine code follows the upstream Fight-Game / game-engine-docs license.  
Narrative and original content: Black Swan Game Studios / project owner.
