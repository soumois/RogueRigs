---
id: task-557-02-model
description: "3d: Armored crate model from the approved mockup"
parent: task-557-armored-crates
kind: task
status: done
---
# Secondary objective per level, first type: armored crates opened only by explosions: 3d

- goal: Armored crate model from the approved mockup
- agent: 3d
- depends_on: task-557-01-preview
- inputs: art-3d-lessons (vault/reference/agents/art-3d-lessons.md)
- expected_output: see done_when
- done_when: Cleaned FBX imported, sized to a 2 x 2 cell footprint, listed in a vault node.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-557
- usage: included in the executor run of task-557
- runs: 1
- milestone: M2
- started: 2026-11-14T17:15:52Z
- waiting_for: none
- result: Blender route (simple prop, owner preference over Meshy; no credit): Tools/art/blender/armored_crate.py -> Art/Meshes/armored-crate/SM_ArmoredCrate.fbx, 2208 tris, 130.2 x 130.2 x 100 cm (2 x 2 cells = 134), slots steel/band/seam/beacon; imported headless to /Game/RogueRigs/Art/ArmoredCrate/SM_ArmoredCrate (bounds +-65.1, 0..100); listed in armored-crate-asset.

## Relations
- [[task-557-armored-crates]] — parent global task.
