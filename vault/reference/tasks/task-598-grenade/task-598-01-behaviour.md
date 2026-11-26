---
id: task-598-01-behaviour
description: "Cpp: Grenade weapon and its thrown projectile with the radius explosion per the decided values and task-596 Q7."
parent: task-598-grenade
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-598
- usage: included in the executor run of task-598
- runs: 1
- milestone: M2
- started: 2026-11-26T08:26:59Z
- waiting_for: none
- result: Grenade code done (8aa2db53): ARRGrenadeWeapon (click weapon, row Grenade: Damage 60, Radius 200, Range 900, ProjectileSpeed 1500 so 0.6 s at Range, 3 charges, ReloadTime 4, crit as rifle) throws ARRGrenadeShell on a parabola (apex 220 uu) to the mouse aim point capped at Range, landing 15 uu before the first block on the line; explosion hits every living robot within Radius (crit per robot), barrels/black boxes as shot damage, never the miner, breaks no block, barrel explosion FX sized to GetVisualRadius, no shake. Catalogue entry, icon mapping Grenade->T_Icon_grenade, HUD slot shows charges for every click weapon. Tests RogueRigs.Weapons.Grenade 3/3, RogueRigs.Weapons 28/28, Upgrades.WeaponCards 5/5, HUD 16/16, Turret 9/9 pass; PIE look checked in 02 and 05.

## Relations
- [[task-598-grenade]] — parent global task.
