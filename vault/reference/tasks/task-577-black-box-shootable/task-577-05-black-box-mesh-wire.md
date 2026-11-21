---
id: task-577-05-black-box-mesh-wire
description: "Bp: black box actor uses the new mesh with hit flash, health bar, break-apart and beacon working on it"
parent: task-577-black-box-shootable
kind: task
status: in-progress
---
# Black box destroyed by shots, readable damage, more space, new look: bp

- goal: black box actor uses the new mesh with hit flash, health bar, break-apart and beacon working on it
- agent: bp
- depends_on: task-577-04-black-box-mesh-import
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), Art/Source/black-box/
- expected_output: see done_when
- done_when: In a game run the black box shows the owner's mesh; the white hit flash, health bar, break-apart and blinking white beacon all work on it.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T16:51:10Z
- waiting_for: none
- result: open

## Relations
- [[task-577-black-box-shootable]] — parent global task.
