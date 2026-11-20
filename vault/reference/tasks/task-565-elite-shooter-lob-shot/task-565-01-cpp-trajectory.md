---
id: task-565-01-cpp-trajectory
description: "Cpp: always-lob trajectory, constant speed, minimum apex, fire time so the impact lands at the full circle"
parent: task-565-elite-shooter-lob-shot
kind: task
status: in-progress
---
# Elite shooter: visible lob shot timed to the circle: cpp

- goal: always-lob trajectory, constant speed, minimum apex, fire time so the impact lands at the full circle
- agent: cpp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), ground-telegraph (vault/reference/gdd/art-audio/ground-telegraph.md), sys-ground-telegraph (vault/reference/tech/systems/combat/sys-ground-telegraph.md), task-556-elite-shooter (vault/reference/tasks/task-556-elite-shooter.md)
- expected_output: see done_when
- done_when: Automated test or logged run shows, at a near, mid and far target: lob apex >= the minimum, same horizontal speed, impact time = circle full time within one frame, shot before the circle for a flight over 1.5 s; launch angle exposed for the arm; build green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T11:55:43Z
- waiting_for: none
- result: open

## Relations
- [[task-565-elite-shooter-lob-shot]] — parent global task.
