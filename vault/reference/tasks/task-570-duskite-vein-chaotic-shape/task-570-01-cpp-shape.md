---
id: task-570-01-cpp-shape
description: "Cpp: chaotic vein grouping at grid build"
parent: task-570-duskite-vein-chaotic-shape
kind: task
status: done
---
# Duskite veins: chaotic grouping, not a straight line: cpp

- goal: chaotic vein grouping at grid build
- agent: cpp
- depends_on: none
- inputs: ore-blocks (vault/reference/gdd/terrain/ore-blocks.md), sys-grid-deposits (vault/reference/tech/systems/world/sys-grid/sys-grid-deposits.md), task-552-duskite-veins (vault/reference/tasks/task-552-duskite-veins.md)
- expected_output: see done_when
- done_when: A logged sample of generated layouts meets A1 to A4 (shape spans, counts, Duskite per level, before and after); build green; tests updated only where they check the straight strip.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-570
- usage: included in the executor run of task-570
- runs: 1
- milestone: M2
- started: 2026-11-20T15:04:33Z
- waiting_for: none
- result: 932ecd34: PlaceOreVeins grows each vein as a clump: 2nd deposit into the rock from the floor face, then each deposit touches a hashed deposit of the vein on a hashed side, slid by up to GroupSize-1 cells; the 3rd must make the vein span 2 deposits in both axes. Ore.Placement (seed 1) before -> after: arena_m1_fine 16 veins/75 dep/300 Duskite, 8 of 16 straight -> 14/77/308, 0 straight, 14 distinct shapes; arena_l2 15/78/312, 6 straight -> 15/81/324, 0, 15; arena_l3 16/75/300, 8 straight -> 14/75/300, 0, 14; arena_l4 15/75/300, 8 straight -> 14/76/304, 0, 14; lengths 3 to 8. Test now checks touch (A1), span both axes (A2), distinct shapes >= 3/4 (A3) instead of chain/one bend. Build green; Ore 5/5, Dig 19/19, BarrelFuse 3/3, SecondaryObjective 1/1.

## Relations
- [[task-570-duskite-vein-chaotic-shape]] — parent global task.
