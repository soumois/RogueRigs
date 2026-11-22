---
id: task-588-02-aim-laser-raw-aim-capture
description: "Capture: One -game run: laser on the cursor, shots bending to robots, frames to the owner"
parent: task-588-aim-laser-raw-aim
kind: task
status: in-progress
---
# Aim laser never moved by the aim assist; only the bullets turn: capture

- goal: One -game run: laser on the cursor, shots bending to robots, frames to the owner
- agent: capture
- depends_on: task-588-01-aim-laser-raw-aim-fix
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md)
- expected_output: see done_when
- done_when: C1 cursor to the right of a robot (close, then far): laser on the cursor, the shot deflected to the robot hits its right side, impact just inside the edge, not its centre; C2 cursor over a close robot: laser passes under the cursor, no snap, the robot is hit; C3 cursor moved across a robot over a few frames: laser direction continuous; frames sent to the owner, unverified points said.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-22T04:47:01Z
- waiting_for: none
- result: open

## Relations
- [[task-588-aim-laser-raw-aim]] — parent global task.
