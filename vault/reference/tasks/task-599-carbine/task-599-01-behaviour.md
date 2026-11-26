---
id: task-599-01-behaviour
description: "Cpp: Carbine weapon row and class per the decided values."
parent: task-599-carbine
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-599
- usage: included in the executor run of task-599
- runs: 1
- milestone: M2
- started: 2026-11-26T08:44:33Z
- waiting_for: none
- result: ARRCarbine (auto, CSV row Carbine: Damage 60, FireRate 0.8, magazine 5, reload 3 s, Range 1200, speed 4000, Pierce 10, crit 0.10/2.0, rifle aim assist) and ARRCarbineBullet; fires through ARRWeapon::FireOnce from the shown Muzzle; native catalogue entry, icon mapping Carbine -> T_Icon_carbine. Build OK; RogueRigs.Weapons 31/31 (new Carbine.Fire, Carbine.Pierce: one bullet hits 10 robots in a line, not the 11th; Carbine.StopsOnRock) and RogueRigs.Upgrades 16/16 pass. In-game check of A1 at the Muzzle done with the BP in 02/05.

## Relations
- [[task-599-carbine]] — parent global task.
