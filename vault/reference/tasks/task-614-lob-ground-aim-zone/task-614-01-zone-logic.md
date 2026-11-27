---
id: task-614-01-zone-logic
description: "Cpp: Per-weapon opt-in and the zone geometry: strip end, range split and landing points"
parent: task-614-lob-ground-aim-zone
kind: task
status: done
---
# Ground aim zone for lobbed weapons: strip along the aim line and landing circle: cpp

- goal: Per-weapon opt-in and the zone geometry: strip end, range split and landing points
- agent: cpp
- depends_on: none
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), grenade (vault/reference/gdd/weapons/grenade.md), grenade-launcher (vault/reference/gdd/weapons/grenade-launcher.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: A1, A2 and A3 hold in code: the opt-in is set for the grenade and the grenade launcher only; the strip end uses the throw stop rule; each landing point equals the point the weapon's throw uses; build green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-614
- usage: included in the executor run of task-614
- runs: 1
- milestone: M2
- started: 2026-11-27T17:48:21Z
- waiting_for: none
- result: URRGroundAimZoneComponent (AimIndicator/, default subobject GroundAimZone of ARRMiner, hidden in HandleDeath); ARRWeapon bShowsGroundAimZone (on in ARRGrenadeWeapon and ARRGrenadeLauncher) and virtual GetGroundAimLanding (their ComputeThrow landing on the floor); strip from the miner axis to ARRArenaGrid::GetClearDistance (throw stop rule, robots ignored) or TraceReach 10000, bright part up to the longest Range; build OK, tests RogueRigs.Weapons.GroundAimZone (new) and RogueRigs.Weapons.Grenade 6/6 pass.

## Relations
- [[task-614-lob-ground-aim-zone]] — parent global task.
