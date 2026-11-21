---
id: task-579-01-rare-ore-objective-logic
description: "Cpp: rare ore secondary objective: draw, vein placement, drone dig, shard pickup, HUD counter, luck reward"
parent: task-579-rare-ore-dig-objective
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-579
- usage: included in the executor run of task-579
- runs: 1
- milestone: M2
- started: 2026-11-21T02:47:16Z
- waiting_for: none
- result: 602bb0a7: RareOre 4th drawn secondary objective (SecondaryObjectives.csv row RareOre: 10 veins, 5 to collect, Health 2 = dig-seconds, +3 luck). Veins = SpecialOre cells made from layout rock in flat wall faces beside walked floor, 12+ cells from spawn; ARRRareOreVein display actor per vein (placeholder SM_OreChunk_01 magenta + MI_ObjectiveBeacon sphere at 175 uu). Dug vein (any source) pops one shard toward the path: objective pickup (RequestObjectiveXPChip, 0 XP, no Duskite), counted on pickup; extractor leaves it at rest. Tests: RareOre 2/2 (10 veins on 4 layouts, dig 2.00 s, shard, RARE ORE 1/5, completed at 5 with luck, carried Duskite unchanged), ArmoredCrate 3/3, BlackBox 3/3, SpecialBarrel 2/2, LayoutLoader 3/3, SecondaryObjective.Sample 1/1 (240/240 veins on 24 generated levels, all touching walked floor). Game run Saved/Captures/t579_01b: beacon blinks, dig, shard magnetized, RARE ORE 1/5, Duskite 0. Placeholder shard = BP_PickupXPBig (BlackBoxChipClass fallback). Unverified in game: a natural drone dig (tests only). ALERT at closing: executor run over the standard budget (70 turns, 1.74 M units against 1.5 M); cause: reading the large arena grid code (2,000-line header, 3,500-line source) to fit the veins into the deposit and special barrel paths.

## Relations
- [[task-579-rare-ore-dig-objective]] — parent global task.
