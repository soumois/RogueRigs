---
id: task-590-02-black-box-double-size-capture
description: "Capture: One -game launch, one sheet of the bigger black box beside the task-577 look"
parent: task-590-black-box-double-size
kind: task
status: todo
---
# Black box twice as big: capture

- goal: One -game launch, one sheet of the bigger black box beside the task-577 look
- agent: capture
- depends_on: task-590-01-black-box-double-size-scale
- inputs: task-577-black-box-shootable (vault/reference/tasks/task-577-black-box-shootable.md)
- expected_output: see done_when
- done_when: C1 the black box is clearly twice its earlier size at the game camera; C2 free floor around it, not in rock; C3 health bar above it after a hit; sheet sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: open
- waiting_for: none
- result: open

## Relations
- [[task-590-black-box-double-size]] — parent global task.
