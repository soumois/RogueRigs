---
id: task-613-01-auto-throw
description: "Cpp: Grenade becomes an auto weapon with the owner values; click-weapon set, card filter, HUD slot and card text follow"
parent: task-613-grenade-auto-weapon
kind: task
status: done
---
# Grenade becomes an auto weapon: 50 damage, 1 grenade, reload 2.5 s: cpp

- goal: Grenade becomes an auto weapon with the owner values; click-weapon set, card filter, HUD slot and card text follow
- agent: cpp
- depends_on: none
- inputs: grenade (vault/reference/gdd/weapons/grenade.md), grenade-launcher (vault/reference/gdd/weapons/grenade-launcher.md), weapons-index (vault/reference/gdd/weapons/weapons-index.md), upgrades (vault/reference/gdd/weapons/upgrades.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), bp-grenade (vault/reference/tech/blueprints/player/bp-grenade.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md), Content/RogueRigs/Data/Tables/WeaponStats.csv
- expected_output: see done_when
- done_when: A1 to A6 hold: CSV row Grenade at Damage 50, MagazineSize 1, ReloadTime 2.5; the grenade throws on its own at the aim in a run and is no longer a click weapon (card filter, click bindings, HUD click slots); card text set; Blueprints that the class change touches still load and compile; build green, broken tests updated and passing.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-613
- usage: included in the executor run of task-613
- runs: 1
- milestone: M2
- started: 2026-11-27T17:40:48Z
- waiting_for: none
- result: ARRGrenadeWeapon now derives from ARRWeapon (FireOnce throws with RRGrenadeThrow, no muzzle flash, ThrowCount), so it auto-fires, is no click weapon (binding, card filter, HUD click slots follow the class); CSV Grenade 50/1/2.5; card text Q4; Grenade.Throw test rewritten for auto throw + magazine/reload, click and card tests assert the grenade is not a click weapon and stays acquirable at two click weapons; BP_Grenade compiles up to date; build OK, RogueRigs.Weapons 46/46 (commit 4f39f7c01).

## Relations
- [[task-613-grenade-auto-weapon]] — parent global task.
