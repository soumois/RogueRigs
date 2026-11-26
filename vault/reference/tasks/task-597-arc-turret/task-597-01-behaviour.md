---
id: task-597-01-behaviour
description: "Cpp: Arc turret weapon and its placed turret: area pulse damage per the decided values, built on the turret launcher rules."
parent: task-597-arc-turret
kind: task
status: in-progress
---
# Arc turret: placed turret dealing area damage, electric look: cpp

- goal: Arc turret weapon and its placed turret: area pulse damage per the decided values, built on the turret launcher rules.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), turret (vault/reference/gdd/weapons/turret.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md)
- expected_output: see done_when
- done_when: Build clean; A1 and A2 hold in PIE (robots inside Radius lose health per pulse, one behind a rock block does not); existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T07:55:24Z
- waiting_for: none
- result: open

## Relations
- [[task-597-arc-turret]] — parent global task.
