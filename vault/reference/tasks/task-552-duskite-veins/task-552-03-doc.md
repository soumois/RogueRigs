---
id: task-552-03-doc
description: "Doc: Update the deposit placement doc"
parent: task-552-duskite-veins
kind: task
status: done
---
# Duskite in long veins, richer far from the spawn: doc

- goal: Update the deposit placement doc
- agent: doc
- depends_on: task-552-02-capture
- inputs: sys-grid-deposits (vault/reference/tech/systems/world/sys-grid/sys-grid-deposits.md)
- expected_output: see done_when
- done_when: sys-grid-deposits describes the vein placement and its table columns as built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-552
- usage: included in the executor run of task-552
- runs: 1
- milestone: M2
- started: 2026-11-14T14:44:38Z
- waiting_for: none
- result: Done (22f4c89c). sys-grid-deposits: deposits bullet rewritten for the new OreTypes.csv columns (VeinBlockTarget, VeinCountMax, VeinLengthMin, VeinLengthMax), VeinId, GetPlacedVeinCount, and a new veins bullet (PlaceOreVeins rule, per-layout figures, capture). sys-tests-dig-ore: Ore.TableRow and Ore.Placement as rewritten. Lint clean.

## Relations
- [[task-552-duskite-veins]] — parent global task.
