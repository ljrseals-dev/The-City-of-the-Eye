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
- A four-influence-per-vertex skin-binding contract with normalized-weight,
  duplicate-joint, and joint-index checks.
- Deterministic parent-before-child world-transform evaluation.

## CPU deformation

`Skinning.hpp` adds a deterministic CPU linear-blend skinning reference path:

- Builds inverse bind-pose matrices from the rig's evaluated bind pose.
- Uses row-major affine matrices and weighted joint matrices.
- Applies inverse-transpose normal transforms, including nonuniform scale.
- Validates vertex/weight cardinality, finite mesh data, joint indices, and
  normalized influences before producing output.
- Keeps output transactional: a failed mesh operation does not replace the
  caller's previous output buffer.

This is a CPU reference implementation, not a GPU skinning path or a renderer
integration. Production mesh topology, authored vertex weights, and asset
validation remain separate deliverables.

## Coordinate and transform contract

- Local translations use the project's metre-based convention.
- The rig is authored in a Y-up local character space.
- Rotations are quaternions in `w, x, y, z` order.
- Matrices in `Skinning.hpp` are row-major.
- A child world transform is composed from its already-evaluated parent and
  the child's local transform.
- Joint limits are metadata at this stage; this implementation does not yet
  solve constraints or perform inverse kinematics.

## Explicitly not implemented

This is a rig and CPU deformation foundation, not a finished character asset.
It does not include:

- Authored production mesh topology, UVs, materials, textures, or vertex weights.
- GPU skinning or renderer/Fight-Game ECS bindings.
- Animation clips, retargeting, locomotion, or procedural pose generation.
- Inverse kinematics or physics-driven joints.
- Final facial geometry, hair geometry, or fractured-lens art assets.

The visual profile preserves the established Calibrator design notes without
inventing final asset geometry. The asymmetrical movement-lag flag remains a
design hook until the animation system defines its timing and evaluation rules.

## Validation

CMake registers `city_of_the_eye_character_rig_test` and
`city_of_the_eye_character_skinning_test`. The skinning test covers bind-pose
identity, root translation, root rotation/normal handling, invalid bindings,
non-finite vertex rejection, and singular affine matrix rejection.

The tests are written and registered; they have not been executed locally in
this environment. CI status must be checked separately before claiming execution
or acceptance.
