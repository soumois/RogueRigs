---
id: task-579-03-rare-ore-mesh-import
description: "3d: vein and shard meshes built by the crew, imported, shown in one in-game preview slice, owner go"
parent: task-579-rare-ore-dig-objective
kind: task
status: wait-answers
---
# New secondary objective: rare ore veins dug and picked up: 3d

- goal: vein and shard meshes built by the crew (owner 2026-12-02, no Meshy), imported, shown in one in-game preview slice, owner go
- agent: 3d
- depends_on: task-579-02-rare-ore-look-proposals
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), color-code (vault/reference/gdd/art-audio/color-code.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), art-prompts-rare-ore (vault/reference/gdd/art-audio/art-prompts-rare-ore.md), ore-blocks (vault/reference/gdd/terrain/ore-blocks.md), asset-pipeline (vault/reference/tech/pipelines/asset-pipeline.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), Art/Source/rare-ore/20261121-152748-rare-ore-1.png (vein reference), Art/Source/rare-ore/20261121-152854-rare-ore-1.png (shard reference)
- expected_output: see done_when
- done_when: Preview gate of the visuel family. The vein and shard meshes are made by the crew itself (scripted, procedural or modelled, Executor's choice; no Meshy and no image-to-3D generation), with the shape and variant count of the objective-variants rare ore line (Q7, Q8 of the global); low-poly chunky volumes with visible flat facets (A1), the rare ore reads as set into the rock, not pasted on, and sits with the existing rock wall and Duskite ore assets without clashing; colours per the color-code rare ore row, emerald told apart from the player shot green, the Shooter acid green and the heal red. Sources kept in Art/Source/rare-ore/, imported in Unreal, scaled (vein to its wall cell, shard to pickup size); files and counts recorded in a vault node. One in-game slice: one vein in a wall next to a Duskite ore rock, and one shard on the floor, one capture from the game camera sent to the owner with the style-guide verdict. Ends on the owner go.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-01T23:30:20Z
- waiting_for: owner go on C:/Workspace/RogueRigs/Saved/Captures/t579_03_slice4/sl_00.png (and whether to apply the shard fix)
- result: Commit 10acbebc4: SM_RareOreVein_01 (2776 tris, emerald seam plates over the grid rock cell, Tools/art/blender/rare_ore.py) and SM_RareOreShard_01 (42 tris) imported with 4 MIs, BP_PickupRareOreShard wired on the grid and vein actor for the slice; preview frame Saved/Captures/t579_03_slice4/sl_00.png. Critic: vein pass round 2, shard fail twice (flat mint blob on the floor, core not visible; proposed fix: shard body on the lit M_DepositCrystalGlow like the vein and a resting tilt). Awaiting the owner go or his choice on the shard fix; then close 03 and run 04 (quarter turn per vein, draw restore, tests), 05, 06.

## Relations
- [[task-579-rare-ore-dig-objective]] — parent global task.
