---
id: task-590-01-black-box-double-size-scale
description: "Cpp: Black box at twice its size with collision and placement per Q4"
parent: task-590-black-box-double-size
kind: task
status: done
---
# Black box twice as big: cpp

- goal: Black box at twice its size with collision and placement per Q4
- agent: cpp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), task-577-black-box-shootable (vault/reference/tasks/task-577-black-box-shootable.md), task-578-special-barrel-new-mesh (vault/reference/tasks/task-578-special-barrel-new-mesh.md), bp-black-box (vault/reference/tech/blueprints/world/bp-black-box.md), bp-arena-grid (vault/reference/tech/blueprints/world/bp-arena-grid.md)
- expected_output: see done_when
- done_when: A1 to A3 pass; black box and placement tests green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-590
- usage: included in the executor run of task-590
- runs: 1
- milestone: M2
- started: 2026-11-22T05:14:18Z
- waiting_for: none
- result: Commit 36786505. ARRArenaGrid BlackBoxCells 4 (4 x 4 cells, was 2 x 2; placement square, FreeCells rings from the new edge, centre, explosion reach, destruction all read it), BlackBoxHeight 90 -> 180, BlackBoxDamageNumberHeight 130 -> 200; ARRBlackBox BodyScale 2 (pod 260 x 242 x 142 cm), HealthBarHeight 105 -> 175; RRAimAssist black box outline = GetBlackBoxHalfExtent (real footprint), search margin max(2, BlackBoxCells). Build OK; RogueRigs.BlackBox 3/3 (4 x 4 cells, 3 free rings, pod x2 within its square, 8 per level on fine, l2, l3, l4), RogueRigs.Weapons 20/20 (AimAssistObjects spot finder now uses the square's projected width), RogueRigs.SecondaryObjective 1/1.

## Relations
- [[task-590-black-box-double-size]] — parent global task.
