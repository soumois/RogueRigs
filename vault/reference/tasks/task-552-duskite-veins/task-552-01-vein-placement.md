---
id: task-552-01-vein-placement
description: "Cpp: Place Duskite as veins per the decided values instead of the uniform deposit scatter, values in the ore table"
parent: task-552-duskite-veins
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-14T14:29:46Z
- waiting_for: none
- result: open

## Relations
- [[task-552-duskite-veins]] — parent global task.
