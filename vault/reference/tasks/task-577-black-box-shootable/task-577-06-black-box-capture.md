---
id: task-577-06-black-box-capture
description: "Capture: game captures of the new black box before, during and after shots"
parent: task-577-black-box-shootable
kind: task
status: in-progress
---
# Black box destroyed by shots, readable damage, more space, new look: capture

- goal: game captures of the new black box before, during and after shots
- agent: capture
- depends_on: task-577-05-black-box-mesh-wire
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 a black box with the new mesh stands on open floor with free space all around and its white beacon; C2 a frame during fire shows the white flash or sparks, damage numbers and the health bar above it; C3 a frame after destruction shows the pieces and the data chip, with BLACK BOXES one higher; C4 no kamikaze is near when it breaks. Frames sent to the owner with the before look.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T17:00:46Z
- waiting_for: none
- result: open

## Relations
- [[task-577-black-box-shootable]] — parent global task.
