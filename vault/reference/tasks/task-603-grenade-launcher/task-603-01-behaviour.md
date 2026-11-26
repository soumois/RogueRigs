---
id: task-603-01-behaviour
description: "Cpp: Grenade launcher weapon reusing the grenade projectile and explosion per the decided values."
parent: task-603-grenade-launcher
kind: task
status: done
---
# Grenade launcher: automatic, a bit weaker than the grenade: cpp

- goal: Grenade launcher weapon reusing the grenade projectile and explosion per the decided values.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-projectiles (vault/reference/tech/systems/combat/sys-projectiles.md), sys-explosions (vault/reference/tech/systems/combat/sys-explosions.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md), task-598-grenade (vault/reference/tasks/task-598-grenade.md)
- expected_output: see done_when
- done_when: Build clean; A1 to A3 hold in PIE; existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-603
- usage: included in the executor run of task-603
- runs: 1
- milestone: M2
- started: 2026-11-26T13:28:55Z
- waiting_for: none
- result: fb08c198: ARRGrenadeLauncher auto weapon (FireOnce throws ARRGrenadeShell with the grenade throw rules, now shared in Projectiles/RRGrenadeThrow, grenade refactored onto it), CSV row GrenadeLauncher (provisional values of Q1, projectile speed 1500 as the grenade), native catalogue entry, icon mapping Grenade launcher -> T_Icon_grenade_launcher; build clean; tests RogueRigs.Weapons 42/42 (GrenadeLauncher.AutoThrow and .Magazine cover A1-A3, grenade tests unchanged pass), Upgrades.WeaponCards 5/5. PIE look checked in 02 with the Blueprint.

## Relations
- [[task-603-grenade-launcher]] — parent global task.
