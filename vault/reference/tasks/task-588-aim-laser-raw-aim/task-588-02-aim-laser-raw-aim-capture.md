---
id: task-588-02-aim-laser-raw-aim-capture
description: "Capture: One -game run: laser on the cursor, shots bending to robots, frames to the owner"
parent: task-588-aim-laser-raw-aim
kind: task
status: done
---
# Aim laser never moved by the aim assist; only the bullets turn: capture

- goal: One -game run: laser on the cursor, shots bending to robots, frames to the owner
- agent: capture
- depends_on: task-588-01-aim-laser-raw-aim-fix
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md)
- expected_output: see done_when
- done_when: C1 cursor to the right of a robot (close, then far): laser on the cursor, the shot deflected to the robot hits its right side, impact just inside the edge, not its centre; C2 cursor over a close robot: laser passes under the cursor, no snap, the robot is hit; C3 cursor moved across a robot over a few frames: laser direction continuous; frames sent to the owner, unverified points said.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-588
- usage: included in the executor run of task-588
- runs: 5
- milestone: M2
- started: 2026-11-22T04:47:01Z
- waiting_for: none
- result: 5 -game launches (Saved/Captures/task588-locate, task588-laser, task588-laser2, task588-bend, task588-bend2). The real OS cursor of a background -game window never reached the mouse aim, so rr.Debug.AimCursor <fx> <fy> was added (commit 72d1e5f7-area, Debug/RRDebugCursorAim, development builds only; ARRMiner::UpdateMouseAim deprojects that viewport point). C1 close: seen (task588-bend2 sheet_hits r03-r05: cursor right of the heavy, the laser passes beside it toward the cursor, the bullets leave the laser line and hit the heavy's right half, damage numbers on it; that the impact is exactly 10 uu inside the hit-capsule edge is too small to judge at this scale: covered by RogueRigs.Weapons.AimEdge). C1 far: not seen (no burst fired while the cursor was beside the far chaser, rifle reload stretched by slomo; covered by AimEdge 4-cell cases only). C2: seen (task588-laser2 b, s3: laser toward the cursor, no snap, stops with its dot on the heavy hit capsule; bend2 o02-o03 cursor over the heavy, it is hit). C3: seen (task588-laser2 s1-s5, cursor crossing the heavy in 5 steps: laser direction turns steadily, no jump). Laser checked at the cursor pixel in laser2 a, c, s1, s5. A4: laser stops on the heavy (dot) in b, s3, r-frames pass by; rock stop seen in bend2 f00.

## Relations
- [[task-588-aim-laser-raw-aim]] — parent global task.
