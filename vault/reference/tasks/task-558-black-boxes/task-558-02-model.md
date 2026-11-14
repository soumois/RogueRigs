---
id: task-558-02-model
description: "3d: Wreck model from the approved mockup"
parent: task-558-black-boxes
kind: task
status: done
---
# Secondary objective type: buried black boxes to dig out: 3d

- goal: Wreck model from the approved mockup
- agent: 3d
- depends_on: task-558-01-preview
- inputs: art-3d-lessons (vault/reference/agents/art-3d-lessons.md)
- expected_output: see done_when
- done_when: Cleaned FBX imported, sized to a 2 x 2 cell footprint, listed in a vault node.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-558
- usage: included in the executor run of task-558
- runs: 1
- milestone: M2
- started: 2026-11-14T18:12:01Z
- waiting_for: none
- result: Blender route (simple prop, as the armored crate; no credit): Tools/art/blender/black_box_wreck.py -> Art/Meshes/black-box-wreck/SM_BlackBoxWreck.fbx, 1162 tris, 130 x 108.5 x 196 cm (2 x 2 cells = 134; rock top 153, top 43 cm shows), slots white/teal/metal/rust/box/chip/beacon; imported headless to /Game/RogueRigs/Art/BlackBoxWreck/SM_BlackBoxWreck (bounds +-65 x +-54.3, 0..196); listed in black-box-wreck-asset. Preview render: one correction (magenta bands visible, beacon dome instead of cone).

## Relations
- [[task-558-black-boxes]] — parent global task.
