---
id: task-566-02-build
description: "Cpp: dotted arc on every elite shot, straight line removed"
parent: task-566-elite-shooter-lob-aim
kind: task
status: done
---
# Elite shooter: dotted arc aim toward the circle centre: cpp

- goal: dotted arc on every elite shot, straight line removed
- agent: cpp
- depends_on: task-566-01-preview
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), sys-ground-telegraph (vault/reference/tech/systems/combat/sys-ground-telegraph.md)
- expected_output: see done_when
- done_when: Every elite shot shows the dotted arc to the circle centre, near and far; no straight aim line; gone at the impact or the robot death; build green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-566
- usage: included in the executor run of task-566
- runs: 1
- milestone: M2
- started: 2026-11-20T14:26:47Z
- waiting_for: none
- result: Commit e1e19de2. ARREliteShell::UpdateAimArc each frame while the zone shows: dots every 60 uu of arc length marching from the cannon toward the impact at AimArcMarchSpeed 240 uu/s (one step per 0.25 s, owner 'Points qui avancent'), fixed dot on the zone centre, dots inside the zone radius x1.6 (AimArcZoneDotScale, readability note); instances updated in place (BatchUpdateInstancesTransforms) unless the count changes. Path along the shell trajectory kept. Elite never uses LaserBeam. New test RogueRigs.Shooter.EliteAimArc (300/1300 uu: shown exactly with the zone, ends on the centre, starts at the cannon, middle dot above the chord, dots move, gone at impact, no laser shot; robot destroyed -> shell and arc gone). verify: build + RogueRigs.Shooter 10/10.

## Relations
- [[task-566-elite-shooter-lob-aim]] — parent global task.
