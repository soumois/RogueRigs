---
id: task-598-01-behaviour
description: "Cpp: Grenade weapon and its thrown projectile with the radius explosion per the decided values and task-596 Q7."
parent: task-598-grenade
kind: task
status: in-progress
---
# Grenade: click-thrown grenade exploding in a radius: cpp

- goal: Grenade weapon and its thrown projectile with the radius explosion per the decided values and task-596 Q7.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-projectiles (vault/reference/tech/systems/combat/sys-projectiles.md), sys-explosions (vault/reference/tech/systems/combat/sys-explosions.md), explosions (vault/reference/gdd/terrain/explosions.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md)
- expected_output: see done_when
- done_when: Build clean; A1 to A3 hold in PIE (robots in Radius damaged, miner and blocks untouched, grenade stops on rock); existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T08:26:59Z
- waiting_for: none
- result: open

## Relations
- [[task-598-grenade]] — parent global task.
