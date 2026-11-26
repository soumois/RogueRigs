---
id: task-604-01-behaviour
description: "Cpp: Orbit drones weapon: orbiting bodies with touch damage per the decided values."
parent: task-604-orbit-drones
kind: task
status: in-progress
---
# Orbit drones: 3 drones circling the miner and damaging robots: cpp

- goal: Orbit drones weapon: orbiting bodies with touch damage per the decided values.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), drone (vault/reference/gdd/player/drone.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md)
- expected_output: see done_when
- done_when: Build clean; A1 to A3 hold in PIE (robots touched lose health at most once per interval per drone); existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T13:50:04Z
- waiting_for: none
- result: open

## Relations
- [[task-604-orbit-drones]] — parent global task.
