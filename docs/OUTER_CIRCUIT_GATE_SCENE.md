# Module 1 — Outer Circuit Gate: playable-scene prototype

This is the first deterministic, physics-addressable layout for the Outer Circuit Gate. It is an authored prototype informed by the Module 1 design brief, not geometry recovered from a finished game level or measured from concept art.

## Coordinate and simulation contract

- Ground plane: engine X/Z exported as scene X/Y; origin at the south-west corner.
- Units: metres; world bounds: 60 m × 36 m.
- Gravity: (0, -9.81) m/s²; restitution: 0.72.
- Marble spawn: (4, 18) m; recommended radius: 0.45 m.
- Fixed-step target: 0.01 s. A game-engine implementation must use a fixed-step accumulator and deterministic seed/replay checks.
- Static collision primitives: circles and axis-aligned rectangles only.
- Exit is a trigger landmark, explicitly not a collision body.

## Traversal composition

1. Entry threshold at the west end, with a broad central approach.
2. First gate cheeks and paired pillars create a readable opening.
3. The central circuit narrows the route around north/south optical pillars.
4. The iris gate frames the eastbound exit.
5. Seven parallax layers remain presentation layers; only L5 gameplay-plane collision geometry is authoritative for physics.

The collision rectangles include the world boundary and authored walls. Semantic landmarks and the goal are metadata and are not fed to the current marble-physics importer as collision bodies.

## Validation and integration

Run the standard-library validator:

```bash
python tools/validate_scene.py
```

Run its tests:

```bash
python -m unittest discover -s tests -v
```

The scene JSON deliberately uses the schema_version 1 structure accepted by the current marble-physics city_scene.py importer. The physics adapter consumes world, spawn, circle_obstacles, rectangles, camera, scene_id, and source_revision; additional game metadata is ignored by that importer.

## Current boundaries

- This is a 2D ground-plane prototype, not a complete 3D level.
- No ramps, slopes, stairs, arbitrary polygons, moving obstacles, or full 3D mesh collision are represented.
- Visual architecture, materials, lighting, portal animation, and the human-eye camera rig still require engine-side implementation.
- No marble dataset or model training has been run from this scene yet.
- The geometry is intentionally marked as a prototype and must be playtested and revised before it becomes canonical.
