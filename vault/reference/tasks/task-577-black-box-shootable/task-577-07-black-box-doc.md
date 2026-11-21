---
id: task-577-07-black-box-doc
description: "Doc: sys and bp nodes of the black box updated"
parent: task-577-black-box-shootable
kind: task
status: done
---
# Black box destroyed by shots, readable damage, more space, new look: doc

- goal: sys and bp nodes of the black box updated
- agent: doc
- depends_on: task-577-06-black-box-capture
- inputs: task-558-black-boxes (vault/reference/tasks/task-558-black-boxes.md), objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: The sys-* and bp-* nodes describing the black box and its generator placement state the new rules, mesh and feedback as built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-577
- usage: included in the executor run of task-577
- runs: 1
- milestone: M2
- started: 2026-11-21T17:02:10Z
- waiting_for: none
- result: Done. sys-objectives-black-boxes rewritten (pods on open floor, FreeCells 3, spawn clearance, Health 150, shot and explosion damage, hit flash, health bar widget, damage numbers, break debris, count at destruction, chip reward, debug commands, tests, owner 'dalles' decision); bp-black-box (SM_BlackBoxPod, slots, beacon and slot blink, flash and bar defaults); bp-arena-grid, sys-objectives-secondary (Health, FreeCells columns) and sys-explosions (DamageBlackBoxesInRadius, PlayBlockDebris) updated; lint clean. Budget ALERT carried.

## Relations
- [[task-577-black-box-shootable]] — parent global task.
