---
id: task-559-03-barrels-core
description: "Cpp: Special barrel placement and destruction count"
parent: task-559-special-barrels
kind: task
status: done
---
# Secondary objective type: special barrels to find and destroy: cpp

- goal: Special barrel placement and destruction count
- agent: cpp
- depends_on: task-559-02-barrel-bp
- inputs: barrel (vault/reference/gdd/terrain/barrel.md), objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: A1 to A3 and A5 hold, counts reported per layout.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-559
- usage: included in the executor run of task-559
- runs: 1
- milestone: M2
- started: 2026-11-14T21:14:34Z
- waiting_for: none
- result: 9157de5a. verify: build + RogueRigs.SpecialBarrel, plus ArmoredCrate (draw expectation 2 -> 3 types), BlackBox, Barrel/BarrelFuse, LayoutLoader: all pass. ERRSecondaryObjectiveType::SpecialBarrels in the draw; SecondaryObjectives.csv row SpecialBarrels (8, 6, MinItemSpacing 1500, LuckReward 3, BurialDepth 2); Grid/RRArenaGridSpecialBarrels.cpp: PlaceSpecialBarrels turns layout rock into Barrel cells, half (4) in walls along paths (floor beside, rock behind, no barrel in the 8 neighbours), half (4) inside rock masses (2 rings of rock), spread 1500 uu; same barrel rules (shot health 20, 1.5 s fuse); every destruction counts (shots, dig, any explosion), the extractor does not (my choice, documented); marker component per barrel follows the fuse shake and goes with the barrel. Counts (seed 1): arena_m1_fine, arena_l2, arena_l3, arena_l4: 8 each, 4 wall + 4 rock (3020-3691 wall and 8158-9547 rock candidate spots). Seen in -game: SPECIAL BARRELS 0/6 -> 1/6 after an explosion (Saved/Captures/t559_02/cD_counter.png). Debug: rr.SpecialBarrel.List/Goto/Blast, -RRSecondaryObjective=3. Budget ALERT: see 02.

## Relations
- [[task-559-special-barrels]] — parent global task.
