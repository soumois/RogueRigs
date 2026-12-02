---
id: task-622-02-shard-no-rock-capture
description: "Capture: game captures of rare ore shards on the floor and on a wall top after the change, compared with the owner before frame"
parent: task-622-rare-ore-shard-no-rock
kind: task
status: wait-answers
---
# Rare ore shard: emerald crystals alone, no rock: capture

- goal: game captures of rare ore shards on the floor and on a wall top after the change, compared with the owner before frame
- agent: capture
- depends_on: task-622-01-shard-no-rock-preview
- inputs: agent-capture (vault/reference/agents/agent-capture.md), sys-objectives-rare-ore (vault/reference/tech/systems/world/sys-objectives/sys-objectives-rare-ore.md)
- expected_output: see done_when
- done_when: C1 a shard on the red floor shows emerald crystals only, no lilac or violet rock, and is findable at game zoom; C2 a shard on top of a rock wall cell reads apart from the violet rock and the vein crystals, resting without floating or sinking; C3 no white, light mint or bloom on the shard tips or core; C4 a rare ore vein next to it looks as in the task-620 captures (unchanged); sheet with the owner before frame.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-02T19:37:24Z
- waiting_for: owner: C2 wall-top shard not capturable (waive or add a debug command?); shard size vs Duskite chunk and dark-floor core glow ok as is?
- result: Captures done (4 launches): Saved/Captures/t622_02_vein (dig, shard pop, RARE ORE 1/5), t622_02_vein0 (veins 0 and 2 vs task-620), t622_02_floorwall2 (shard beside Duskite chunk); sheets in Saved/Scratch/task-622 (c1-c3-sheet, c1-dig-sheet, c4-vein-sheet). C1, C3, C4 seen and critic pass; C2 (shard on a wall top) not captured: shards are ejected to the floor (RRArenaGridRareOre.cpp) and rr.Debug.SpawnNear spawns at floor height, no debug command puts one on a wall top. Owner to decide: C2 waived or a new debug command; size (critic: shard about 1.5-2x a Duskite chunk on screen, mesh 25x25x27 cm x BP scale 1.53 as before) and dark-floor core glow, both left as is unless he asks. Then 622-03 doc.

## Relations
- [[task-622-rare-ore-shard-no-rock]] — parent global task.
