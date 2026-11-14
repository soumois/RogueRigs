---
id: task-552-01-vein-placement
description: "Cpp: Place Duskite as veins per the decided values instead of the uniform deposit scatter, values in the ore table"
parent: task-552-duskite-veins
kind: task
status: done
---
# Duskite in long veins, richer far from the spawn: cpp

- goal: Place Duskite as veins per the decided values instead of the uniform deposit scatter, values in the ore table
- agent: cpp
- depends_on: none
- inputs: ore-blocks (vault/reference/gdd/terrain/ore-blocks.md), sys-grid-deposits (vault/reference/tech/systems/world/sys-grid/sys-grid-deposits.md), arena-grid (vault/reference/gdd/terrain/arena-grid.md), Content/RogueRigs/Data/Tables/OreTypes.csv, Saved/Scratch/drgs-comparison/duskite_distribution.json, Saved/Scratch/drgs-comparison/ore_sim.js
- expected_output: see done_when
- done_when: A1 to A5 hold on the 4 layouts, figures (veins, deposits, Duskite, nearest distance to spawn, mean length per distance third) reported per layout against the baseline; build and existing tests pass, only expectations broken by the requested change updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-552
- usage: included in the executor run of task-552
- runs: 1
- milestone: M2
- started: 2026-11-14T14:29:46Z
- waiting_for: none
- result: Done (6a6a2c5b). Veins built in ARRArenaGrid::PlaceOreVeins: strips of 2x2 deposits starting on a rock square whose back side is open floor, straight or one bend (drawn on about half, or forced on an obstacle, never before the 2nd deposit), ending early when they come out on the far floor face (crossing, kept if >= 3); veins never touch; no spawn term. OreTypes.csv: RockShare replaced by VeinBlockTarget 300, VeinCountMax 16, VeinLengthMin 3, VeinLengthMax 8 (lengths from a shuffled bag, so the total stays near 300). Figures (RogueRigs.Ore.Placement, seed 1): arena_m1_fine 16 veins / 75 deposits / 300 Duskite (baseline 359 / 1436), lengths 3x3 5x4 4x5 2x6 2x7, 8 bent, 6 crossing, nearest vein to spawn 1776 uu, mean length near/mid/far third 4.0/5.6/4.5; arena_l2 15 / 78 / 312 (375 / 1500), 3x3 4x4 2x5 1x6 3x7 2x8, 9 bent, 3 crossing, 1583 uu, 5.4/5.8/4.4; arena_l3 16 / 75 / 300 (387 / 1548), 5x3 3x4 3x5 3x6 1x7 1x8, 8 bent, 3 crossing, 3024 uu, 5.2/5.2/3.8; arena_l4 15 / 75 / 300 (381 / 1524), 4x3 3x4 3x5 2x6 3x8, 7 bent, 5 crossing, 900 uu, 4.6/6.2/4.2. Build exit 0; RogueRigs.Ore, Dig, BarrelFuse, PulseDesync 28/28 pass (Ore.Placement and Ore.TableRow rewritten for veins; others unchanged). Note: placement stays seeded (OreSeed 1, plus layout name), so a given layout gets the same veins every run, as the former scatter.

## Relations
- [[task-552-duskite-veins]] — parent global task.
