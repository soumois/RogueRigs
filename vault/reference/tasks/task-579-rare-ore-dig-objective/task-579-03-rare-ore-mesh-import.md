---
id: task-579-03-rare-ore-mesh-import
description: "3d: vein and shard meshes built by the crew, imported, shown in one in-game preview slice, owner go"
parent: task-579-rare-ore-dig-objective
kind: task
status: done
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
- model: opus
- tokens: input 78, cache write 191093, cache read 771565, output 36089
- usage: turns 34, context start 9k peak 54k, resumes 5 (message x5), 10 min, units 0.50 M, USD 1.83
- runs: 3
- milestone: M2
- started: 2026-12-02T11:33:04Z
- waiting_for: none
- result: Crew-built meshes (Tools/art/blender/rare_ore.py -> Art/Meshes/rare-ore/, import Tools/unreal/import_rare_ore_mesh.py): vein 443 tris crystals growing out of the rock, shard 118 tris rock nub + 3 crystals. Owner go 2026-12-02 'Go + foncer': bodies darkened to deep emerald, body glow halved, strong glow on vein tips and shard core (commit 92403ca67), frame Saved/Captures/t579_03_slice14/frame.png. Critic slice14: vein and shard colour pass; open A1 note on a shard lying tips-up (tip facets merge in bloom), fix would need a slot split = remodel, out of the owner scope, left. Vein beacon removed (owner).

## Relations
- [[task-579-rare-ore-dig-objective]] — parent global task.
