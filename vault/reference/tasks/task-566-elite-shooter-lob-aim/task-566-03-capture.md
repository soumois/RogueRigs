---
id: task-566-03-capture
description: "Capture: check the aim in game"
parent: task-566-elite-shooter-lob-aim
kind: task
status: done
---
# Elite shooter: dotted arc aim toward the circle centre: capture

- goal: check the aim in game
- agent: capture
- depends_on: task-566-02-build
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 dotted arc to the circle centre on a near shot; C2 on a far shot; C3 no straight line from the robot; C4 arc gone after the impact.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-566
- usage: included in the executor run of task-566
- runs: 4
- milestone: M2
- started: 2026-11-20T14:29:26Z
- waiting_for: none
- result: 4 launches (t566_03_near, t566_03_far x3: the first two far runs opened the pause menu on window focus loss, third resumed it by rr.Debug.PauseMenu resume). Sheet Saved/Captures/t566_03_sheet.png. C1 seen: near shot (400 uu) red dotted arc rising from the cannon and dropping onto the circle centre, larger dots inside the circle (t566_03_near/nr_03.png). C2 seen: far shot (1050 uu) dotted arc coming down from the top of the frame onto the circle centre; its apex leaves the top of the screen at this range (t566_03_far/fr_04.png). C3 seen: no straight line from the robot; the only straight red line is the miner's own aim laser. C4 seen: arc gone on the frames after the impact ring (t566_03_near/nr_07.png). Marching is proven by the EliteAimArc test (moving dots not judgeable on stills).

## Relations
- [[task-566-elite-shooter-lob-aim]] — parent global task.
