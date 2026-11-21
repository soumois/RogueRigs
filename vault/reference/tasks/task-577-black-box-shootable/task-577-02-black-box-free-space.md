---
id: task-577-02-black-box-free-space
description: "Cpp: layout generator places black boxes on open floor with 3 free cells around"
parent: task-577-black-box-shootable
kind: task
status: done
---
# Black box destroyed by shots, readable damage, more space, new look: cpp

- goal: layout generator places black boxes on open floor with 3 free cells around
- agent: cpp
- depends_on: task-577-01-black-box-shot-damage
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), arena-grid (vault/reference/gdd/terrain/arena-grid.md), task-558-black-boxes (vault/reference/tasks/task-558-black-boxes.md)
- expected_output: see done_when
- done_when: On several generated seeds, every black box sits on open floor with at least 3 rock-free cells on every side of its 2 × 2 footprint, 8 per level, still reachable from the paths; the old burial rule is gone.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-577
- usage: included in the executor run of task-577
- runs: 1
- milestone: M2
- started: 2026-11-21T02:19:07Z
- waiting_for: none
- result: Done (43753881). PlaceBlackBoxes now takes 2 x 2 squares of plain layout floor whose rings 1..FreeCells (SecondaryObjectives.csv new column FreeCells = 3) are all floor, walkable from the spawn first (task-569 path rule), at least BlackBoxSpawnClearCells 12 from the spawn (the arrival extractor clears 16 x 12 + 2 around it), spread MinItemSpacing; burial rule gone (BlackBoxes BurialDepth 0, FRRGridBlackBox::BurialDepth replaced by FreeCells measured). Seeds: RogueRigs.SecondaryObjective sample 24 generated levels (3 runs x 4 levels x drawn and not) all 8 of 8, dig 1 = on walkable floor; RogueRigs.BlackBox.Placement on the 4 layouts: 8 each, 3+ free rings (measured 3 to 8), reachable, more than 10 cells from the spawn. Game check -game L_ArenaM1 -RRSecondaryObjective=2 (Saved/Captures/t577_02b): box on open floor with free space, shot by the rifle: damage numbers 10, green impact sparks on it, white flash, red health bar shrinking, destroyed in about 4 s, teal debris, magenta chip, BLACK BOXES 0/3 -> 1/3; flash softened after t577_02a (strength 4 -> 1.5, 0.08 -> 0.06 s: the box stayed white under continuous fire). Budget ALERT carried from subtask 01 (turns include the interrupted earlier run).

## Relations
- [[task-577-black-box-shootable]] — parent global task.
