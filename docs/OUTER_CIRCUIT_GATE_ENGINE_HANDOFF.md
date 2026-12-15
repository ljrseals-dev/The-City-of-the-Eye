# Outer Circuit Gate — geometry export and engine handoff

## Deterministic export

The authored scene JSON remains the single source of truth. The standard-library
exporter converts its metre-based ground plane into Wavefront OBJ geometry and
writes a matching MTL plus a camera metadata JSON sidecar.

```bash
python tools/export_scene_obj.py \
  --scene game/content/modules/outer_circuit_gate.scene.json \
  --output build/outer_circuit_gate.obj
```

The OBJ contains a ground plane, extruded rectangular walls, cylindrical
pillars, a spawn marble, a ceremonial first-gate arch, and a vertical exit
iris. All positions and dimensions are derived from scene data except the
explicitly visual-only first-gate arch, which is identified as a design
ornament in this exporter. Material names are stable and the MTL is local.
The camera sidecar preserves the authored Human-Eye profile and FOV metadata.

## Engine compatibility status

The inspected Fight-Game main tree is at
`362ebdaa7c225db0dbf7920406e3c17bb15f05fb`. Its C++20 math and ECS foundations
exist, but its README marks RHI/windowing/first mesh as pending. The renderer
and physics CMake targets are currently interface libraries; the renderer
header only has begin/end-frame stubs, and the physics header only has a
placeholder spatial index.

For that reason this change does not pretend to provide a live renderer,
GPU materials, runtime collision, or a playable window. OBJ is an offline
handoff format that can be imported once the engine RHI and asset pipeline
exist. The camera JSON is metadata, not an active camera controller.

## Coordinate mapping

Scene X/Y ground coordinates map to engine X/Z. Engine Y is vertical. Wall
height defaults to 2.8 m, and the marble is emitted as a UV sphere centered at
the authored spawn with its bottom tangent to the ground. Circular pillars
become vertical cylinders. The exit ring is a torus in the YZ plane, facing
along engine X.

## Verification

```bash
python -m unittest discover -s tests -v
python tools/export_scene_obj.py --output build/outer_circuit_gate.obj
```

The tests verify mesh groups, sidecar files, camera profile, and deterministic
OBJ/MTL bytes. Rendering, collision parity against a live 3D physics engine,
visual inspection in a game runtime, and performance profiling remain
unverified.
