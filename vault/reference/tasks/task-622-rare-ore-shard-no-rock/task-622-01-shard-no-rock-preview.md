---
id: task-622-01-shard-no-rock-preview
description: "3d: shard mesh rebuilt as emerald crystals alone, reimported, one in-game preview capture of the shard on the floor, owner go"
parent: task-622-rare-ore-shard-no-rock
kind: task
status: wait-answers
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-02T17:33:55Z
- waiting_for: owner go on C:\Workspace\RogueRigs\Saved\Scratch\task-622\preview-sheet.png
- result: Shard rebuilt without rock (rare_ore.py build_shard: 5 crystals cut flat at z=0, slots shard_body/tip/core, 118 tris, 25x25x27 cm), reimported (stale shard_rock slot asset deleted first, vein FBX and MIs untouched); preview frame Saved/Scratch/task-622/after-game.png with sheet preview-sheet.png beside the owner before frame, critic 5 pass 0 fail, size vs Duskite chunk ambiguous (not side by side). Awaiting owner go; then 622-02 captures (floor, wall top, vein) and 622-03 doc.

## Relations
- [[task-622-rare-ore-shard-no-rock]] — parent global task.
