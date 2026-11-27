---
id: task-616-03-capture
description: "Capture: One -game capture of the ground aim marker"
parent: task-616-lob-ground-aim-marker
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T18:32:16Z
- waiting_for: none
- result: open

## Relations
- [[task-616-lob-ground-aim-marker]] — parent global task.
