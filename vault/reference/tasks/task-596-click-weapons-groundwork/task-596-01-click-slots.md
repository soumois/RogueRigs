---
id: task-596-01-click-slots
description: "Cpp: Click-weapon kind, left/right click and trigger binding by acquisition order, turret launcher as click weapon, card filter, Radius column; input assets included."
parent: task-596-click-weapons-groundwork
kind: task
status: done
---
# Click weapons: two mouse-click slots, card filter, Radius stat: cpp

- goal: Click-weapon kind, left/right click and trigger binding by acquisition order, turret launcher as click weapon, card filter, Radius column; input assets included.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), sys-player (vault/reference/tech/systems/core/sys-player.md), weapons-index (vault/reference/gdd/weapons/weapons-index.md), upgrades (vault/reference/gdd/weapons/upgrades.md), turret (vault/reference/gdd/weapons/turret.md)
- expected_output: see done_when
- done_when: A1 to A6 hold: build clean; existing weapon, turret and upgrade tests pass (expectations broken by the change updated only); in PIE, the turret launcher taken from a card places a turret on its mouse click, a second click weapon (a test class is enough until 598 exists) answers the other click, and no click-weapon card is drawn with two owned.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-596
- usage: included in the executor run of task-596
- runs: 1
- milestone: M2
- started: 2026-11-26T07:37:55Z
- waiting_for: none
- result: Done (commit 47ee375e). ARRClickWeapon base (charges, one-at-a-time recharge, UseClick, OnClickChargesChanged) moved out of the turret launcher, which now derives from it; ARRMiner GetClickWeapon/UseClickWeapon/GetClickWeaponCount/MaxClickWeapons 2, CanAcquireWeapon filters click weapons at the limit; controller left click + right trigger = slot 0, right click + left trigger = slot 1 (E and face button removed); WeaponStats.csv Radius column (0 on current rows), ARRWeapon::GetRadius copied to turrets; ARRDebugClickWeapon stand-in. Build clean; tests Weapons 25/25 (new ClickWeapons 5), Turret 7/7, Upgrades 16/16, HUD 16/16, Player 4/4, Integration.PlaceTurretInputKillsRobot 1/1. Game capture task596_click: launcher taken from the level-5 card, right click placed turrets (2 charges, third press nothing), left click and right trigger fired the debug weapon, level-10 offer held only the shotgun weapon card.

## Relations
- [[task-596-click-weapons-groundwork]] — parent global task.
