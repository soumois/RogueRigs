---
id: task-565-02-bp-arm
description: "Bp: elite shooter arm raised to the launch angle at the shot"
parent: task-565-elite-shooter-lob-shot
kind: task
status: in-progress
---
# Elite shooter: visible lob shot timed to the circle: bp

- goal: elite shooter arm raised to the launch angle at the shot
- agent: bp
- depends_on: task-565-01-cpp-trajectory
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), enemy-shooter (vault/reference/gdd/enemies/enemy-shooter.md)
- expected_output: see done_when
- done_when: At each shot the elite shooter arm points along the launch angle, higher for a higher arc, then returns; regular shooter unchanged.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T12:04:46Z
- waiting_for: none
- result: open

## Relations
- [[task-565-elite-shooter-lob-shot]] — parent global task.
