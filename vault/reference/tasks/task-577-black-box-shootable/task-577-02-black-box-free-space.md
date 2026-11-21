---
id: task-577-02-black-box-free-space
description: "Cpp: layout generator places black boxes on open floor with 3 free cells around"
parent: task-577-black-box-shootable
kind: task
status: in-progress
---
# Black box destroyed by shots, readable damage, more space, new look: cpp

- goal: layout generator places black boxes on open floor with 3 free cells around
- agent: cpp
- depends_on: task-577-01-black-box-shot-damage
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), arena-grid (vault/reference/gdd/terrain/arena-grid.md), task-558-black-boxes (vault/reference/tasks/task-558-black-boxes.md)
- expected_output: see done_when
- done_when: On several generated seeds, every black box sits on open floor with at least 3 rock-free cells on every side of its 2 × 2 footprint, 8 per level, still reachable from the paths; the old burial rule is gone.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T02:19:07Z
- waiting_for: none
- result: open

## Relations
- [[task-577-black-box-shootable]] — parent global task.
