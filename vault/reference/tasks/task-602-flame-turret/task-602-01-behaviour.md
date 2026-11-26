---
id: task-602-01-behaviour
description: "Cpp: Flame turret weapon and placed turret using the flamethrower cone per the decided values."
parent: task-602-flame-turret
kind: task
status: in-progress
---
# Flame turret: placed turret with a flamethrower: cpp

- goal: Flame turret weapon and placed turret using the flamethrower cone per the decided values.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), turret (vault/reference/gdd/weapons/turret.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md), task-601-flamethrower (vault/reference/tasks/task-601-flamethrower.md)
- expected_output: see done_when
- done_when: Build clean; A1 and A2 hold in PIE; existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T13:09:41Z
- waiting_for: none
- result: open

## Relations
- [[task-602-flame-turret]] — parent global task.
