---
id: task-599-01-behaviour
description: "Cpp: Carbine weapon row and class per the decided values."
parent: task-599-carbine
kind: task
status: in-progress
---
# Carbine: slow, 5 rounds, heavy damage, pierce 10: cpp

- goal: Carbine weapon row and class per the decided values.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-projectiles (vault/reference/tech/systems/combat/sys-projectiles.md), sys-auto-fire (vault/reference/tech/systems/combat/sys-auto-fire.md), burst-rifle (vault/reference/gdd/weapons/burst-rifle.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md)
- expected_output: see done_when
- done_when: Build clean; A1 and A2 hold in PIE (one bullet hits 10 robots in a line, not the 11th); existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T08:44:33Z
- waiting_for: none
- result: open

## Relations
- [[task-599-carbine]] — parent global task.
