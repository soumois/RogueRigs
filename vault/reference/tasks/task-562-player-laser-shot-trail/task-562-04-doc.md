---
id: task-562-04-doc
description: "Doc: Update the sys-* and bp-* nodes of the burst rifle and turret shot visuals changed by the trail."
parent: task-562-player-laser-shot-trail
kind: task
status: done
---
# Trail on the player laser shots (burst rifle, turrets): doc

- goal: Update the sys-* and bp-* nodes of the burst rifle and turret shot visuals changed by the trail.
- agent: doc
- depends_on: task-562-03-capture
- inputs: tech-index (vault/reference/tech/tech-index.md)
- expected_output: see done_when
- done_when: The sys-* and bp-* nodes of the assets touched describe the trail as built (found by descent from tech-index); lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-562
- usage: included in the executor run of task-562
- runs: 1
- milestone: M2
- started: 2026-11-18T09:06:43Z
- waiting_for: none
- result: New bp-player-shot-trail-material (M_PlayerShotTrail, TrailMesh 160 x 15 uu, BeginPlay spawn-point clip, builder Tools/unreal/shot_trail.py) under blueprints-fx-index; bp-projectile and bp-turret list TrailMesh, the BeginPlay call and the new asset; sys-projectiles trail line; lint clean. Commit 55d527d5.

## Relations
- [[task-562-player-laser-shot-trail]] — parent global task.
