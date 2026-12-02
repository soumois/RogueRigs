---
id: task-622-02-shard-no-rock-capture
description: "Capture: game captures of rare ore shards on the floor and on a wall top after the change, compared with the owner before frame"
parent: task-622-rare-ore-shard-no-rock
kind: task
status: done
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
- model: opus
- tokens: input 16, cache write 65664, cache read 122684, output 10108
- usage: turns 8, context start 8k peak 33k, resumes 0, 2 min, units 0.14 M, USD 0.56
- runs: 6
- milestone: M2
- started: 2026-12-02T20:14:54Z
- waiting_for: none
- result: Owner 2026-12-02 'Mur abandonne, taille reduite': C2 (shard on a wall top) waived, not applicable (a dug vein always ejects the shard to the floor), no debug command added; BP_PickupRareOreShard PickupMesh scale 1.53 -> 0.92 (x0.6, commit 3fa8d70c9); core glow unchanged (owner default). Captures: earlier t622_02_vein, t622_02_vein0, t622_02_floorwall2 (C1, C3, C4 seen, critic pass); after the size change Saved/Captures/t622_02_size (shard beside Duskite chunk, sheet Saved/Scratch/task-622/size2-sheet.png) and t622_02_pick (dig, pop, pickup, RARE ORE 1/5; pickup radius is the miner's, unchanged). Critic size2: size pass (shard now about a Duskite chunk), colours pass, pickup pass; findability FAIL at camera arm 1500: shards are 12-15 px dark specks with no visible glow on the dark red floor; critic suggests one step more emerald core emissive or a faint floor glow. Not applied: the owner kept the glow as is and asked no other look change; reported to the owner.

## Relations
- [[task-622-rare-ore-shard-no-rock]] — parent global task.
