---
id: task-558-03-boxes-core
description: "Cpp: Black box placement, digging, explosion freeing and data chip count"
parent: task-558-black-boxes
kind: task
status: done
---
# Secondary objective type: buried black boxes to dig out: cpp

- goal: Black box placement, digging, explosion freeing and data chip count
- agent: cpp
- depends_on: task-558-02-model
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), ore-blocks (vault/reference/gdd/terrain/ore-blocks.md), xp-level-up (vault/reference/gdd/run/xp-level-up.md)
- expected_output: see done_when
- done_when: A1 to A3 and A5 hold, burial depth and counts reported per layout.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-558
- usage: included in the executor run of task-558
- runs: 1
- milestone: M2
- started: 2026-11-14T18:15:19Z
- waiting_for: none
- result: c6848eab. A1-A3, A5 hold: ERRSecondaryObjectiveType::BlackBoxes drawn with ArmoredCrates (SecondaryObjectives.csv row BlackBoxes: 4 items, target 3, ChipXP 8, BurialDepth 3, label BLACK BOXES); ERRCellType::BlackBox 2x2 placed after the crates on layout rock with BurialDepth rings of rock all around (RRArenaGridBlackBoxes.cpp), collision-only cells drawn by ARRBlackBox (SM_BlackBoxWreck); GetDepositCells digs the 4 cells as one (BlackBoxHealth 2 s), any destruction (dig, barrel, kamikaze, extractor) opens it whole and pops one big XP chip (BP_PickupXPBig, 8 XP) tagged with ARRPickup::SetSecondaryObjectiveItem; its pickup counts (ReportItemDone in Collect). Debug: rr.SecondaryObjective.Force, rr.BlackBox.List/Goto/Reach. Per layout 4 black boxes, burial depth: arena_m1_fine 4/3/3/7, arena_l2 3/6/6/5, arena_l3 3/4/5/4, arena_l4 3/3/5/3. Tests: BlackBox.Placement/Dig (120 frames = 2 s, chip 8 XP, counter 1 on pickup)/Explosion pass; ArmoredCrate 3/3 (expectations updated: forced crates, draw now has 2 types), Dig 19/19 (collision-only check accepts BlackBox), Ore 5/5 pass.

## Relations
- [[task-558-black-boxes]] — parent global task.
