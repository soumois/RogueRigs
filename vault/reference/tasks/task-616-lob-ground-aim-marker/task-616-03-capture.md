---
id: task-616-03-capture
description: "Capture: One -game capture of the ground aim marker"
parent: task-616-lob-ground-aim-marker
kind: task
status: done
---
# Ground aim marker: one small circle at the cursor distance on the aim line, replacing the strip and landing circles: capture

- goal: One -game capture of the ground aim marker
- agent: capture
- depends_on: task-616-02-marker-look
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), Saved/Captures/task614-sheet/sheet.png
- expected_output: see done_when
- done_when: Frames from one -game run, compared with the task-614 sheet: C1 one small teal ring on the floor on the aim line at the cursor distance, no strip, no line, no Radius circle, with both lobbed weapons owned; C2 cursor beyond a wall or rock: the ring sits at the wall face, not over it; C3 cursor beyond the longest Range: the ring is visibly dimmer; C4 the ring is clearly smaller than the miner and readable; C5 red laser and its dot unchanged; C6 hidden after the miner dies. Mouse aim (rr.Debug.AimCursor or real cursor). Gamepad virtual cursor: covered by the test of task-616-01; add frames only if the stick can be driven in a -game run, otherwise say so in the result. Labelled sheet path reported.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-616
- usage: included in the executor run of task-616
- runs: 5
- milestone: M2
- started: 2026-11-27T18:32:16Z
- waiting_for: none
- result: Done, 5 launches for this subtask (Marker616c to g; plus 616a/b used for task-616-02). Sheet Saved/Captures/task616-sheet/sheet.png vs task614-sheet, frames Saved/Captures/Marker616g. Marker positions read back with getall in 616d (miner X 8115): 307, 740, 1196 uu up, 997 uu right (wall), 721 uu left (wall). C1 seen (ma, mb: one small teal ring at the cursor, no strip, no line, no Radius circle, both lobbed weapons owned). C2 seen (md, me: ring stops at the wall face, its far half hidden by the cliff mesh, never over it; me: not stopped by the robot on the line). C3 seen (zoom-cmp: beyond-range ring at 997 uu clearly darker than the in-range rings); the open-floor beyond frame (mc, 1196 uu) fell under the top HUD bar, so C3 is judged at the wall. C4 seen (ring about 12 px against a miner about 60 px at 1920x1080). C5 seen (red laser and dot as before; note the laser starts at the muzzle so the ring, on the miner-axis line at the cursor, sits about 15 uu beside the laser). C6 seen (mz: ring and laser gone after death). Gamepad virtual cursor: not driven in -game (no stick input in -game runs), covered by the test. Quirk: with-UI rr.Debug.Shots files with prefixes ca..ce were never written (Tracing Screenshot logged), m* prefixes worked. Owner settings restored and checked: 1920x1080, bPauseOnFocusLoss=True.

## Relations
- [[task-616-lob-ground-aim-marker]] — parent global task.
