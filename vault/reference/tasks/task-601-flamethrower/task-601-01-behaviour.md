---
id: task-601-01-behaviour
description: "Cpp: Flamethrower weapon: cone tick damage per the decided values, reusable by the flame turret."
parent: task-601-flamethrower
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-601
- usage: included in the executor run of task-601
- runs: 1
- milestone: M2
- started: 2026-11-26T12:45:36Z
- waiting_for: none
- result: Build clean; ARRFlamethrower (row Flamethrower: 4 dmg/tick, 8 ticks/s, 40-tick magazine, 2.5 s reload, Range 350, SpreadDeg 20 half angle, crit as rifle) fires one cone tick per auto-fire shot from the shown Muzzle along the aim on every robot inside, none behind a rock (grid sight from the miner axis), crit per robot, no burn; reusable RRFlameCone + URRFlameLookComponent for task-602. Tests: RogueRigs.Weapons 40/40 (Flamethrower 5 new), RogueRigs.Upgrades.WeaponCards 5/5. A1/A2 checked in world-tick tests; in-game view at the capture subtask.

## Relations
- [[task-601-flamethrower]] — parent global task.
