---
id: task-579-05-rare-ore-capture
description: "Capture: game captures of the rare ore objective from vein to pickup"
parent: task-579-rare-ore-dig-objective
kind: task
status: done
---
# New secondary objective: rare ore veins dug and picked up: capture

- goal: game captures of the rare ore objective from vein to pickup
- agent: capture
- depends_on: task-579-04-rare-ore-mesh-wire
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 a rare vein in a wall (no beacon, owner 2026-12-02), told apart from Duskite and heal ore; C2 the drone digging it; C3 the shard on the floor; C4 after pickup RARE ORE is one higher on the HUD. Frames sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-579
- usage: included in the executor run of task-579
- runs: 1
- milestone: M2
- started: 2026-12-02T11:49:10Z
- waiting_for: none
- result: Sheet Saved/Captures/t579_05_capture2/C1-C4.png. C1 seen (c1_00: vein in the wall, emerald, beside violet Duskite crystals and red heal ore, no beacon); C2 seen (c2_02-c2_05, zoom C2_zoom.png: miner pushes into the wall, drone over the vein, dig debris, vein gone at c2_05, log: dug by Drone); C3 seen (c2_06-07: shard ejected across the path onto the floor); C4 seen (RARE ORE 0/5 -> 1/5, c4_00). Reach (Saved/Captures/t579_05_reach): 6 veins dug naturally by the drone, every shard landed on path floor, none on a wall top (wall-top shards were only from rr.Debug.SpawnNear); 4/5 collected while the test miner kept tunnelling, the 2 left lie on open floor (s1_shard.png). Over budget: see global.

## Relations
- [[task-579-rare-ore-dig-objective]] — parent global task.
