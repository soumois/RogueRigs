---
id: task-562-03-capture
description: "Capture: Final -game capture of the shot trails."
parent: task-562-player-laser-shot-trail
kind: task
status: in-progress
---
# Trail on the player laser shots (burst rifle, turrets): capture

- goal: Final -game capture of the shot trails.
- agent: capture
- depends_on: task-562-02-turret-trail
- inputs: color-code (vault/reference/gdd/art-audio/color-code.md), readability-rules (vault/reference/gdd/art-audio/readability-rules.md)
- expected_output: see done_when
- done_when: C1 burst rifle bullets with green trail; C2 turret bullets with the same trail; C3 shotgun pellets white-gold, no trail; C4 no trail left hanging after impacts, impact burst and damage number readable; C5 a Shooter on screen among shots, spotted at once.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-18T09:05:49Z
- waiting_for: none
- result: open

## Relations
- [[task-562-player-laser-shot-trail]] — parent global task.
