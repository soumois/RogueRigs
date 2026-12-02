---
id: sys-objectives-rare-ore
description: "Rare ore veins as built: SpecialOre wall cells, ARRRareOreVein mesh and quarter turn, drone dig, shard pop and count, debug commands, tests."
parent: sys-objectives
kind: doc
---
# Objectives — rare ore veins

Fourth secondary objective type, built in [[task-579-rare-ore-dig-objective]] (rules: [[objective-variants]] rare ore line; draw, counter and reward: [[sys-objectives-secondary]]).

- responsibility: place the rare veins when the level draws `RareOre`, show them, dig them like an ore deposit, pop one shard each and count the shards picked up.
- main_classes: `Grid/RRArenaGridRareOre.cpp` (grid part, [[sys-grid]]), `Objectives/RRRareOreVein.h` (display actor), `Debug/RRRareOreDebugCommands.cpp`.
- placement: `PlaceRareVeins` (after the deposits) turns plain layout rock into `ERRCellType::SpecialOre` cells: a flat wall face beside walked floor (rock behind and on both sides along the face), no other vein or barrel among its 8 neighbours, more than `RareVeinSpawnClearCells` (12) from the spawn; candidates ordered by a hash of cell, `OreSeed` and layout, spread by `RRGridItemPlacement::PlaceSpread`. `FRRGridRareVein` keeps Cell, FloorSide, bDug; `CellRareVeinId`. Log: veins placed, candidate spots, cells. Measured on arena_m1_fine seed 1: 10 of 10 among 2114 spots.
- display: `ARRRareOreVein` at each vein cell centre (`BeginRareVeins`), +X toward the floor side plus a quarter turn drawn from a hash of the cell (task-579-04, Q8: same layout, same look; since task-620 the crystals are on the top only, so the turn only varies the cluster); Body = `SM_RareOreVein_01`, no collision, no shadow, materials on the mesh slots. No beacon (owner 2026-12-02, "retire juste la light qui clignote"). `Dig` hides it, life span `DestroyDelay`.
- dig: the SpecialOre cell has the row `RareOre` `Health` (2) as dig health, so the drone digs it in about 2 s like an ore deposit; `OnRareVeinDestroyed` (any source) marks it dug, calls `Dig` and requests one shard through `URRPickupSubsystem::RequestObjectiveXPChip` at the wall face, `RareOreShardHeight` 60 uu up, popped toward the floor side (at rest under the extractor). XP `ChipXP` 0, no Duskite.
- pickup: `RareOreShardClass` = `BP_PickupRareOreShard` ([[bp-pickup-rare-ore-shard]]); its `SecondaryObjectiveItem` is RareOre, so collecting it calls `ReportItemDone` (counter RARE ORE n/5, +3 luck at 5).
- data: `SecondaryObjectives.csv` row `RareOre` (counts, health, reward live only there).
- meshes: crew-built, Blender route, made and regenerated as in [[art-prompts-rare-ore]] "Crew-built meshes".
- debug: `rr.RareOre.List`, `rr.RareOre.Goto <id> [cells]`, `rr.RareOre.Dig <id>`; forced type: `-RRSecondaryObjective=4`.
- tests: `RogueRigs.RareOre.Placement` (row, built type, drawn at least once over 64 level-seed pairs, placement on the 4 layouts), `RogueRigs.RareOre.DigAndPickup`; `RogueRigs.SecondaryObjective.Sample` samples it ([[sys-automation-tests]]).
- seen in game (task-579-05): Saved/Captures/t579_05_capture2 (vein beside Duskite and heal ore, drone dig, shard on the floor, RARE ORE 0/5 to 1/5); Saved/Captures/t579_05_reach: 6 veins dug by the drone, every shard on path floor, none on a wall top.
- seen in game (task-620-02): Saved/Captures/t620_02_capture (veins at different quarter turns: plain faces, top cluster only; dig 4 pops a shard, RARE ORE 0/5 to 1/5) and t620_02_shard (shard on the floor, dim lighter emerald core).
- seen in game (task-622-02): Saved/Captures/t622_02_size (shard without rock, scale 0.92, beside a Duskite chunk) and t622_02_pick (dig 4 pops the shard, RARE ORE 0/5 to 1/5; pickup radius is the miner's, unchanged).
- gotchas: a shard flies across the path and can land at the foot of the opposite wall; shards placed by `rr.Debug.SpawnNear` can sit on wall tops, real pops did not, and are pulled in by the magnet within a second. For a shard frame that stays put, `rr.Stress.PickupBigClass <BP_PickupRareOreShard class>` then `rr.Stress.Pickups 0 N` spawns uncollected shards outside the pickup radius. In a capture run, `rr.Debug.PauseMenu resume` after each move: the game pauses when the window loses focus.

## Relations
- [[sys-objectives]] — parent hub.
- [[sys-objectives-secondary]] — draw, counter, luck reward and HUD shared by all types.
- [[objective-variants]] — the rules built here.
- [[sys-grid]] — the grid cells and the dig.
- [[sys-pickups]] — the pickup the shard uses.
- [[bp-pickup-rare-ore-shard]] — the shard Blueprint.
- [[art-prompts-rare-ore]] — look, meshes and how to regenerate them.
- [[task-579-rare-ore-dig-objective]] — the task that built it.
- [[task-620-rare-ore-vein-faces-tips]] — the look retouch (top cluster only, softer tips and core).
- [[task-622-rare-ore-shard-no-rock]] — the shard without rock, smaller.
