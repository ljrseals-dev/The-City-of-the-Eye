# Build Plan — City of the Eye

## Phase 0 — Foundation (current package)
- [x] Narrative cards (Chapter 16 compliant)
- [x] WORLD_BIBLE.md
- [x] 7-Layer / 6-Module parallax definition
- [x] Art direction locked
- [x] Core system header stubs

## Phase 1 — Engine Integration
1. Submodule Fight-Game + ParallaxForge-V2
2. Implement ReciprocalDamageSystem on ECS
3. Implement AlgebraicEmbeddingComponent + rewrite ops
4. First playable module: Outer Circuit Gate (Module 1)
5. Deterministic seed + CRC frame checks

## Phase 2 — Core Loop
1. Solomon’s Porch (Module 2) + Porch Circuit vitality
2. Scriptural Resonance (codex) with freeze-on-overuse
3. Embedded Kernel Fields combat (Module 3)
4. First mid-boss: Embedded Kernel

## Phase 3 — Identity & Cost
1. Optical Canal recursion (Module 4)
2. Interer Architect + damage conduits (Module 5)
3. Fallen Authority layers
4. Throne exposure

## Phase 4 — Resolution
1. Fracture Zone (Module 6)
2. Interer Prime final encounter
3. Ending contract evaluation (Host vs Player integrity + Throne residual weight)
4. Three+ distinct endings

## Definition of Done (per phase)
- All new systems have unit tests
- Deterministic replay from seed
- No telemetry
- Narrative cards remain the source of truth for design


## Character foundation — in progress

- [x] Define renderer-independent Calibrator body-part and joint identifiers.
- [x] Author parent-before-child bind hierarchy and local transforms.
- [x] Add transform/hierarchy validation and deterministic world-pose composition.
- [x] Preserve the established visual signature as profile metadata.
- [x] Define a four-influence skin-binding contract and validate normalized weights and joint references.
- [x] Register a C++ character-rig smoke test with CTest.
- [ ] Execute the CMake build and CTest target in a C++20 environment.
- [ ] Bind the rig to the Fight-Game entity/component model after engine integration is available.
- [ ] Add mesh assets, weights, skinning, animation clips, and IK as separate reviewed work orders.
- [ ] Implement and test the Calibrator's asymmetrical movement-lag behavior in the animation layer.

The initial rig is a structural foundation only. It does not claim a finished
rendered character, production-ready animation, or working skin deformation.
