---
id: task-590-02-black-box-double-size-capture
description: "Capture: One -game launch, one sheet of the bigger black box beside the task-577 look"
parent: task-590-black-box-double-size
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-590
- usage: included in the executor run of task-590
- runs: 1
- milestone: M2
- started: 2026-11-22T05:20:52Z
- waiting_for: none
- result: One -game launch, L_ArenaM1 1600 x 900, -RRSecondaryObjective=2 (Saved/Captures/t590_02). Sheet Saved/Captures/t590_02/compare.png beside the task-577 frame (t577_06/bbm_00.png). C1 seen: the pod reads twice its task-577 size at the game camera. C2 seen: open floor all around, rock several cells away. C3 seen: red health bar above the pod top and number 25 after rr.BlackBox.Damage 5 25. Commit b-goto fix: rr.BlackBox.Goto measured from the new face.

## Relations
- [[task-590-black-box-double-size]] — parent global task.
