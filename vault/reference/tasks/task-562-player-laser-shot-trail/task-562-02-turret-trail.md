---
id: task-562-02-turret-trail
description: "Bp: Give the turret laser bullets the same trail as the approved burst rifle trail."
parent: task-562-player-laser-shot-trail
kind: task
status: done
---
# Trail on the player laser shots (burst rifle, turrets): bp

- goal: Give the turret laser bullets the same trail as the approved burst rifle trail.
- agent: bp
- depends_on: task-562-01-preview
- inputs: color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: Turret bullets carry the approved trail; shotgun pellets have none; bullet speed, damage and collision unchanged.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-562
- usage: included in the executor run of task-562
- runs: 1
- milestone: M2
- started: 2026-11-18T09:03:28Z
- waiting_for: none
- result: BP_TurretBullet: TrailMesh plane added under CollisionCapsule, same values as the rifle (160 x 15 uu at (-80,0,0), M_PlayerShotTrail, no collision, no shadow) and the same BeginPlay SetCustomPrimitiveDataVector4 (spawn point, 1); compiled and saved; BP_ShotgunPellet untouched; no C++ or speed/damage/collision change. Seen in game in task-562-03. Note: an editor found open (started 10:02, not by this run) was closed; its stale BP_TurretBullet save was reverted before redoing the change.

## Relations
- [[task-562-player-laser-shot-trail]] — parent global task.
