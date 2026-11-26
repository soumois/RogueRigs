---
id: task-600-01-behaviour
description: "Cpp: Homing SMG weapon: lock, staggered round-robin salvo, homing bullets, retarget on death, per the decided values."
parent: task-600-homing-smg
kind: task
status: in-progress
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo: cpp

- goal: Homing SMG weapon: lock, staggered round-robin salvo, homing bullets, retarget on death, per the decided values.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-projectiles (vault/reference/tech/systems/combat/sys-projectiles.md), sys-auto-fire (vault/reference/tech/systems/combat/sys-auto-fire.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md)
- expected_output: see done_when
- done_when: Build clean; A1 to A4 hold in PIE or tests (5 targets get 3 bullets each; killing a target mid-salvo moves its bullets; a robot coming closer after lock is ignored); existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T09:11:35Z
- waiting_for: none
- result: open

## Relations
- [[task-600-homing-smg]] — parent global task.
