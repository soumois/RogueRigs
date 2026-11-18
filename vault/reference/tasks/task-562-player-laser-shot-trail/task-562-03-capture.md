---
id: task-562-03-capture
description: "Capture: Final -game capture of the shot trails."
parent: task-562-player-laser-shot-trail
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-562
- usage: included in the executor run of task-562
- runs: 1
- milestone: M2
- started: 2026-11-18T09:05:49Z
- waiting_for: none
- result: Capture Saved/Captures/task562-final (1 launch, 14 frames; zoom Saved/Scratch/task562/final-zoom.png). C1 seen: rifle bullets with green tapering trail (a0, a3, a4). C2 seen: turret bullets carry the same trail (a0 lower streak from the turret, a3 two streaks, a6). C3 seen: shotgun pellets are short white-gold dashes with no trail (a6, b1, right of the Heavy). C4 seen: no streak left after impacts, impact burst and damage numbers readable (a4, b4). C5 seen: the acid-green Shooter with its red targeting line stands out at once at the top among shots (contact sheet a0-a7, b0-b5).

## Relations
- [[task-562-player-laser-shot-trail]] — parent global task.
