---
id: task-602-01-behaviour
description: "Cpp: Flame turret weapon and placed turret using the flamethrower cone per the decided values."
parent: task-602-flame-turret
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-602
- usage: included in the executor run of task-602
- runs: 1
- milestone: M2
- started: 2026-11-26T13:09:41Z
- waiting_for: none
- result: Build clean. ARRFlameTurretLauncher (row FlameTurret, click weapon, charges 2, recharge 10 s, lifetime 12 s) places ARRFlameTurret: locks the nearest robot within Range in grid sight (ARRTurret rules), each shot is one RRFlameCone tick (apex Muzzle, axis to the target, Range 350, half angle 20, 8 ticks/s) on every robot inside; URRFlameLookComponent sprays while locked. Catalogue entry, icon mapping Flame turret, bullet-launcher lookups skip it. Tests RogueRigs.Turret 11/11 (new Turret.Flame.Launcher and .Cone), Upgrades.WeaponCards 5/5, Weapons 40/40. PIE check done with the Blueprint in 02.

## Relations
- [[task-602-flame-turret]] — parent global task.
