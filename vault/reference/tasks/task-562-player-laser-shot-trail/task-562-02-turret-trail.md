---
id: task-562-02-turret-trail
description: "Bp: Give the turret laser bullets the same trail as the approved burst rifle trail."
parent: task-562-player-laser-shot-trail
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-18T09:03:28Z
- waiting_for: none
- result: open

## Relations
- [[task-562-player-laser-shot-trail]] — parent global task.
