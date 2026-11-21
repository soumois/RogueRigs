---
id: task-582-01-gdd-catchup-check
description: "Doc: doc: the updated gdd lines checked against what is built; sys and bp nodes of the black box and special barrel link objective-variants"
parent: task-582-gdd-secondary-objectives-catchup
kind: task
status: done
---
# GDD catch-up: secondary objectives as built (black box, special barrel, rare ore look): doc

- goal: doc: the updated gdd lines checked against what is built; sys and bp nodes of the black box and special barrel link objective-variants
- agent: doc
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), color-code (vault/reference/gdd/art-audio/color-code.md), task-577-black-box-shootable (vault/reference/tasks/task-577-black-box-shootable.md), task-578-special-barrel-new-mesh (vault/reference/tasks/task-578-special-barrel-new-mesh.md), Content/RogueRigs/Data/Tables/SecondaryObjectives.csv
- expected_output: see done_when
- done_when: Every statement of the black box, special barrel and beacon lines of objective-variants and the two new color-code rows matches the built game (SecondaryObjectives.csv FreeCells and SpecialBarrelScale exist under those names, 12-cell spawn distance, one barrel cell with half-cell overhang, lamp colours, proposal letters A and C); any mismatch is reported in result for the planner (gdd nodes are not edited by the executor); the black box and special barrel sys or bp nodes carry a Relations link to objective-variants; lint clean, committed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-582
- usage: included in the executor run of task-582
- runs: 1
- milestone: M2
- started: 2026-11-21T17:41:04Z
- waiting_for: none
- result: Checked against code (RRArenaGridBlackBoxes.cpp, RRArenaGridSpecialBarrels.cpp, RRArenaGrid.h), SecondaryObjectives.csv, bp-black-box, special-barrel-mesh, art-prompts-black-box/special-barrel. Match: FreeCells column exists (BlackBoxes 3, SpecialBarrels 2); one barrel cell, crate x2 centred so half-cell overhang; special barrel lamp MI_SpecialBarrel_Lamp blinks orange on its own slot; black box lamp lens and cap MI_ObjectiveBeacon white, data slots MI_BlackBoxPod_Chip magenta; proposals A (pod) and C (cell pack); rules 150 health, 16/6, 8/3; color-code rows consistent. Mismatches for the planner (gdd not edited): M1 SpecialBarrelScale is not a SecondaryObjectives.csv value but a grid property of ARRArenaGrid / BP_ArenaGrid (default 2); M2 spawn distance: build excludes Chebyshev <= 12 (BlackBoxSpawnClearCells, SpecialBarrelSpawnClearCells, grid properties), so the nearest is 13 cells, gdd says at least 12; M3 'reachable from the spawn': build places walkable spots first and falls back to sealed pockets when too few; M4 black box white lamp and magenta slots are recorded in bp-black-box as main-session defaults while the owner was away, gdd attributes them to the owner 2026-11-21. Relations: sys-objectives-black-boxes and sys-objectives-special-barrels already link objective-variants, no edit needed.

## Relations
- [[task-582-gdd-secondary-objectives-catchup]] — parent global task.
