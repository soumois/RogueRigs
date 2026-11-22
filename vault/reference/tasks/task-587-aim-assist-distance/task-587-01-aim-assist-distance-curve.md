---
id: task-587-01-aim-assist-distance-curve
description: "Cpp: Aim assist angle from the target distance per Q1, with the tests of A2 and A3"
parent: task-587-aim-assist-distance
kind: task
status: done
---
# Aim assist angle grows a little with distance: cpp

- goal: Aim assist angle from the target distance per Q1, with the tests of A2 and A3
- agent: cpp
- depends_on: none
- inputs: miner (vault/reference/gdd/player/miner.md), burst-rifle (vault/reference/gdd/weapons/burst-rifle.md), task-576-point-blank-robot-hits (vault/reference/tasks/task-576-point-blank-robot-hits.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: A1 to A3 pass; RogueRigs.Weapons tests green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-587
- usage: included in the executor run of task-587
- runs: 1
- milestone: M2
- started: 2026-11-22T04:28:34Z
- waiting_for: none
- result: Done (62c97760). WeaponStats.csv: BurstRifle AimAssistDeg 7 (near angle, 0 = off), new columns AimAssistFarDeg 10 and AimAssistNearDistance 300 (Shotgun, TurretLauncher 0). RRAimAssist::FAssistAngle::MaxDegAt: near angle up to the near distance from the Muzzle, linear to the far angle at Range; one angle per robot bounds both the cone and the turn. ARRWeapon::GetAimAssistDegAt. New test RogueRigs.Weapons.AimAssistDistance (curve; near robot at 300 uu 8.16 deg off not chosen, same angle at 1097 uu chosen, beyond its cone not, 1900 uu turned 9.62 deg, AimAssistDeg 0 off); AimAssist test only lost the flat 8-degree check (cone now read at the target distance). RogueRigs.Weapons 18/18 green incl. PointBlank and Pierce tests unchanged.

## Relations
- [[task-587-aim-assist-distance]] — parent global task.
