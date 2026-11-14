---
id: task-559-04-capture
description: "Capture: Special barrel objective -game capture"
parent: task-559-special-barrels
kind: task
status: done
---
# Secondary objective type: special barrels to find and destroy: capture

- goal: Special barrel objective -game capture
- agent: capture
- depends_on: task-559-03-barrels-core
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 a special barrel with band and beacon is told apart from a normal barrel; C2 destroying one raises the SPECIAL BARRELS counter; each point seen, not seen or ambiguous.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-559
- usage: included in the executor run of task-559
- runs: 1
- milestone: M2
- started: 2026-11-14T21:14:50Z
- waiting_for: none
- result: 1 launch (Saved/Captures/t559_04, -RRSecondaryObjective=3, L_ArenaM1 1920x1080, default game camera) plus the look runs t559_02, t559_02b, t559_02c of 02. C1 seen: special barrel 0 in a wall notch with the blue-white band and the white beacon on its mast, next to a plain orange barrel (Saved/Captures/t559_04/c1_crop.png); beacon blinking above a buried barrel's rock pit and a wall barrel at the game camera (Saved/Captures/t559_02c/mast_zooms.png). C2 seen: rr.SpecialBarrel.Blast 0 lights the fuse, danger zone grows, explosion, counter SPECIAL BARRELS 0/6 -> 1/6 (c2_counter.png; log: destroyed by Barrel, 1/8). Nothing ambiguous. Budget ALERT: see 02.

## Relations
- [[task-559-special-barrels]] — parent global task.
