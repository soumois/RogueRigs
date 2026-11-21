---
id: task-579-01-rare-ore-objective-logic
description: "Cpp: rare ore secondary objective: draw, vein placement, drone dig, shard pickup, HUD counter, luck reward"
parent: task-579-rare-ore-dig-objective
kind: task
status: in-progress
---
# New secondary objective: rare ore veins dug and picked up: cpp

- goal: rare ore secondary objective: draw, vein placement, drone dig, shard pickup, HUD counter, luck reward
- agent: cpp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), level-flow (vault/reference/gdd/run/level-flow.md), drone (vault/reference/gdd/player/drone.md), ore-blocks (vault/reference/gdd/terrain/ore-blocks.md), task-557-armored-crates (vault/reference/tasks/task-557-armored-crates.md), task-559-special-barrels (vault/reference/tasks/task-559-special-barrels.md)
- expected_output: see done_when
- done_when: Tests or a game run show: the draw can pick rare ore; when it does, 10 veins with beacons sit in walls along paths of generated layouts; the drone digs one in about 2 s and a shard pops; walking over it counts on the HUD RARE ORE x/5; 5 collected before extraction gives +3 luck and the banner; shards add no Duskite. Placeholder look allowed until the mesh subtask.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T02:47:16Z
- waiting_for: none
- result: open

## Relations
- [[task-579-rare-ore-dig-objective]] — parent global task.
