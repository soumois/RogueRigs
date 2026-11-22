---
id: task-591-02-miner-stuck-backing-dig-capture
description: "Capture: One -game run of the miner backing into rock while aiming away"
parent: task-591-miner-stuck-backing-dig
kind: task
status: done
---
# Miner backing into rock gets it dug, never stuck: capture

- goal: One -game run of the miner backing into rock while aiming away
- agent: capture
- depends_on: task-591-01-miner-stuck-backing-dig-fix
- inputs: drone (vault/reference/gdd/player/drone.md)
- expected_output: see done_when
- done_when: C1 miner aiming away from a wall and moving back against it: drone beam on the wall behind; C2 the blocks break and the miner passes; frames sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-591
- usage: included in the executor run of task-591
- runs: 3
- milestone: M2
- started: 2026-11-22T05:30:38Z
- waiting_for: none
- result: 3 launches (new debug command rr.Debug.Move, commit above; launch 1 walked away from rock, fixed to the nearest diggable block in the miner row or column). Launch 3, Saved/Captures/task591-backdig2: console hacked, miner aims east (laser right) and backs west into rock. C1 seen in part: b_00 cracks and broken blocks on the rock behind the miner while the hack runs; the drone beam itself not identified in the frame (ambiguous, a red line west of the rock). C2 seen: b_01 the miner inside the dug notch, b_02 through the rock on open floor, b_03-b_05 tunnelling on into the next rock. Launch 2 (task591-backdig) same result with the miner backing south. Frames for the owner: contact_sheet.png and zoom.png of task591-backdig2.

## Relations
- [[task-591-miner-stuck-backing-dig]] — parent global task.
