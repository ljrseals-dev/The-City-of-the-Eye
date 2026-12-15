# Calibrator Character Rig

## Current implementation

`CharacterRig.hpp` defines a renderer-independent, C++20 skeleton contract for the
Calibrator. It contains:

- Stable part identifiers for the root, pelvis, spine, neck, head, jaw, fractured
  left-eye lens implant, clavicles, arms, hands, thighs, shins, and feet.
- Parent/child joint definitions with bind-local transforms.
- Joint-kind and primary-axis limit metadata for future animation and IK systems.
- A respectful visual-profile record derived from the existing
  `narrative/WORLD_BIBLE.md` character signature.
- Hierarchy, transform, quaternion, scale, and joint-limit validation.
- A four-influence-per-vertex skin-binding contract with normalized-weight, duplicate-joint, and joint-index checks.
- Deterministic parent-before-child world-transform evaluation.

## Coordinate and transform contract

- Local translations use the project's metre-based convention.
- The rig is authored in a Y-up local character space.
- Rotations are quaternions in `w, x, y, z` order.
- A child world transform is composed from its already-evaluated parent and
  the child's local transform.
- Joint limits are metadata at this stage; this implementation does not yet
  solve constraints or perform inverse kinematics.

## Explicitly not implemented

This is a skeleton and transform foundation, not a finished character asset.
It does not include:

- Meshes, topology, UVs, materials, or textures.
- Authored production mesh weights or GPU/CPU skin deformation.
- Animation clips, retargeting, locomotion, or procedural pose generation.
- Inverse kinematics or physics-driven joints.
- Renderer or Fight-Game ECS bindings.
- Final facial geometry, hair geometry, or fractured-lens art assets.

The visual profile preserves the established Calibrator design notes without
inventing final asset geometry. The asymmetrical movement-lag flag remains a
design hook until the animation system defines its timing and evaluation rules.

## Validation

The CMake target `city_of_the_eye_character_rig_test` checks the rig hierarchy,
bind-pose evaluation, head/pelvis ordering, and rejection of non-finite pose data.
The test is written but has not been executed in this environment.
