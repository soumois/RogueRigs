---
id: task-601-01-behaviour
description: "Cpp: Flamethrower weapon: cone tick damage per the decided values, reusable by the flame turret."
parent: task-601-flamethrower
kind: task
status: in-progress
---
# Flamethrower: short continuous cone toward the aim: cpp

- goal: Flamethrower weapon: cone tick damage per the decided values, reusable by the flame turret.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-auto-fire (vault/reference/tech/systems/combat/sys-auto-fire.md), weapons-index (vault/reference/gdd/weapons/weapons-index.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md)
- expected_output: see done_when
- done_when: Build clean; A1 and A2 hold in PIE (robots in the cone lose health per tick, one behind a rock block does not); existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T12:45:36Z
- waiting_for: none
- result: open

## Relations
- [[task-601-flamethrower]] — parent global task.
