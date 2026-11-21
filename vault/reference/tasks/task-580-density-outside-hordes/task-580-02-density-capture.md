---
id: task-580-02-density-capture
description: "Capture: One after run of L_ArenaM1 and one sheet compared with the baseline run and the owner video."
parent: task-580-density-outside-hordes
kind: task
status: done
---
# Moins de robots collés au mineur entre les hordes: capture

- goal: One after run of L_ArenaM1 and one sheet compared with the baseline run and the owner video.
- agent: capture
- depends_on: task-580-01-spawn-density-values
- inputs: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4, C:\Users\soumo\Videos\2026-11-13 21-49-05.mp4
- expected_output: see done_when
- done_when: One sheet, frames between the first pack and the first horde at the run times of the baseline, set beside frames of the owner video around 3:15-4:00: C1 more free floor around the miner than before; C2 no robot appears inside the view (spawns come from off screen); C3 the first horde still arrives with its banner and front as before. Sheet path and verdict in result, sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-580
- usage: included in the executor run of task-580
- runs: 2
- milestone: M2
- started: 2026-11-21T02:00:05Z
- waiting_for: none
- result: Sheet Saved/Captures/Task580After/sheet-before-after-owner.png (row 1 owner video 3:20 / 3:40 / 4:00, 3:20 is the first-death screen; row 2 baseline at about 40 / 60 / 80 s; row 3 after at the same times). C1 seen: at 60 and 80 s the after frames hold 1-2 robots near the miner against a pack in contact before; at 40 s both show robots near him (after: a pack being shot). Measured: 9.08 -> 6.17 robots within 1500 uu (subtask 01). C2 seen in the log, consistent on the frames: every non-horde spawn 410-900 uu and relocation 403-896 uu beyond the view, no robot standing at a screen edge in the after frames. C3 ambiguous: one more launch (Saved/Captures/Task580Horde, horde forced with rr.Debug.HordeGauge 70) shows the HORDE INCOMING! banner and the Kessler-Voss line on 4 frames; the front was logged (40 robots from side 4 at 58.1 s, 48 at 115.1 s in the after run) but its carpet had not reached the screen by the last frame (about 4 s after the front, spawned 400-900 uu off screen), so the arrival of the front is not seen; goes to the owner. Launches: 2 (after, horde); images opened: 3 sheets. Over the light budget (ALERT at subtask 01: 45 turns, 0.74 M): cause, a baseline run plus instrumentation (near count, band log) needed before the value change, and 4 test files' expectations.

## Relations
- [[task-580-density-outside-hordes]] — parent global task.
