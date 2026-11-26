---
id: task-597-01-behaviour
description: "Cpp: Arc turret weapon and its placed turret: area pulse damage per the decided values, built on the turret launcher rules."
parent: task-597-arc-turret
kind: task
status: done
---
# Arc turret: placed turret dealing area damage, electric look: cpp

- goal: Arc turret weapon and its placed turret: area pulse damage per the decided values, built on the turret launcher rules.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), turret (vault/reference/gdd/weapons/turret.md), task-596-click-weapons-groundwork (vault/reference/tasks/task-596-click-weapons-groundwork.md)
- expected_output: see done_when
- done_when: Build clean; A1 and A2 hold in PIE (robots inside Radius lose health per pulse, one behind a rock block does not); existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 6, cache write 19971, cache read 23165, output 2149
- usage: turns 3, context start 8k peak 20k, resumes 0, 0 min, units 0.04 M, USD 0.15
- runs: 1
- milestone: M2
- started: 2026-11-26T07:55:24Z
- waiting_for: none
- result: 75e0937b: ARRArcTurretLauncher (ARRTurretLauncher, row ArcTurret, TurretClass ARRArcTurret) and ARRArcTurret (Range = Radius; each FireOnce = one pulse applying the damage spec to every robot within Radius in grid sight, crit per robot, OnArcPulse(ArcOrigin, HitLocations, Radius) BP event); InitFromLauncher virtual; WeaponStats row ArcTurret (8, 2/s, crit 0.05/1.5, 2 charges, 8 s, Range 300, lifetime 12, Radius 300, DisplayName Arc turret); native catalogue entry (text passed style-guide); icon key Arc turret -> T_Icon_arc_turret; FindTurretLauncher and HUD legacy binding skip the arc launcher. Build OK; RogueRigs.Turret 9/9 (new Arc.Launcher, Arc.Pulse: two robots in reach hit every pulse, one behind a rock within Radius and one beyond Radius never), Upgrades.WeaponCards 5/5, Weapons.ClickWeapons 5/5. A1/A2 checked in a test game world; PIE look in 02.

## Relations
- [[task-597-arc-turret]] — parent global task.
