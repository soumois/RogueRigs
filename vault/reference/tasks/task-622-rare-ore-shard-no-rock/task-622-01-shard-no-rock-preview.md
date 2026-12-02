---
id: task-622-01-shard-no-rock-preview
description: "3d: shard mesh rebuilt as emerald crystals alone, reimported, one in-game preview capture of the shard on the floor, owner go"
parent: task-622-rare-ore-shard-no-rock
kind: task
status: done
---
# Rare ore shard: emerald crystals alone, no rock: 3d

- goal: shard mesh rebuilt as emerald crystals alone, reimported, one in-game preview capture of the shard on the floor, owner go
- agent: 3d
- depends_on: none
- inputs: art-prompts-rare-ore (vault/reference/gdd/art-audio/art-prompts-rare-ore.md), color-code (vault/reference/gdd/art-audio/color-code.md), sys-objectives-rare-ore (vault/reference/tech/systems/world/sys-objectives/sys-objectives-rare-ore.md), Tools/art/blender/rare_ore.py, Tools/unreal/import_rare_ore_mesh.py
- expected_output: SM_RareOreShard_01 without its rock part, reimported with the current shard materials; one in-game frame of a shard on the floor beside the owner before frame (Saved/Scratch/task-622/) shown to the owner.
- done_when: The shard in game has no rock part (A1), keeps the task-620 colours (A2), and meets A3; the vein FBX and its import are unchanged; one in-game capture beside the owner before frame was shown and the owner gave his go.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 12, cache write 29739, cache read 110179, output 4860
- usage: turns 6, context start 8k peak 30k, resumes 0, 1 min, units 0.07 M, USD 0.27
- runs: 6
- milestone: M2
- started: 2026-12-02T19:37:20Z
- waiting_for: none
- result: Shard rebuilt as 5 emerald crystals cut flat at z=0, no rock (rare_ore.py build_shard; slots shard_body/tip/core; 118 tris, 25x25x27 cm), reimported (stale shard_rock-slot asset deleted first by import_rare_ore_mesh.py; vein FBX and MIs untouched). In-game preview Saved/Scratch/task-622/preview-sheet.png beside the owner before frame; critic 5 pass 0 fail (size vs Duskite ambiguous, optional taller centre crystal not applied per owner). Owner go 2026-12-02. 6 capture launches (debug shards magnetised under 300 uu).

## Relations
- [[task-622-rare-ore-shard-no-rock]] — parent global task.
