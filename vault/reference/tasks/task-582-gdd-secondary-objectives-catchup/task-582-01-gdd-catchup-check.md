---
id: task-582-01-gdd-catchup-check
description: "Doc: doc: the updated gdd lines checked against what is built; sys and bp nodes of the black box and special barrel link objective-variants"
parent: task-582-gdd-secondary-objectives-catchup
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T17:41:04Z
- waiting_for: none
- result: open

## Relations
- [[task-582-gdd-secondary-objectives-catchup]] — parent global task.
