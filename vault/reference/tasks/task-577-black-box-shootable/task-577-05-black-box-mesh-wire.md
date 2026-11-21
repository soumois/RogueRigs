---
id: task-577-05-black-box-mesh-wire
description: "Bp: black box actor uses the new mesh with hit flash, health bar, break-apart and beacon working on it"
parent: task-577-black-box-shootable
kind: task
status: done
---
# Black box destroyed by shots, readable damage, more space, new look: bp

- goal: black box actor uses the new mesh with hit flash, health bar, break-apart and beacon working on it
- agent: bp
- depends_on: task-577-04-black-box-mesh-import
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), Art/Source/black-box/
- expected_output: see done_when
- done_when: In a game run the black box shows the owner's mesh; the white hit flash, health bar, break-apart and blinking white beacon all work on it.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-577
- usage: included in the executor run of task-577
- runs: 1
- milestone: M2
- started: 2026-11-21T16:51:10Z
- waiting_for: none
- result: Done (7734fe2c). ARRBlackBox Body now SM_BlackBoxPod (C++ default; BP_BlackBox has no override and inherits it), health bar at 105 cm and damage numbers at 130 cm for the 71 cm pod, black box cell collision top BlackBoxHeight 90 cm (was the 153 cm rock height). -game checks (L_ArenaM1, -RRSecondaryObjective=2): pod seen with blinking magenta data slot and white hit flash, red health bar, damage numbers, teal debris, chip, BLACK BOXES 1/3 (Saved/Captures/t577_05c). First check showed the white beacon invisible from the game camera (side lenses edge-on, t577_05d): one correction, the lamp head cap joins the lamp slot (38 faces, housing sides stay dark as the owner asked); then the beacon blinks white seen from above (Saved/Captures/t577_05e/zoom.png, on in a and d, off in b and c). Decision recorded (provisional): white beacon cap + lenses, magenta slot blink. Budget ALERT carried.

## Relations
- [[task-577-black-box-shootable]] — parent global task.
