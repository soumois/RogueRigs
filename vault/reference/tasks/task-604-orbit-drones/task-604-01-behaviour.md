---
id: task-604-01-behaviour
description: "Cpp: Orbit drones weapon: orbiting bodies with touch damage per the decided values."
parent: task-604-orbit-drones
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-604
- usage: included in the executor run of task-604
- runs: 1
- milestone: M2
- started: 2026-11-26T13:50:04Z
- waiting_for: none
- result: Build clean. ARROrbitDrones (Source/RogueRigs/Weapons/RROrbitDrones.*): passive weapon, drones = MagazineSize (3) evenly spaced on the CSV Radius orbit (180) around the miner axis at DroneHeight 170 above his floor, one turn per OrbitPeriod 2 s, following him (post-physics tick); touch radius 30 + robot radius (2D), CSV Damage 15 per touch, crit rolled per hit, same drone/same robot at most once per 1/FireRate (0.5 s); no rock check and no collision (flies over blocks, never hit or blocked); helper drone untouched. CSV row OrbitDrones (DisplayName Escort drones), catalogue entry, icon mapping Escort drones -> T_Icon_orbit_drones. ARRWeapon::UsesUpgradeStat (default all) filters targeted cards; drones: Damage, FireRate, CritChance, CritDamage, MagazineSize (no reload/pierce card). Tests RogueRigs.Weapons.OrbitDrones 3/3, RogueRigs.Weapons 45/45, RogueRigs.Upgrades 16/16. PIE check of A1-A3 done with the Blueprint in task-604-02 (native class has no drone mesh). Commit e482b293.

## Relations
- [[task-604-orbit-drones]] — parent global task.
