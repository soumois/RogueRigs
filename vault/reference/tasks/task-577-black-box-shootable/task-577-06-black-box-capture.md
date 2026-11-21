---
id: task-577-06-black-box-capture
description: "Capture: game captures of the new black box before, during and after shots"
parent: task-577-black-box-shootable
kind: task
status: done
---
# Black box destroyed by shots, readable damage, more space, new look: capture

- goal: game captures of the new black box before, during and after shots
- agent: capture
- depends_on: task-577-05-black-box-mesh-wire
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 a black box with the new mesh stands on open floor with free space all around and its white beacon; C2 a frame during fire shows the white flash or sparks, damage numbers and the health bar above it; C3 a frame after destruction shows the pieces and the data chip, with BLACK BOXES one higher; C4 no kamikaze is near when it breaks. Frames sent to the owner with the before look.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-577
- usage: included in the executor run of task-577
- runs: 1
- milestone: M2
- started: 2026-11-21T17:00:46Z
- waiting_for: none
- result: Done. -game L_ArenaM1 -RRSecondaryObjective=2, 1920x1080 (Saved/Captures/t577_06, owner sheet Saved/Captures/t577_06/owner_sheet.png with the old wreck before). C1 seen: the owner's pod on open floor, free space all around (box 5 free 8; box 1 at the minimum 3 cells, rock 3+ cells away, frame bbm_00), white beacon blinking on top (Saved/Captures/t577_05e/zoom.png, on a/d, off b/c) and magenta slot blinking. C2 seen: white flash, green impact sparks, damage numbers 10, red health bar shrinking (checklist-C2-fire, -fire-b). C3 seen: teal pieces thrown out, magenta chip, BLACK BOXES 0/3 -> 1/3 (bbC_00; log: destroyed by Shot). C4 seen: no kamikaze; a chaser came close, the box broke from rifle shots only. Owner space request ('au moins 2 dalles de vide'): kept FreeCells 3 grid cells (>= 2), each floor cell is 67 uu and the rock edge follows cells; the painted flagstones of the floor texture (about 350 uu) are decorative, not tiles; decision recorded, owner may raise FreeCells in SecondaryObjectives.csv. Budget ALERT carried.

## Relations
- [[task-577-black-box-shootable]] — parent global task.
